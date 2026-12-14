(() => {
  const el = id => document.getElementById(id);
  const token = el('analysis-studio').dataset.token;
  let imported = null, working = false;
  async function api(path, body) {
    const response = await fetch(path, body === undefined ? {cache:'no-store'} : {
      method:'POST', headers:{'Content-Type':'application/json','X-Studio-Token':token}, body:JSON.stringify(body)
    });
    const data = await response.json();
    if (!response.ok) throw new Error(data.error || 'Ошибка сервера');
    return data;
  }
  function show(message, error=false) {
    const box=el('analysis-result'); box.hidden=false; box.classList.toggle('error',error); box.textContent=message;
  }
  function displayPeople(people) {
    const select=el('person-select'), previous=select.value;
    select.replaceChildren(new Option('Новый человек',''));
    const list=el('people-list'); list.replaceChildren();
    if (!people.length) { const empty=document.createElement('span'); empty.className='studio-subtle'; empty.textContent='Пока нет сохранённых людей'; list.append(empty); }
    people.forEach(person => {
      select.add(new Option(person.name,person.id));
      const row=document.createElement('div'), label=document.createElement('span'), count=document.createElement('small');
      row.className='studio-row'; label.textContent=person.name; count.textContent=`Записей: ${person.recordings.length}`;
      row.append(label,count); list.append(row);
    });
    if ([...select.options].some(x => x.value===previous)) select.value=previous;
    el('person-name').disabled=!!select.value;
  }
  async function refreshDatabase() {
    const data=await api('/local/status'); el('db-path').value=data.database;
    el('db-status').textContent=data.model_available?'База подключена · модель доступна':'Файл модели не найден'; displayPeople(data.people);
  }
  function getRows() {
    if (imported) return imported;
    if (recording) throw new Error('Сначала остановите запись.');
    if (!recorded.length) throw new Error('Сначала сделайте запись или загрузите CSV.');
    let wrap=0, prev=recorded[0][1], first=prev;
    return recorded.map(s=>{if(s[1]<prev&&prev-s[1]>2e9)wrap+=4294967296;prev=s[1];return [s[0],s[1]+wrap-first,s[2]]});
  }
  async function run(fn) {
    if (working) return;
    working=true; for(const id of ['enroll','identify','db-open']) el(id).disabled=true;
    try { await fn(); } catch(error) { show(error.message,true); }
    finally {working=false;for(const id of ['enroll','identify','db-open']) el(id).disabled=false;}
  }
  el('db-open').onclick=()=>run(async()=>{const result=await api('/local/database',{path:el('db-path').value});el('db-path').value=result.database;displayPeople(result.people);el('db-status').textContent='База подключена';show('Папка базы подключена.');});
  el('person-select').onchange=()=>{el('person-name').disabled=!!el('person-select').value;};
  el('enroll').onclick=()=>run(async()=>{const rows=getRows(), person_id=el('person-select').value, name=el('person-name').value;
    if(!person_id&&!name.trim()) throw new Error('Укажите имя нового человека.');
    show('Обрабатываем сигнал и сохраняем запись. Первый запуск модели может занять время…');
    const result=await api('/local/enroll',{rows,person_id,name}); await refreshDatabase();el('person-select').value=result.person.id;el('person-name').disabled=true;
    show(`Запись добавлена: ${result.person.name}. Длительность ${result.info.duration_seconds} с.`);
  });
  el('identify').onclick=()=>run(async()=>{const rows=getRows();const field=el('score-threshold').value.trim();const threshold=field===''?null:Number(field);
    if(threshold!==null&&(!Number.isFinite(threshold)||threshold < -1||threshold > 1))throw new Error('Порог должен быть числом от −1 до 1.');
    show('Сравниваем с базой… Первый запуск модели может занять время.');
    const result=await api('/local/identify',{rows});const best=result.candidates[0];
    const decision=threshold===null?'Порог не задан: личность и отсутствие совпадения не определены.':best.score>=threshold?`Кандидат выше заданного порога: ${best.name}.`:'Совпадение не найдено по заданному порогу.';
    show(`${decision}\n\n${result.candidates.map((c,i)=>`${i+1}. ${c.name}: ${c.score.toFixed(4)} · записей: ${c.recordings}`).join('\n')}\n\nСходство не является вероятностью личности.`);el('analysis-result').style.whiteSpace='pre-line';
  });
  el('import-csv').onchange=async e=>{try{
    const file=e.target.files[0];if(!file)return;
    if(file.size>12000000)throw new Error('Файл слишком большой.');
    const lines=(await file.text()).trim().split(/\r?\n/);const names=lines.shift().split(',').map(x=>x.trim());
    const indices=['sequence','elapsed_us','adc_raw'].map(n=>names.indexOf(n));if(indices.some(i=>i<0))throw new Error('Нужен CSV ECG Studio с sequence, elapsed_us и adc_raw.');
    const rows=lines.filter(Boolean).map(line=>{const cells=line.split(',');return indices.map(i=>{if(!cells[i]?.trim())throw new Error('В CSV есть пустые значения.');return Number(cells[i]);});});
    if(rows.some(row=>row.some(v=>!Number.isFinite(v))))throw new Error('В CSV есть нечисловые значения.');
    imported=rows;el('source-status').textContent=`Источник: ${file.name} · отсчётов: ${rows.length}`;el('clear-import').hidden=false;
  }catch(error){imported=null;e.target.value='';el('source-status').textContent='Источник: текущая запись';el('clear-import').hidden=true;show(error.message,true);}};
  el('clear-import').onclick=()=>{imported=null;el('import-csv').value='';el('source-status').textContent='Источник: текущая запись';el('clear-import').hidden=true;};
  refreshDatabase().catch(e=>show(e.message,true));
})();
