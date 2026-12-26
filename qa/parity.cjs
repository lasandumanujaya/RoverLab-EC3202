const fs=require('node:fs'),cp=require('node:child_process'),assert=require('node:assert/strict');
const bytes=fs.readFileSync('engine.wasm'),mod=new WebAssembly.Module(bytes);
const {command,readState}=new WebAssembly.Instance(mod).exports;
let random=9921257;
function rnd(limit){random=(random*48271)%2147483647;return random%limit}
const ops=[[9,0],[6,0],[6,0],[6,0],[7,0],[8,0],[0,0]];
for(let i=0;i<10000;i++){
 let op=i%125?[1,1,2,2,3,3,4,5,5,5,6,6,6,7,7,8][rnd(16)]:9;
 let arg=op===3?rnd(123)-2:rnd(29)-1;
 ops.push([op,arg]);
}
const reference=cp.execFileSync('./qa/reference',[],{input:ops.map(a=>a.join(' ')+'\n').join(''),encoding:'utf-8',maxBuffer:10*1024*1024}).split('\n');
for(const [i,[op,arg]] of ops.entries()){
 let row=command(op,arg)+',';
 for(let k=0;k<20;k++){
  let len=[2,4,6,12,19].includes(k)?readState(k-1):[7,9,10].includes(k)?26:1;
  for(let index=0;index<len;index++)row+=readState(k,index)+',';
 }
 assert.equal(row,reference[i],'difference at '+i);
}
console.log(ops.length+' C++ / WASM full-state comparisons passed');
