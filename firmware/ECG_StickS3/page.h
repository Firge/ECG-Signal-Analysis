#pragma once
const char PAGE[] PROGMEM = R"PAGE(<!doctype html>
<html lang="ru"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>ECG Studio</title>
<style>
:root{color-scheme:dark;--bg:#08111c;--panel:#101d2c;--muted:#8fa4b8;--teal:#51e6c1;--red:#ff6677}*{box-sizing:border-box}body{margin:0;background:radial-gradient(circle at 75% -20%,#193c48,transparent 45%),var(--bg);color:#eaf4f5;font:15px system-ui,-apple-system,sans-serif}.wrap{max-width:1120px;margin:auto;padding:36px 24px}header{display:flex;justify-content:space-between;align-items:center;margin-bottom:32px}.brand{font-weight:750;letter-spacing:.08em}.brand span{color:var(--teal)}.pill{border:1px solid #2b4352;border-radius:99px;color:var(--muted);padding:8px 13px;font-size:12px}.hero h1{font-size:clamp(28px,5vw,46px);margin:0 0 8px;letter-spacing:-.04em}.hero p,.sub{color:var(--muted);line-height:1.55}.stats{display:grid;grid-template-columns:repeat(4,1fr);gap:12px;margin:26px 0 16px}.card,.chart{background:rgba(16,29,44,.95);border:1px solid #26394a;border-radius:16px;padding:20px}.label{font-size:11px;text-transform:uppercase;letter-spacing:.12em;color:var(--muted)}.value{font-size:22px;font-weight:650;margin-top:8px}.filters{display:flex;flex-wrap:wrap;gap:10px;margin-top:14px}.filter{display:flex;align-items:center;gap:8px;padding:9px 12px;border:1px solid #2b4352;border-radius:9px;color:#c5d6dd;font-size:13px;cursor:pointer}.filter input{accent-color:#51e6c1;width:16px;height:16px}.timeline{display:flex;align-items:center;flex-wrap:wrap;gap:14px;margin-top:15px}.timeline label{color:#c5d6dd;font-size:13px}.timeline input{accent-color:#51e6c1;width:min(240px,45vw)}.timeline output{color:#51e6c1;font-variant-numeric:tabular-nums;min-width:40px}.chart-head{display:flex;align-items:center;justify-content:space-between;gap:12px}.chart h2{font-size:17px;margin:0}.chart .sub{font-size:12px;margin:5px 0 0}canvas{width:100%;height:280px;margin-top:18px;border-radius:9px;background:#f6fbfa}.actions{display:flex;align-items:center;gap:12px;flex-wrap:wrap;margin-top:20px}button{border:0;border-radius:10px;padding:13px 20px;background:var(--teal);color:#06251f;font-weight:750;cursor:pointer}button.stop{background:var(--red);color:#2c090e}button.secondary{background:#263b4b;color:#eaf4f5}button:disabled{opacity:.45;cursor:default}.hint{font-size:13px;color:var(--muted);line-height:1.5}.alert{color:#ffd184}.footer{margin-top:24px;color:#71899a;font-size:12px;line-height:1.6}@media(max-width:600px){.wrap{padding:24px 16px}.stats{grid-template-columns:1fr 1fr}canvas{height:220px}}
</style></head><body><main class="wrap"><header><div class="brand"><span>♥</span> ECG STUDIO</div><div class="pill" id="connection">Подключение…</div></header><section class="hero"><h1>Сигнал в реальном времени</h1><p>Учебная запись с M5Stick S3 и датчика ЭКГ</p></section><div class="stats"><div class="card"><div class="label">Режим</div><div class="value" id="mode">Ожидание</div></div><div class="card"><div class="label">Пульс · оценка</div><div class="value" id="bpm">— <small style="font-size:12px;color:#8fa4b8">уд/мин</small></div><div class="sub" id="bpm-status" style="font-size:11px">Ожидание сигнала</div></div><div class="card"><div class="label">Частота выборки</div><div class="value">250 Гц</div></div><div class="card"><div class="label">Длительность записи</div><div class="value" id="duration">00:00</div></div></div><section class="chart"><div class="chart-head"><div><h2 id="chart-title">ЭКГ · сигнал</h2><p class="sub" id="chart-subtitle">Последние 8 секунд · относительный масштаб</p></div><div class="pill" id="adc">ADC —</div></div><canvas id="plot"></canvas><div class="timeline"><button id="pause-chart" class="secondary" type="button" aria-pressed="false">Пауза графика</button><label for="window-seconds">Окно по времени</label><input id="window-seconds" type="range" min="2" max="20" step="1" value="8" aria-label="Длина окна в секундах"><output id="window-label" for="window-seconds">8 с</output><span class="hint" id="pause-hint">Пауза останавливает график, не запись</span></div><div class="filters"><label class="filter"><input type="checkbox" id="ecg-filter" checked> ЭКГ · Баттерворт 0,5–40 Гц</label><label class="filter"><input type="checkbox" id="highpass"> Убрать дрейф · 0,5 Гц</label><label class="filter"><input type="checkbox" id="lowpass"> Уменьшить шум · 35 Гц</label><label class="filter"><input type="checkbox" id="notch"> Сетевая помеха · 50 Гц</label></div><div class="hint" style="margin-top:8px">Учебная обработка: фильтр может менять форму волны. CSV содержит исходный сигнал; пульс рассчитывается отдельно.</div><div class="actions"><button id="bleconnect" class="secondary" style="display:none">Подключить Bluetooth</button><button id="record" disabled>Начать запись</button><button class="secondary" id="download" disabled>Скачать CSV</button><span class="hint" id="count">Запись сохраняется в этой вкладке.</span></div><p class="hint alert" id="warning"></p></section><details class="card" style="margin-top:16px"><summary>Подключить плату к домашней Wi-Fi-сети</summary><p class="hint">Сеть должна работать на частоте 2,4 ГГц. После сохранения подключите ноутбук обратно к этой сети и откройте LAN-адрес с экрана платы. Используйте доверенную сеть.</p><form id="wifi"><input name="ssid" placeholder="Название Wi-Fi" maxlength="32" required style="padding:12px;border-radius:8px;border:1px solid #405565;background:#08111c;color:white"><input name="password" type="password" placeholder="Пароль сети" maxlength="63" style="padding:12px;border-radius:8px;border:1px solid #405565;background:#08111c;color:white"><button type="submit">Подключить</button></form><p class="hint" id="wifi-status"></p></details><div class="footer">Учебный проект, не медицинский прибор. Во время измерения отключите USB и зарядку; питание только от аккумулятора. Держите вкладку открытой: данные записи хранятся в ней до скачивания.</div></main>
<script>
let cursor=0, initialized=false, busy=false, live=[], recorded=[], recording=false, lostTotal=0, missedFirst=null, missedNow=0, lastOK=0, latestUs=0;
const useBLE=new URLSearchParams(location.search).has('ble'); let bleCommand=null, bleDevice=null, bleLastSeq=null;
const $=id=>document.getElementById(id), cv=$('plot'), ctx=cv.getContext('2d');
$('wifi').onsubmit=async e=>{e.preventDefault();try{let r=await fetch('/api/wifi',{method:'POST',body:new URLSearchParams(new FormData(e.target))});if(!r.ok)throw Error();$('wifi-status').textContent='Настройки сохранены. Дождитесь LAN-адреса на экране платы, затем верните ноутбук в домашнюю сеть.';e.target.elements.password.value=''}catch(e){$('wifi-status').textContent='Не удалось сохранить настройки.'}};
// Causal second-order Butterworth sections, designed for nominal 250 Hz.
// Cascading a 0.5 Hz high-pass and 40 Hz low-pass yields the monitoring filter.
function butterSection(kind, cutoff, initial){
  const w=2*Math.PI*cutoff/250, c=Math.cos(w), a=Math.sin(w)/Math.SQRT2, d=1+a;
  const b0=(kind==='high'?(1+c):(1-c))/(2*d), b1=(kind==='high'?-(1+c):(1-c))/d, b2=b0;
  const a1=-2*c/d, a2=(1-a)/d;
  let x1=initial,x2=initial,y1=kind==='high'?0:initial,y2=y1;
  return x=>{const y=b0*x+b1*x1+b2*x2-a1*y1-a2*y2;x2=x1;x1=x;y2=y1;y1=y;return y};
}
function filterSignal(rows, opts){
  if(!rows.length)return [];
  let hpPrev=0, prevX=rows[0][2], lp=opts.high?0:rows[0][2], x1=0,x2=0,y1=0,y2=0;
  const w=2*Math.PI*50/250, alpha=Math.sin(w)/(2*20), norm=1+alpha;
  const b0=1/norm,b1=-2*Math.cos(w)/norm,b2=b0,a1=b1,a2=(1-alpha)/norm;
  let high=butterSection('high',.5,rows[0][2]), low=butterSection('low',40,0);
  return rows.map((r,i)=>{
    const dt=i?Math.max(.001,Math.min(.02,(r[1]-rows[i-1][1])/1e6)):.004;
    let x=r[2];
    if(opts.ecg){
      if(i&&(r[0]!==rows[i-1][0]+1 || r[1]-rows[i-1][1]>12000 || r[1]<=rows[i-1][1])){high=butterSection('high',.5,x);low=butterSection('low',40,0)}
      x=low(high(x));
    }
    if(opts.high){const a=1/(1+2*Math.PI*.5*dt);hpPrev=a*(hpPrev+x-prevX);prevX=x;x=hpPrev;}
    if(opts.low){const a=dt/(dt+1/(2*Math.PI*35));lp+=a*(x-lp);x=lp;}
    if(opts.notch){const y=b0*x+b1*x1+b2*x2-a1*y1-a2*y2;x2=x1;x1=x;y2=y1;y1=y;x=y;}
    return x;
  });
}
// Simple educational detector: band-pass 5–20 Hz, smoothed energy, adaptive peaks.
function estimateBpm(rows){
  if(rows.length<750)return {bpm:null,why:'Нужно больше данных'};
  let clipped=0, gaps=0, hp=0, lp=0, prev=rows[0][2], energy=0, env=[];
  for(let i=0;i<rows.length;i++){
    const r=rows[i], dt=i?(r[1]-rows[i-1][1])/1e6:.004;
    if(r[2]<10||r[2]>4085)clipped++;
    if(i&&(dt<=0||dt>.012||r[0]!==rows[i-1][0]+1))gaps++;
    const step=Math.max(.001,Math.min(.02,dt));
    hp=(1/(1+2*Math.PI*5*step))*(hp+r[2]-prev); prev=r[2];
    lp+=(step/(step+1/(2*Math.PI*20)))*(hp-lp);
    energy+=(step/(step+.08))*(lp*lp-energy);env.push(energy);
  }
  if(clipped/rows.length>.02)return {bpm:null,why:'Сигнал за пределами АЦП'};
  if(gaps>2)return {bpm:null,why:'Пропуски в данных'};
  let sorted=env.slice().sort((a,b)=>a-b), floor=sorted[Math.floor(sorted.length*.5)], peak=sorted[Math.floor(sorted.length*.98)];
  if(peak<16||peak<floor*2.5)return {bpm:null,why:'Слабый или шумный сигнал'};
  const threshold=floor+(peak-floor)*.36; let candidates=[];
  for(let i=1;i<env.length-1;i++)if(env[i]>threshold&&env[i]>=env[i-1]&&env[i]>env[i+1]){
    const t=rows[i][1], last=candidates[candidates.length-1];
    if(last && t-last.t<320000){if(env[i]>last.e)candidates[candidates.length-1]={t,e:env[i]};}
    else candidates.push({t,e:env[i]});
  }
  if(candidates.length<4||rows.at(-1)[1]-candidates.at(-1).t>2000000)return {bpm:null,why:'Недостаточно ударов'};
  let intervals=[];for(let i=1;i<candidates.length;i++)intervals.push((candidates[i].t-candidates[i-1].t)/1e6);
  let ordered=intervals.slice().sort((a,b)=>a-b), median=ordered[Math.floor(ordered.length/2)];
  if(median<.33||median>1.5||intervals.some(x=>Math.abs(x-median)>median*.3))return {bpm:null,why:'Нестабильный сигнал'};
  return {bpm:Math.round(60/median),why:'Оценка по последним 8 с'};
}
let lastAnalysis=0, lastDraw=0, pausedRows=null, scaleMid=null, scaleSpread=null;
const maxWindowUs=20e6;
function chartRows(rows, seconds){if(!rows.length)return [];const end=rows.at(-1)[1];return rows.filter(r=>r[1]<=end && end-r[1]<=seconds*1e6)}
$('window-seconds').addEventListener('input',()=>{ $('window-label').textContent=$('window-seconds').value+' с';lastDraw=0;});
$('pause-chart').addEventListener('click',()=>{pausedRows=pausedRows===null?live.slice():null;const paused=pausedRows!==null;$('pause-chart').textContent=paused?'Продолжить график':'Пауза графика';$('pause-chart').setAttribute('aria-pressed',String(paused));$('pause-hint').textContent=paused?'График на паузе · сбор и запись продолжаются':'Пауза останавливает график, не запись';lastDraw=0;});
function analyse(){
  if(useBLE && Date.now()-lastOK>2500)live=[];
  const result=estimateBpm(chartRows(live,8));
  $('bpm').innerHTML=(result.bpm===null?'—':result.bpm)+' <small style="font-size:12px;color:#8fa4b8">уд/мин</small>';
  $('bpm-status').textContent=result.why;
}
for(const id of ['ecg-filter','highpass','lowpass','notch'])$(id).addEventListener('change',()=>{
  if(id==='ecg-filter'&&$('ecg-filter').checked){$('highpass').checked=false;$('lowpass').checked=false}
  if((id==='highpass'||id==='lowpass')&&$(id).checked)$('ecg-filter').checked=false;
  scaleMid=null;scaleSpread=null;lastDraw=0;
});
function draw(){
  requestAnimationFrame(draw);
  const now=performance.now();
  if(now-lastAnalysis>500){analyse();lastAnalysis=now}
  if(now-lastDraw<40)return;
  lastDraw=now;
  const seconds=Number($('window-seconds').value);
  const sourceRows=pausedRows===null?live:pausedRows;
  const displayRows=chartRows(sourceRows,seconds);
  $('chart-subtitle').textContent=(pausedRows===null?'Последние ':'Пауза · окно ')+seconds+' с · относительный масштаб';
  const opts={ecg:$('ecg-filter').checked,high:$('highpass').checked,low:$('lowpass').checked,notch:$('notch').checked};
  const filtered=filterSignal(sourceRows,opts);
  const displayValues=filtered.slice(filtered.length-displayRows.length);
  $('chart-title').textContent=opts.ecg||opts.high||opts.low||opts.notch?'ЭКГ · с фильтрами':'ЭКГ · сырой сигнал';
  const dpr=devicePixelRatio||1,w=cv.clientWidth,h=cv.clientHeight;
  if(cv.width!==Math.round(w*dpr)||cv.height!==Math.round(h*dpr)){cv.width=w*dpr;cv.height=h*dpr}
  ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,w,h);
  // ECG-style grid: large vertical squares are 0.2 seconds, small ones 0.04.
  const minorX=w*.04/seconds, majorX=minorX*5, minorY=10;
  ctx.lineWidth=0.5;ctx.strokeStyle='#d7e9e7';ctx.beginPath();
  if(minorX>=3)for(let x=w%minorX;x<w;x+=minorX){ctx.moveTo(x,0);ctx.lineTo(x,h)}
  for(let y=0;y<h;y+=minorY){ctx.moveTo(0,y);ctx.lineTo(w,y)}ctx.stroke();
  ctx.lineWidth=0.8;ctx.strokeStyle='#afd2cf';ctx.beginPath();
  for(let x=w%majorX;x<w;x+=majorX){ctx.moveTo(x,0);ctx.lineTo(x,h)}
  for(let y=0;y<h;y+=minorY*5){ctx.moveTo(0,y);ctx.lineTo(w,y)}ctx.stroke();
  if(displayRows.length>1){
    const vals=displayValues.slice().sort((a,b)=>a-b),targetMid=vals[Math.floor(vals.length/2)], targetSpread=Math.max(50,vals[Math.floor(vals.length*.95)]-vals[Math.floor(vals.length*.05)]),end=displayRows.at(-1)[1];
    if(scaleMid===null){scaleMid=targetMid;scaleSpread=targetSpread}else{scaleMid+=(targetMid-scaleMid)*.06;scaleSpread+=(targetSpread-scaleSpread)*.06}
    const mid=scaleMid, spread=scaleSpread;
    ctx.beginPath();ctx.strokeStyle='#b7302f';ctx.lineWidth=1.4;
    displayRows.forEach((v,i)=>{const x=w-(end-v[1])/(seconds*1e6)*w,y=Math.max(2,Math.min(h-2,h/2-(displayValues[i]-mid)/spread*h*.6));if(i===0)ctx.moveTo(x,y);else ctx.lineTo(x,y)});ctx.stroke();
  }
}requestAnimationFrame(draw);
function refresh(){ $('mode').textContent=recording?'● Запись':'Просмотр';$('mode').style.color=recording?'#ff6677':'#51e6c1';$('record').textContent=recording?'Остановить запись':'Начать запись';$('record').className=recording?'stop':'';$('download').disabled=!recorded.length;let sec=recorded.length?Math.floor((recorded.at(-1)[1]-recorded[0][1])/1e6):0;$('duration').textContent=String(Math.floor(sec/60)).padStart(2,'0')+':'+String(sec%60).padStart(2,'0');$('count').textContent=recorded.length?`Точек в записи: ${recorded.length}. Скачайте CSV до закрытия вкладки.`:'Запись сохраняется в этой вкладке.';let issues=[];if(lostTotal)issues.push(`Потеряно при передаче: ${lostTotal} отсчётов`);if(missedFirst!==null && missedNow>missedFirst)issues.push(`Пропущено платой: ${missedNow-missedFirst} отсчётов`);$('warning').textContent=issues.join(' · ')}
async function poll(){if(busy)return;busy=true;try{let r=await fetch('/api/data?after='+cursor,{cache:'no-store'});if(!r.ok)throw Error();let d=await r.json();lastOK=Date.now();$('connection').textContent='● Плата подключена';$('connection').style.color='#51e6c1';$('record').disabled=false;if(!initialized){cursor=d.next;initialized=true;recording=d.recording;missedFirst=d.missed;refresh();return}lostTotal+=d.lost;missedNow=d.missed;for(const s of d.samples){if(latestUs && s[1]<latestUs && latestUs-s[1]>2e9){live=[]}latestUs=s[1];live.push(s);if(s[3])recorded.push(s)}if(live.length){let end=live.at(-1)[1];live=live.filter(s=>end-s[1]<=maxWindowUs && end>=s[1]);$('adc').textContent='ADC '+live.at(-1)[2]}cursor=d.next;recording=d.recording;refresh()}catch(e){if(Date.now()-lastOK>1500){$('connection').textContent='● Нет связи с платой';$('connection').style.color='#ffad89';$('record').disabled=true;live=[];analyse()}}finally{busy=false}}if(!useBLE){setInterval(poll,150);poll()} else {
  $('bleconnect').style.display='inline-block'; $('connection').textContent='Bluetooth не подключён';
  $('bleconnect').onclick=async()=>{try{
    bleDevice=await navigator.bluetooth.requestDevice({filters:[{services:['54f00001-9a9f-4aa2-b170-2d117753b001']}]});
    bleDevice.addEventListener('gattserverdisconnected',()=>{$('connection').textContent='Bluetooth отключён';$('record').disabled=true;bleCommand=null;live=[];analyse()});
    const gatt=await bleDevice.gatt.connect(), service=await gatt.getPrimaryService('54f00001-9a9f-4aa2-b170-2d117753b001');
    bleCommand=await service.getCharacteristic('54f00003-9a9f-4aa2-b170-2d117753b001');
    const data=await service.getCharacteristic('54f00002-9a9f-4aa2-b170-2d117753b001');
    data.addEventListener('characteristicvaluechanged',e=>{lastOK=Date.now();const v=e.target.value;if(v.byteLength!==15)return;const seq=v.getUint32(0,true), us=v.getUint32(4,true), delta=v.getUint16(8,true), flags=v.getUint8(14);
      if(bleLastSeq!==null && seq>bleLastSeq+1)lostTotal+=seq-bleLastSeq-1; bleLastSeq=seq+1;
      for(const row of [[seq,us,v.getUint16(10,true),flags&1],[seq+1,(us+delta)>>>0,v.getUint16(12,true),flags&2?1:0]]){if(latestUs && row[1]<latestUs && latestUs-row[1]>2e9)live=[];latestUs=row[1];live.push(row);if(row[3])recorded.push(row)}
      let end=live.at(-1)[1];while(live.length && (end-live[0][1]>maxWindowUs || end<live[0][1]))live.shift();$('adc').textContent='ADC '+live.at(-1)[2];recording=!!(flags&2);refresh();
    });await data.startNotifications();bleLastSeq=null;$('record').disabled=false;$('connection').textContent='● Bluetooth подключён';$('connection').style.color='#51e6c1';$('bleconnect').textContent='Переподключить';
  }catch(e){$('connection').textContent='Ошибка Bluetooth';$('warning').textContent=String(e)}};
}
$('record').onclick=async()=>{if(!recording && recorded.length&&!confirm('Начать новую запись? Скачайте текущую запись до продолжения.'))return;if(!recording){recorded=[];lostTotal=0;missedFirst=missedNow}try{if(useBLE){if(!bleCommand)throw Error('Bluetooth отключён');await bleCommand.writeValue(new TextEncoder().encode(recording?'0':'1'))}else{await fetch('/api/record?on='+(recording?'0':'1'),{method:'POST'});await poll()}}catch(e){alert('Нет связи с платой')}};
$('download').onclick=()=>{if(!recorded.length)return;let first=recorded[0][1], wrap=0, prev=first;let rows=['sequence,time_us,elapsed_us,adc_raw'];for(const s of recorded){if(s[1]<prev && prev-s[1]>2e9)wrap+=4294967296;prev=s[1];rows.push(`${s[0]},${s[1]},${s[1]+wrap-first},${s[2]}`)}let blob=new Blob([rows.join('\n')+'\n'],{type:'text/csv'}),a=document.createElement('a');a.href=URL.createObjectURL(blob);a.download='ecg-'+new Date().toISOString().replaceAll(':','-')+'.csv';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000)};
</script></body></html>)PAGE";
