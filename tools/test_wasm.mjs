// SPDX-License-Identifier: GPL-3.0-only
// Exercise the real compiled native SDK ABI using synthetic audio, without drawing.
import assert from 'node:assert/strict';
import fs from 'node:fs';
const mod = new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const rates = [44100,44118,48000,88200,96000];
for (const rate of rates) {
  const requests = [];
  let audio = false;
  const host = {
    vibe_host_request: id => { assert(!audio); requests.push(id); },
    vibe_host_log: () => { assert(!audio); },
    vibe_host_store: () => { assert(!audio); return -1; }
  };
  const x = new WebAssembly.Instance(mod,{env:host}).exports;
  x.vibe_wasm_init(rate);
  assert(requests.includes(2), 'input enabled on init');
  assert.equal(x.vibe_wasm_flows(),2);
  assert.equal(x.vibe_wasm_param_count(),10);
  let sample = 0;
  function block(n, input = true) {
    const io = new Float32Array(x.memory.buffer,x.vibe_wasm_io(),1024);
    const dry = new Float32Array(n);
    for(let i=0;i<n;++i) {
      dry[i] = input ? 0.6*Math.sin(2*Math.PI*441*(sample+i)/rate) : 0;
      io[i] = dry[i];
    }
    sample += n;
    io.fill(NaN,256,768);
    audio = true; x.vibe_wasm_audio(n,input ? 1 : 0); audio = false;
    let difference = 0;
    for(let i=0;i<n;++i) {
      const l = io[256+i], r = io[512+i];
      assert(Number.isFinite(l) && l>=-1 && l<=1 && l===r, 'valid dual mono output');
      difference += Math.abs(l-dry[i]);
    }
    for(let i=n;i<256;++i) assert(Number.isNaN(io[256+i]) && Number.isNaN(io[512+i]),'output block bounds');
    return difference/n;
  }
  assert.equal(block(256),0,'startup dry passthrough');
  for(let fx=0;fx<4;++fx) {
    x.vibe_wasm_param_set(0,fx);
    x.vibe_wasm_param_set(1,100);
    x.vibe_wasm_param_set(2+2*fx,80);
    x.vibe_wasm_param_set(3+2*fx,70);
    for(let n=1;n<=256;++n) block(n);
    let delta = 0;
    for(let k=0;k<32;++k) delta+=block(256);
    assert(delta/32>0.001,`effect ${fx} must alter real input at ${rate}`);
  }
  x.vibe_wasm_param_set(1,0);
  for(let k=0;k<8;++k) block(256);
  assert.equal(block(127),0,'dry automation restores input');
  assert.equal(block(33,false),0,'no input is silence in bypass');
  // Exercise physical soft keys with down=1, value=0; no drawing needed to operate audio.
  x.vibe_wasm_event(3,0,1,0,0);
  assert.equal(x.vibe_wasm_param_value(0),0);
  x.vibe_wasm_event(3,4,1,0,0);
  assert(x.vibe_wasm_param_value(1)>0);
  for(let k=0;k<8;++k) block(256);
  assert(block(128)>0.001);
  // Screen is optional for audio; exercise it separately, including the HOME page.
  const ptr=x.vibe_wasm_draw();
  assert(new Uint16Array(x.memory.buffer,ptr,480*320).some(v=>v!==0));
  x.vibe_wasm_event(3,17,1,0,0); x.vibe_wasm_draw();
  x.vibe_wasm_event(3,16,1,0,0); x.vibe_wasm_draw();
  console.log(`WASM ${rate} Hz: real input, all 4 effects, 1..256 frames, automation, soft keys, GUI-independent audio PASS`);
}
