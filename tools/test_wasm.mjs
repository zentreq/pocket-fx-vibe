// SPDX-License-Identifier: GPL-3.0-only
// Verify the actual WASM performance rack, independent of screen draws.
import assert from 'node:assert/strict';
import fs from 'node:fs';
const mod=new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const rates=[44100,44118,48000,88200,96000];
for(const rate of rates){
  let audio=false;const requests=[];
  const x=new WebAssembly.Instance(mod,{env:{
    vibe_host_request:id=>{assert(!audio);requests.push(id);},
    vibe_host_log:()=>{assert(!audio);},
    vibe_host_store:()=>{assert(!audio);return -1;}
  }}).exports;
  x.vibe_wasm_init(rate);
  assert(requests.includes(2));assert.equal(x.vibe_wasm_flows(),2);
  assert.equal(x.vibe_wasm_param_count(),19);
  let sample=0;
  function block(n,input=true){
    const io=new Float32Array(x.memory.buffer,x.vibe_wasm_io(),1024);
    const dry=new Float32Array(n);
    for(let i=0;i<n;++i){dry[i]=input?0.35*Math.sin(2*Math.PI*441*(sample+i)/rate):0;io[i]=dry[i];}
    sample+=n;io.fill(NaN,256,768);
    audio=true;x.vibe_wasm_audio(n,input?1:0);audio=false;
    let delta=0;
    for(let i=0;i<n;++i){const l=io[256+i],r=io[512+i];assert(Number.isFinite(l)&&l>=-1&&l<=1&&l===r);delta+=Math.abs(l-dry[i]);}
    for(let i=n;i<256;++i)assert(Number.isNaN(io[256+i])&&Number.isNaN(io[512+i]));
    return delta/n;
  }
  const button=id=>x.vibe_wasm_event(3,id,1,0,0);
  const pad=(id,down)=>x.vibe_wasm_event(1,id,down,down?1:0,0);
  assert.equal(block(256),0,'empty pattern dry');
  button(1); // live
  for(let fx=0;fx<8;++fx){
    x.vibe_wasm_param_set(2+2*fx,80);x.vibe_wasm_param_set(3+2*fx,70);
    pad(fx,1);for(let n=1;n<=256;++n)block(n);
    let sum=0;for(let i=0;i<32;++i)sum+=block(256);
    assert(sum/32>0.0005,`lane ${fx} must alter input at ${rate}`);
    pad(fx,0);for(let i=0;i<4;++i)block(256);
    assert.equal(block(127),0,'release returns dry');
  }
  // Multiple lanes held at once. Master bypass independent of lane masks.
  pad(0,1);pad(1,1);for(let i=0;i<4;++i)block(256);
  assert(block(128)>0.001);
  x.vibe_wasm_param_set(1,0);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0);
  x.vibe_wasm_param_set(1,100);pad(0,0);pad(1,0);
  for(let i=0;i<4;++i)block(256);
  button(0);x.vibe_wasm_param_set(0,0);pad(0,1);pad(0,0); // first step
  x.vibe_wasm_param_set(0,1);pad(0,1);pad(0,0); // overlap
  x.vibe_wasm_param_set(18,120);button(3); // local play
  let wet=0;let dry=0;let at=0;
  const step=rate/8;
  while(at<step*2.7){
    const n=128;const d=block(n);
    if(at>step*0.2&&at<step*0.8)wet+=d;
    if(at>step*1.3&&at<step*1.7)dry+=d;
    at+=n;
  }
  assert(wet>0.005,'first programmed step wet');
  assert.equal(dry,0,'unpainted second step dry');
  button(3);for(let i=0;i<4;++i)block(256);
  assert.equal(block(33,false),0);
  const ptr=x.vibe_wasm_draw();
  assert(new Uint16Array(x.memory.buffer,ptr,480*320).some(v=>v!==0));
  button(4);x.vibe_wasm_draw();button(17);x.vibe_wasm_draw();button(16);x.vibe_wasm_draw();
  console.log(`WASM ${rate} Hz: eight live lanes, overlap, dry/master bypass, variable blocks, programmed steps and GUI-independent audio PASS`);
}
