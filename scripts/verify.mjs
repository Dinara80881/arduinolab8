import {readFileSync,existsSync,readdirSync,statSync} from 'node:fs';
import {createContext,runInContext} from 'node:vm';
import {resolve,join} from 'node:path';

const root = resolve(import.meta.dirname,'..');
const errors=[];
const ok=(condition,message)=>{if(!condition)errors.push(message)};
const file=(rel)=>existsSync(join(root,rel));
for(const rel of ['index.html','assets/styles.css','assets/data.js','assets/quiz.js','assets/app.js']) ok(file(rel),`Табылмады: ${rel}`);
const context=createContext({window:{}});
for(const script of ['data.js','quiz.js']) runInContext(readFileSync(join(root,'assets',script),'utf8'),context,{filename:script});
const labs=context.window.ARDUINOLAB_DATA?.labs??[];
const quizzes=context.window.ARDUINOLAB_QUIZZES??{};
const lessonCount=15;
ok(labs.length===lessonCount,`15 сабақтың орнына ${labs.length} сабақ табылды`);
ok(Object.keys(quizzes).length===lessonCount,'15 сабақтың тесттері толық емес');
let videoCount=0, quizCount=0, codeCount=0;
for(const [index,lab] of labs.entries()) {
 const id=index+1,tag=String(id).padStart(2,'0');
 ok(lab.id===id,`№${id} идентификаторы сәйкес емес`);
 ok(typeof lab.title==='string' && lab.title.length>10,`№${id} тақырыбы жоқ`);
 ok(typeof lab.content==='string' && lab.content.length>1500,`№${id} нұсқаулығы толық емес`);
 ok(typeof lab.code==='string' && lab.code.includes('void setup()') && lab.code.includes('void loop()'),`№${id} негізгі Arduino коды дұрыс емес`);
 codeCount++;
 const refs=[`assets/code/lab${tag}.ino`,`assets/diagrams/lab${tag}.svg`,...(lab.images??[]),lab.preview,lab.video,lab.download].filter(Boolean);
 const embedded=[...lab.content.matchAll(/(?:src|href)=["'](assets\/[^"']+)["']/g)].map(x=>x[1]);
 for(const rel of [...refs,...embedded])ok(file(rel),`№${id} қолданатын файл жоқ: ${rel}`);
 if(lab.video) videoCount++;
 const q=quizzes[id]??[];
 ok(q.length===3,`№${id} тестінде 3 сұрақ болуы керек`);
 for(const [qi,quest] of q.entries()) {
   ok(quest.q?.length>5,`№${id}, сұрақ ${qi+1}: мәтін жоқ`);
   ok(Array.isArray(quest.a) && quest.a.length>=3,`№${id}, сұрақ ${qi+1}: жауаптар жетіспейді`);
   ok(Number.isInteger(quest.c) && quest.c>=0 && quest.c<quest.a.length,`№${id}, сұрақ ${qi+1}: дұрыс жауаптың индексі жарамсыз`);
 }
 quizCount+=q.length;
}
ok(videoCount===9,`Бейне саны: ${videoCount}, күтілгені 9`);
ok(quizCount===45,`Сұрақ саны: ${quizCount}, күтілгені 45`);
const index=readFileSync(join(root,'index.html'),'utf8');
for(const rel of [...index.matchAll(/(?:src|href)=["'](assets\/[^"']+)["']/g)].map(x=>x[1]))ok(file(rel),`Басты беттің ресурсы жоқ: ${rel}`);
const summary={lessons:labs.length,arduinoPrograms:codeCount,videos:videoCount,questions:quizCount,missingResources:errors.length};
console.log(JSON.stringify(summary,null,2));
if(errors.length){for(const e of errors)console.error('ERROR',e);process.exit(1)}
console.log('Файлдар, сабақтар, суреттер, кодтар мен тесттер құрылымдық тексеруден өтті.');
