(() => {
  const el = id => document.getElementById(id);
  const token = el('analysis-studio').dataset.token;
  let imported = null, working = false, galleryPeople = [], baseRows = null, overlayRows = null;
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
    const graphSelect=el('graph-person'), graphPrevious=graphSelect.value;
    galleryPeople=people;
    graphSelect.replaceChildren(new Option('Выберите человека',''));
    people.forEach(person=>{const option=new Option(person.name,person.id);option.dataset.i18nIgnore='';graphSelect.add(option);});
    if ([...graphSelect.options].some(x=>x.value===graphPrevious)) graphSelect.value=graphPrevious;
    updateGraphRecordings();
    const select=el('person-select'), previous=select.value;
    select.replaceChildren(new Option('Новый человек',''));
    const list=el('people-list'); list.replaceChildren();
    if (!people.length) { const empty=document.createElement('span'); empty.className='studio-subtle'; empty.textContent='Пока нет сохранённых людей'; list.append(empty); }
    people.forEach(person => {
      const option=new Option(person.name,person.id);option.dataset.i18nIgnore='';select.add(option);
      const row=document.createElement('div'), label=document.createElement('span'), count=document.createElement('small');
      row.className='studio-row'; label.dataset.i18nIgnore='';label.textContent=person.name; count.textContent=`Записей: ${person.recordings.length}`;
      row.append(label,count); list.append(row);
    });
    if ([...select.options].some(x => x.value===previous)) select.value=previous;
    el('person-name').disabled=!!select.value;
  }
  function updateGraphRecordings() {
    const person=galleryPeople.find(p=>p.id===el('graph-person').value), select=el('graph-recording'), previous=select.value;
    select.replaceChildren(new Option('Выберите запись',''));
    if(person) person.recordings.forEach(item=>select.add(new Option(`${new Date(item.created_at).toLocaleString()} · ${item.duration_seconds} s`,item.id)));
    if ([...select.options].some(x=>x.value===previous)) select.value=previous;
  }
  function scaleRows(rows) {
    const values=rows.map(r=>r[2]).sort((a,b)=>a-b), mid=values[Math.floor(values.length*.5)], spread=Math.max(1,values[Math.floor(values.length*.95)]-values[Math.floor(values.length*.05)]);
    return {rows,mid,spread};
  }
  function drawDatabaseGraph() {
    if(!baseRows)return;
    const canvas=el('database-plot'), dpr=window.devicePixelRatio||1, w=canvas.clientWidth, h=canvas.clientHeight;
    if(!w||!h)return;
    canvas.width=Math.round(w*dpr);canvas.height=Math.round(h*dpr);
    const ctx=canvas.getContext('2d');ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,w,h);
    ctx.strokeStyle='#d7e9e7';ctx.lineWidth=.6;ctx.beginPath();
    for(let x=0;x<w;x+=w/10){ctx.moveTo(x,0);ctx.lineTo(x,h)}
    for(let y=0;y<h;y+=23){ctx.moveTo(0,y);ctx.lineTo(w,y)}ctx.stroke();
    const start=Number(el('graph-window').value), duration=10;
    el('graph-window-label').textContent=`${start.toFixed(1)} с`;
    for(const [data,color] of [[baseRows,'#b7302f'],[overlayRows,'#215fbe']]){
      if(!data)continue;ctx.strokeStyle=color;ctx.lineWidth=1.3;ctx.beginPath();let started=false;
      for(const row of data.rows){const t=(row[1]-data.rows[0][1])/1e6;if(t<start||t>start+duration)continue;
        const x=(t-start)*w/duration,y=Math.max(2,Math.min(h-2,h/2-(row[2]-data.mid)/data.spread*h*.6));
        if(!started){ctx.moveTo(x,y);started=true}else ctx.lineTo(x,y);
      }ctx.stroke();
    }
  }
  async function loadGraph() {
    const person_id=el('graph-person').value, recording_id=el('graph-recording').value;
    if(!person_id||!recording_id)throw new Error('Сначала выберите запись в базе.');
    const data=await api('/local/recording',{person_id,recording_id});
    if(!data.rows.length)throw new Error('Невозможно открыть запись.');
    baseRows=scaleRows(data.rows);overlayRows=null;el('graph-overlay').checked=false;el('graph-view').hidden=false;
    const duration=(data.rows.at(-1)[1]-data.rows[0][1])/1e6;
    el('graph-window').max=Math.max(0,duration-10);el('graph-window').value=0;drawDatabaseGraph();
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
  el('db-open').onclick=()=>run(async()=>{const result=await api('/local/database',{path:el('db-path').value});el('db-path').value=result.database;baseRows=overlayRows=null;el('graph-view').hidden=true;displayPeople(result.people);el('db-status').textContent='База подключена';show('Папка базы подключена.');});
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
    el('graph-person').value=best.id;updateGraphRecordings();
    const options=el('graph-recording').options;
    if(options.length>1){el('graph-recording').value=options[options.length-1].value;await loadGraph();}
  });
  el('import-csv').onchange=async e=>{try{
    const file=e.target.files[0];if(!file)return;
    if(file.size>12000000)throw new Error('Файл слишком большой.');
    const lines=(await file.text()).trim().split(/\r?\n/);const names=lines.shift().split(',').map(x=>x.trim());
    const indices=['sequence','elapsed_us','adc_raw'].map(n=>names.indexOf(n));if(indices.some(i=>i<0))throw new Error('Нужен CSV ECG Studio с sequence, elapsed_us и adc_raw.');
    const rows=lines.filter(Boolean).map(line=>{const cells=line.split(',');return indices.map(i=>{if(!cells[i]?.trim())throw new Error('В CSV есть пустые значения.');return Number(cells[i]);});});
    if(rows.some(row=>row.some(v=>!Number.isFinite(v))))throw new Error('В CSV есть нечисловые значения.');
    imported=rows;el('source-status').textContent=`Источник: ${file.name} · отсчётов: ${rows.length}`;el('clear-import').hidden=false;
    if(el('graph-overlay').checked){overlayRows=scaleRows(rows);drawDatabaseGraph();}
  }catch(error){imported=null;e.target.value='';el('source-status').textContent='Источник: текущая запись';el('clear-import').hidden=true;show(error.message,true);}};
  el('clear-import').onclick=()=>{imported=null;el('import-csv').value='';el('source-status').textContent='Источник: текущая запись';el('clear-import').hidden=true;el('graph-overlay').checked=false;overlayRows=null;drawDatabaseGraph();};
  el('graph-person').onchange=updateGraphRecordings;
  el('graph-load').onclick=()=>run(async()=>{await loadGraph();show('График записи загружен.');});
  el('graph-overlay').onchange=()=>{try{overlayRows=el('graph-overlay').checked?scaleRows(getRows()):null;drawDatabaseGraph()}catch(error){el('graph-overlay').checked=false;overlayRows=null;show(error.message,true)}};
  el('graph-window').oninput=drawDatabaseGraph;
  window.addEventListener('resize',drawDatabaseGraph);
  refreshDatabase().catch(e=>show(e.message,true));
})();
