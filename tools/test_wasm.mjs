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
  assert.equal(x.vibe_wasm_param_count(),44);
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
  assert.equal(block(256),0,'first audio callback dry before ANY event or draw');
  x.vibe_wasm_param_set(20,0); // deterministic transport tests in manual mode
  const enc=(id,v)=>x.vibe_wasm_event(4,id,0,v,0);
  // Distinct control roles, no encoder click required.
  enc(4,1);assert.equal(x.vibe_wasm_param_value(0),1,'A selects lane');
  const before=x.vibe_wasm_param_value(4);
  enc(0,1);assert.equal(x.vibe_wasm_param_value(4),before+1,'1 adjusts parameter');
  assert.equal(x.vibe_wasm_param_value(0),1,'1 must not change lane');
  enc(5,1);assert.equal(x.vibe_wasm_param_value(4),58,'B selects BASE after USER');
  enc(5,0.25);enc(5,0.25);enc(5,0.25);assert.equal(x.vibe_wasm_param_value(4),58,'fractional detents do not skip presets');
  enc(5,0.25);assert.equal(x.vibe_wasm_param_value(4),30,'B selects SOFT');
  x.vibe_wasm_param_set(4,30);x.vibe_wasm_param_set(5,25); // host echo
  for(let i=0;i<4;++i)block(256);assert(block(128)>0.001,'stopped B audition audible');
  enc(5,1);assert.equal(x.vibe_wasm_param_value(4),80,'B selects HARD after equal-value echoes');
  enc(5,1);assert.equal(x.vibe_wasm_param_value(4),30,'B selects PULSE');
  enc(4,-1);assert.equal(x.vibe_wasm_param_value(0),0);
  for(let i=0;i<4;++i)block(256);assert.equal(block(128),0,'lane change cancels preview');
  enc(3,1);assert.equal(x.vibe_wasm_param_value(18),121,'4 adjusts BPM');
  button(1); // live
  for(let fx=0;fx<10;++fx){
    const p=fx<8?2+2*fx:21+2*(fx-8);
    x.vibe_wasm_param_set(p,80);x.vibe_wasm_param_set(p+1,70);
    pad(fx,1);for(let n=1;n<=256;++n)block(n);
    let sum=0;for(let i=0;i<32;++i)sum+=block(256);
    assert(sum/32>0.0005,`lane ${fx} must alter input at ${rate}`);
    pad(fx,0);for(let i=0;i<4;++i)block(256);
    assert.equal(block(127),0,'release returns dry');
  }
  for(let fx=10;fx<19;++fx){
    x.vibe_wasm_param_set(0,fx);x.vibe_wasm_param_set(26+2*(fx-10),65);x.vibe_wasm_param_set(27+2*(fx-10),70);
    button(2);let sum=0;for(let i=0;i<Math.ceil(rate/256);++i)sum+=block(256);
    assert(sum>0.005,`new family ${fx} affects audio`);
    button(2);for(let i=0;i<4;++i)block(256);assert.equal(block(128),0);
  }
  x.vibe_wasm_param_set(0,0);
  // Multiple lanes held at once. Master bypass independent of lane masks.
  pad(0,1);pad(1,1);for(let i=0;i<4;++i)block(256);
  assert(block(128)>0.001);
  x.vibe_wasm_param_set(1,0);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0);
  x.vibe_wasm_param_set(1,100);
  button(13);assert.equal(x.vibe_wasm_param_value(25),1,'K4 bypass');
  for(let i=0;i<4;++i)block(256);assert.equal(block(128),0);
  button(13);assert.equal(x.vibe_wasm_param_value(25),0);
  for(let i=0;i<4;++i)block(256);assert(block(128)>0.001);
  pad(0,0);pad(1,0);
  for(let i=0;i<4;++i)block(256);
  button(0);x.vibe_wasm_param_set(0,0);enc(6,1);enc(6,-1);button(2); // first step without pads or encoder push
  button(8);button(7); // rotate right then left, preserving first step
  x.vibe_wasm_param_set(0,1);pad(0,1);pad(0,0); // overlap
  x.vibe_wasm_param_set(18,120);button(23); // dedicated PLAY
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
  button(22);for(let i=0;i<4;++i)block(256);
  assert.equal(block(33,false),0);
  const reqBefore=requests.filter(i=>i===2).length;
  button(5);assert.equal(requests.filter(i=>i===2).length,reqBefore+1,'F6 retries input explicitly');
  assert.equal(block(128),0,'late input dry without FX change');
  assert.equal(block(127),0,'STOP clears live and stops pattern');
  button(1);
  const midi=(st,n,v)=>x.vibe_wasm_event(5,0,0,0,st|(n<<8)|(v<<16));
  midi(0x99,36,100);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0,'raw disabled by default');
  button(12);
  assert.equal(x.vibe_wasm_param_value(19),1);
  midi(0x90,36,100);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0,'raw channel filter');
  midi(0x99,36,100);for(let i=0;i<4;++i)block(256);
  assert(block(128)>0.001);
  midi(0x99,36,0);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0,'velocity zero releases');
  button(21);
  let frames=0;
  while(frames<step*1.25){block(128);frames+=128;}
  midi(0x99,38,100);
  while(frames<step*2.35){block(128);frames+=128;}
  midi(0x89,38,0);button(21);
  button(22);for(let i=0;i<4;++i)block(256);
  button(0);button(23);
  let overdub=0,blank=0;frames=0;
  while(frames<step*3.8){const d=block(128);if(frames>step*1.4&&frames<step*1.8)overdub+=d;if(frames>step*3.3&&frames<step*3.7)blank+=d;frames+=128;}
  assert(overdub>0.001,'recorded step replays without draw');
  assert.equal(blank,0,'unrecorded step stays dry');
  button(22);for(let i=0;i<4;++i)block(256);
  const dv=new DataView(x.memory.buffer),tp=x.vibe_wasm_transport();
  dv.setInt32(tp,1,true);dv.setInt32(tp+4,0,true);dv.setFloat32(tp+8,120,true);
  dv.setInt32(tp+12,4,true);dv.setInt32(tp+16,4,true);
  button(23);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0,'stopped host is authoritative');
  dv.setInt32(tp+4,1,true);dv.setFloat64(tp+24,0,true);
  for(let i=0;i<4;++i)block(256);assert(block(128)>0.001,'host plays first step');
  x.vibe_wasm_param_set(0,0);button(3);x.vibe_wasm_param_set(0,1);button(3);
  for(let i=0;i<4;++i)block(256);assert.equal(block(128),0,'F4 mutes both pattern lanes without erasing');
  button(3);x.vibe_wasm_param_set(0,0);button(3);
  for(let i=0;i<4;++i)block(256);assert(block(128)>0.001,'unmute restores pattern');
  dv.setFloat64(tp+24,0.75,true);
  for(let i=0;i<4;++i)block(256);assert.equal(block(128),0,'host seeks to blank step');
  button(22);dv.setFloat64(tp+24,0,true);
  for(let i=0;i<4;++i)block(256);assert.equal(block(128),0,'local STOP inhibits running host pattern');
  dv.setInt32(tp+4,0,true);x.vibe_wasm_event(8,0,0,0,0);
  // Verify native stereo routing preserves different input channels in bypass.
  x.vibe_wasm_param_set(1,0);for(let i=0;i<4;++i)block(256);
  const sio=new Float32Array(x.memory.buffer,x.vibe_wasm_io(),1024);
  for(let i=0;i<127;++i){sio[i]=0.22;sio[768+i]=-0.43;}
  audio=true;x.vibe_wasm_audio(127,3);audio=false;
  for(let i=0;i<127;++i){assert.equal(sio[256+i],sio[i]);assert.equal(sio[512+i],sio[768+i]);}
  // A fresh instance, with no supplied input, must request it once on a
  // physical control action, not require a change of effect selection.
  const retries=[];
  const y=new WebAssembly.Instance(mod,{env:{
    vibe_host_request:id=>retries.push(id),vibe_host_log:()=>{},
    vibe_host_store:()=>-1
  }}).exports;
  y.vibe_wasm_init(rate);
  assert.equal(retries.filter(id=>id===2).length,1);
  y.vibe_wasm_audio(64,0);
  y.vibe_wasm_event(3,1,1,0,0); // F2 LIVE
  assert.equal(retries.filter(id=>id===2).length,2,'first gesture retries missing input');
  y.vibe_wasm_event(3,1,1,0,0);
  assert.equal(retries.filter(id=>id===2).length,2,'retry bounded');
  y.vibe_wasm_event(3,17,1,0,0); // HOME help
  y.vibe_wasm_event(3,5,1,0,0); // INPUT available while help visible
  assert.equal(retries.filter(id=>id===2).length,3);
  y.vibe_wasm_event(3,13,1,0,0);
  assert.equal(y.vibe_wasm_param_value(25),1,'bypass works in help');
  y.vibe_wasm_event(3,13,1,0,0);
  assert.equal(y.vibe_wasm_param_value(25),0);
  const late=new Float32Array(y.memory.buffer,y.vibe_wasm_io(),1024);
  for(let i=0;i<64;++i)late[i]=0.23;
  y.vibe_wasm_audio(64,1);
  for(let i=0;i<64;++i)assert.equal(late[256+i],late[i],'late dry input, no FX turn');
  // STOP must clear a held live lane while help is visible.
  button(16);button(1);x.vibe_wasm_param_set(1,100);
  pad(0,1);for(let i=0;i<4;++i)block(256);assert(block(128)>0.001);
  button(17);button(22);for(let i=0;i<4;++i)block(256);
  assert.equal(block(128),0,'STOP clears held FX while help visible');
  button(17);pad(0,0);
  // Box-only workflow: no pad, keyboard, touch, or encoder press.
  const z=new WebAssembly.Instance(mod,{env:{vibe_host_request:()=>{},vibe_host_log:()=>{},vibe_host_store:()=>-1}}).exports;
  z.vibe_wasm_init(rate);z.vibe_wasm_param_set(20,0);
  let frame=0;
  function zblock(n){
    const io=new Float32Array(z.memory.buffer,z.vibe_wasm_io(),1024);
    let sum=0;for(let i=0;i<n;++i)io[i]=0.35*Math.sin(2*Math.PI*441*(frame+i)/rate);
    z.vibe_wasm_audio(n,1);frame+=n;
    for(let i=0;i<n;++i)sum+=Math.abs(io[256+i]-io[i]);
    return sum/n;
  }
  const zb=(id,down=1)=>z.vibe_wasm_event(3,id,down,0,0);
  zb(21); // REC; starts local clock and LIVE
  zb(2); // F3 latch selected lane, records at playhead
  for(let i=0;i<Math.ceil(step*0.55/128);++i)zblock(128);
  zb(2);zb(21);zb(22); // release, disarm, stop
  for(let i=0;i<4;++i)zblock(256);
  zb(0);zb(23); // GRID, PLAY
  for(let i=0;i<4;++i)zblock(256);
  assert(zblock(128)>0.001,'Box-only recorded first step replays');
  for(let i=0;i<Math.ceil(step*1.3/128);++i)zblock(128);
  assert.equal(zblock(128),0,'unpainted second step dry');
  zb(6);zb(23);zb(6,0); // SHIFT + PLAY: re-mark bar, no BPM change
  for(let i=0;i<4;++i)zblock(256);
  assert(zblock(128)>0.001,'Box-only manual phase reset returns to recorded first step');
  assert.equal(z.vibe_wasm_param_value(18),120);
  zb(17);zb(22);for(let i=0;i<4;++i)zblock(256);
  assert.equal(zblock(128),0,'STOP remains global in help');
  // A fresh instance exercises real bank menus using physical controls.
  const k=new WebAssembly.Instance(mod,{env:{vibe_host_request:()=>{},vibe_host_log:()=>{},vibe_host_store:()=>-1}}).exports;
  k.vibe_wasm_init(rate);const kb=id=>k.vibe_wasm_event(3,id,1,0,0);
  kb(0);kb(0);kb(4);kb(2);kb(16); // GRID, BANK, NEXT, APPLY, RETURN
  kb(23);let diff=0;
  for(let j=0;j<Math.ceil(rate/256);++j){
    const io=new Float32Array(k.memory.buffer,k.vibe_wasm_io(),1024);
    for(let i=0;i<256;++i)io[i]=0.35*Math.sin(2*Math.PI*441*(j*256+i)/rate);
    k.vibe_wasm_audio(256,1);for(let i=0;i<256;++i)diff+=Math.abs(io[256+i]-io[i]);
  }
  assert(diff>1,'factory pattern loaded audible scheduled effects');
  kb(22);
  const ptr=x.vibe_wasm_draw();
  assert(new Uint16Array(x.memory.buffer,ptr,480*320).some(v=>v!==0));
  button(4);x.vibe_wasm_draw();button(17);x.vibe_wasm_draw();button(16);x.vibe_wasm_draw();
  console.log(`WASM ${rate} Hz: nineteen effect lanes, pattern bank, overlap, stereo bypass, variable blocks, transport, MIDI, overdub and host seek/stop PASS`);
}
