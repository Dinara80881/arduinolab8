// Usage: node scripts/check-live.mjs https://your-project.vercel.app
// Read-only checks; does not access or modify visitor data.
const site=process.argv[2];
if(!site||!/^https:\/\//i.test(site)){
 console.error('HTTPS жарияланған мекенжайын көрсетіңіз: node scripts/check-live.mjs https://your-site.vercel.app');
 process.exit(2);
}
const base=site.replace(/\/+$/,'');
const paths=['/','/assets/styles.css','/assets/app.js','/assets/data.js','/assets/quiz.js','/assets/code/lab01.ino','/assets/code/lab15.ino','/assets/diagrams/lab01.svg','/assets/diagrams/lab15.svg','/assets/video/LED_Blink_Tinkercad_Lesson1.mp4','/assets/video/Servo_Barrier_Tinkercad_Lesson9.mp4','/assets/downloads/ArduinoLab8_Adistemelik_Qural.docx'];
let failures=0;
for(const path of paths){
 try{
  const r=await fetch(base+path,{method:'GET',headers:path.endsWith('.mp4')?{'Range':'bytes=0-1023'}:{},signal:AbortSignal.timeout(20000),redirect:'follow'});
  const good=r.status===200||(path.endsWith('.mp4')&&r.status===206);
  console.log(good?'OK':'ERROR',r.status,path,r.url);
  if(!good)failures++;
  if(path==='/'&&good){
   const t=await r.text();
   if(!t.includes('ArduinoLab 8')){console.error('Басты бет күткен мазмұнды қайтармады');failures++}
  }else if(good)await r.body?.cancel();
 }catch(e){console.error('ERROR',path,e.message);failures++}
}
console.log(failures?`Тексеру аяқталды: ${failures} қате табылды`:'Тексерілген жария URL ресурстары дұрыс ашылды');
if(failures)process.exit(1);
