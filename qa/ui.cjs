const {chromium}=require('playwright');
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const {pathToFileURL}=require('node:url');
const pageFile=path.resolve(process.argv[2]||'index.html');
const chrome=[process.env.CHROMIUM_PATH, process.env.ROBOT_CHROME,
 path.join(__dirname,'browser/chromium'), chromium.executablePath(),
 process.env.PROGRAMFILES && path.join(process.env.PROGRAMFILES, 'Google/Chrome/Application/chrome.exe'),
 process.env['PROGRAMFILES(X86)'] && path.join(process.env['PROGRAMFILES(X86)'], 'Microsoft/Edge/Application/msedge.exe'),
 '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
 '/usr/bin/google-chrome', '/usr/bin/chromium'].find(file=>file&&fs.existsSync(file));
const errors=[];
async function test(browser, width, height){
 const p=await browser.newPage({viewport:{width,height},reducedMotion:'reduce',isMobile:width<=450,hasTouch:width<=450});
 const shot=name=>p.screenshot({path:path.join(__dirname,name+'-'+width+'.png'),fullPage:true});
 p.on('pageerror',e=>errors.push(e.message));
 p.on('dialog',d=>d.accept());
 p.on('console',msg=>{if(msg.type()==='error')errors.push(msg.text())});
 p.setDefaultTimeout(2500);
 const click=async id=>p.locator('#'+id).click();
 const sensor=async cm=>{await p.fill('#cm',String(cm)); await click('queueAdd')};
 const state=()=>p.evaluate(()=>{
   const r=window.readState,a=k=>Array.from({length:r(k)},(_,i)=>r(k+1,i));
   return {pos:r(0),route:a(1),queue:a(3),history:a(5),bst:a(11),target:r(13),next:r(14),last:r(15),mode:document.querySelector('#status')?.innerText};
 });
 const check=async expected=>{
  const got=await state();
  for(const k of Object.keys(expected)) assert.deepEqual(got[k],expected[k],k+' mismatch at '+width+': '+JSON.stringify(got));
 };
 const layout=async()=>{
  assert.equal(await p.locator('[id^=cell-]').count(),25);
  const info=await p.evaluate(()=>{
   const nodes=Array.from(document.querySelectorAll('button,input,main,header,section,form'));
   return {overflow:document.documentElement.scrollWidth-window.innerWidth,clipped:nodes.filter(n=>n.getBoundingClientRect().right>window.innerWidth+.5||n.getBoundingClientRect().left<-.5).map(n=>n.id||n.className)};
  });
  assert.equal(info.overflow,0,JSON.stringify({width,...info}));
  if(info.clipped.length)console.warn('Check clipping',width,info.clipped);
 };
 try{
  await p.goto(pathToFileURL(pageFile).href);
  await p.waitForFunction(()=>typeof window.readState==='function');
  await p.waitForSelector('#cell-25');
  await p.evaluate(()=>document.fonts.ready);
  await shot('initial');await layout();
  await click('demo');
  await check({pos:1,route:[1,3,13,15,25],target:3,queue:[75,35,12],history:[1],bst:[7,9,17,21]});
  if (![390,1440].includes(width))return;
  await click('step');await check({pos:2,history:[1,2],queue:[35,12],last:75});
  await click('step');await check({pos:3,history:[1,2,3],queue:[12],last:35});
  await click('step');await check({pos:3,history:[1,2,3],queue:[],last:12,bst:[7,8,9,17,21]});
  await shot('blocked');await layout();
  await click('back');await check({pos:2,history:[1,2],target:3});
  await click('rewind');await check({pos:1,history:[1],target:3,last:-1,bst:[7,8,9,17,21]});
  await click('clear');await check({pos:1,route:[1],queue:[],history:[1],bst:[]});
  await click('waypoint');await click('cell-25');await check({route:[1,25],next:2});
  await click('obstacle');await click('cell-2');await check({next:6,bst:[2]});
  await click('cell-6');await check({next:0,bst:[2,6]});
  await click('cell-2');await check({next:2,bst:[6]});
  await sensor(20);await sensor(30);await check({queue:[20,30]});
  await click('process');await check({queue:[30],pos:1,bst:[2,6],last:20});
  await click('cell-6');await check({next:6,bst:[2]});
  await click('step');await check({pos:6,last:30,queue:[]});
  await click('waypoint');await click('cell-25');await check({pos:1,route:[1]});
  await click('cell-3');await check({route:[1,3]});
  await click('run');await p.waitForFunction(()=>window.readState(13)===0,undefined,{timeout:12000});
  await check({pos:3,history:[1,6,7,8,3],target:0});
  await shot('success');await layout();
  console.log('Functional flow passed',width);
 }catch(e){
   console.error(errors);
   await shot('error');
   console.error(await p.locator('body').innerText().then(s=>s.slice(-1250)));
   throw e;
 }finally{await p.close()}
}
(async()=>{
 const browser=await chromium.launch({headless:true,executablePath:chrome,args:['--disable-gpu']});
 try{
  for(const [w,h] of [[1440,900],[390,844],[320,670],[768,980],[920,680],[1024,768],[1366,768]])await test(browser,w,h);
  assert.deepEqual(errors,[]);
  console.log('UI checked on all seven viewport sizes');
 }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1});
