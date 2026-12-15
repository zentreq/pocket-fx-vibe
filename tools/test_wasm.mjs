// SPDX-License-Identifier: GPL-3.0-only
// Test the native ABI and user-facing hardware paths, not just engine functions.
import fs from 'node:fs';
import assert from 'node:assert/strict';
const mod=new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const rates=[44100,44118,48000,88200,96000];
const ids=[[2,3,44,45,46,47,-1,-1,48],[4,5,-1,-1,-1,-1,-1,-1,49],[6,7,50,51,52,53,54,55,56],[8,9,-1,-1,-1,-1,-1,-1,57],[10,11,58,59,60,61,-1,-1,62],[12,13,-1,-1,-1,-1,-1,-1,63],[14,15,-1,-1,-1,-1,-1,-1,64],[16,17,-1,-1,-1,-1,-1,-1,65],[21,22,66,67,68,69,70,-1,71],[23,24,72,73,74,75,76,77,78],[26,27,79,80,81,82,83,84,85],[28,29,86,87,88,89,90,-1,91],[30,31,92,93,94,95,-1,-1,96],[32,33,97,98,99,100,101,102,103],[34,35,104,105,106,107,108,109,110],[36,37,111,112,113,114,115,-1,116],[38,39,117,118,119,120,121,122,123],[40,41,124,125,126,127,128,129,130],[42,43,131,132,133,134,135,-1,136]];
function host(rate,store=new Map(),fixture=null){
    let audio=false,frame=0,x;const requests=[];
    const dec=new TextDecoder();
    x=new WebAssembly.Instance(mod,{env:{vibe_host_request:id=>{assert(!audio);requests.push(id);},vibe_host_log:()=>{assert(!audio);},
        vibe_host_store:(op,np,nl,dp,dl)=>{assert(!audio);const name=dec.decode(new Uint8Array(x.memory.buffer,np,nl));if(op===1){store.set(name,new Uint8Array(x.memory.buffer,dp,dl).slice());return 0;}let b=store.get(name);if(op===2)return b?.length??-1;if(op===0&&b){let n=Math.min(dl,b.length);new Uint8Array(x.memory.buffer,dp,n).set(b.subarray(0,n));return n;}return -1;}}}).exports;
    x.vibe_wasm_init(rate);assert.equal(x.vibe_wasm_param_count(),137);assert.equal(x.vibe_wasm_flows(),2);
    function block(n=128,stereo=false,input=true){
        const io=new Float32Array(x.memory.buffer,x.vibe_wasm_io(),1024);let a=new Float32Array(n),b=new Float32Array(n);
        for(let i=0;i<n;++i){a[i]=input?(fixture?fixture(frame+i,rate,0):0.31*Math.sin((frame+i)*2*Math.PI*441/rate)+0.12*Math.sin((frame+i)*2*Math.PI*917/rate)):0;b[i]=stereo&&input?(fixture?fixture(frame+i,rate,1):0.23*Math.sin((frame+i)*2*Math.PI*713/rate)):a[i];io[i]=a[i];io[768+i]=b[i];}
        frame+=n;io.fill(NaN,256,768);audio=true;x.vibe_wasm_audio(n,input?(stereo?3:1):0);audio=false;
        let diff=0;for(let i=0;i<n;++i){const l=io[256+i],r=io[512+i];assert(Number.isFinite(l)&&Number.isFinite(r)&&Math.abs(l)<=1&&Math.abs(r)<=1);diff+=Math.abs(l-a[i])+Math.abs(r-b[i]);}
        for(let i=n;i<256;++i)assert(Number.isNaN(io[256+i])&&Number.isNaN(io[512+i]));return diff/n;
    }
    const draw=()=>x.vibe_wasm_draw(),event=(id,d)=>x.vibe_wasm_event(3,id,d,0,0),button=id=>{event(id,1);draw();event(id,0);draw();},enc=(id,v)=>{x.vibe_wasm_event(4,id,0,v,0);draw();},param=(id,v)=>x.vibe_wasm_param_set(id,v);
    const get=id=>{draw();return x.vibe_wasm_param_value(id);};
    const shift=id=>{event(6,1);button(id);event(6,0);draw();};
    const page=()=>{draw();return new TextDecoder().decode(new Uint8Array(x.memory.buffer,x.vibe_wasm_link()+4,20)).split("\0")[0];};
    return {x,block,draw,event,button,enc,param,get,requests,store,shift,page};
}
for(const rate of rates){
    let h=host(rate),{x,block,draw,event,button,enc,param,get,shift,page}=h;
    assert.equal(block(256,true),0,'dry immediately before UI interaction');
    param(20,0);param(18,120);
    enc(4,1);assert.equal(get(0),1,'A selects lane');let before=get(4);enc(0,1);assert.equal(get(4),before+5);
    enc(5,-20);assert.equal(get(1),80,'B is master mix');enc(5,20);enc(2,-1);assert(get(49)<100);assert.equal(get(1),100,'lane wet independent');
    param(0,0);button(14);assert.equal(page(),'FX EDIT');assert.equal(block(256,true),0,'enter FX remains dry');
    button(4);enc(6,-10);button(24);block(256,true);
    assert.deepEqual(ids[0].filter(i=>i>=0).map(get),[8,0,0,100,100,100,100],'8 BIT original values');
    button(4);enc(6,1);button(24);block(256,true);assert.equal(get(2),6,'RADIO bits');
    button(4);enc(6,5);button(1);assert(h.store.has('sounds.v1'));button(16);
    shift(14);enc(6,-5);button(24);block(256,true);shift(14);enc(6,5);button(24);block(256,true);
    assert.equal(get(2),6,'user sound recall');
    button(22);button(15);button(0);enc(6,6);button(24);block(256,true);
    button(7);button(24);block(256,true); // first step of bar 64
    button(14);button(2); // STEP scope
    let bits=get(2);enc(0,1);block(256,true);assert.equal(get(2),Math.min(bits+1,14));
    button(22);block(256,true);shift(11);button(24);assert(h.store.has('pat-00.v1'),'persistent pattern slot');
    const stored=h.store.get('pat-00.v1');const sv=new DataView(stored.buffer,stored.byteOffset,stored.byteLength);assert.equal(sv.getUint32(8,true),64,'stored length 64');assert.equal(sv.getUint16(28,true),Math.min(bits+1,14),'stored lane state');assert.equal((sv.getUint32(372+1008*4,true)>>>31),1,'stored final-bar cell enabled');
    const z=host(rate,h.store);z.param(20,0);z.param(0,0);z.shift(14);z.enc(6,-4);z.button(24);z.block(256,true);
    assert.equal(z.get(2),6,'persistent sound survives reinit');
    z.button(22);z.button(15);z.button(11);for(let i=0;i<16;++i)z.enc(6,32);z.enc(6,-31);z.button(24);z.block(256,true);
    assert.equal(z.get(2),Math.min(bits+1,14),'persistent pattern restores lane values');
    const dv=new DataView(z.x.memory.buffer),tp=z.x.vibe_wasm_transport();dv.setInt32(tp,1,true);dv.setInt32(tp+4,1,true);dv.setFloat32(tp+8,120,true);dv.setInt32(tp+12,4,true);dv.setInt32(tp+16,4,true);dv.setFloat64(tp+24,63*4,true);z.button(23);
    for(let i=0;i<5;++i)z.block(256,true);assert(z.block(256,true)>0.001,'64th bar is audible after restart');
    dv.setFloat64(tp+24,0,true);for(let i=0;i<5;++i)z.block(256,true);assert.equal(z.block(256,true),0,'blank first bar remains dry');
    z.button(22);dv.setInt32(tp,0,true);dv.setInt32(tp+4,0,true);z.button(10);
    z.param(0,0);z.shift(0);z.param(0,12);z.shift(1);
    z.event(0,1);z.event(1,1);for(let i=0;i<5;++i)z.block(256,true);
    assert(z.block(256,true)>0.001,'two assigned LIVE FX triggers process audio');
    z.button(15);z.button(11);z.event(0,0);z.event(1,0);for(let i=0;i<10;++i)z.block(256,true);
    assert.equal(z.block(128,true),0,'trigger releases globally across pages and overlay');
    z.button(16);z.button(13);for(let i=0;i<5;++i)z.block(256,true);assert.equal(z.block(127,true),0,'global bypass dry');
    for(let n=1;n<=256;++n)z.block(n,true);
    z.button(12);z.button(0);z.button(0);assert(z.requests.filter(i=>i===2).length>=2);
    console.log(`WASM ${rate} Hz: 0.8 LIVE/FX/SEQ, sound/64-bar storage, global trigger release, mix, bypass PASS`);
}

/* Raw controller and record regressions on the rewritten native event path. */
for(const rate of rates){
    const h=host(rate),{x,block,button,param}=h;
    const midi=(st,n,v)=>x.vibe_wasm_event(5,0,0,0,st|(n<<8)|(v<<16));
    const blocks=(n)=>{let d=0;for(let i=0;i<n;++i)d+=block(256,true);return d;};
    const dry=()=>{blocks(5);assert.equal(block(128,true),0);};
    param(20,0);param(2,12);param(3,10);midi(0x99,36,100);dry();
    param(19,1);midi(0x90,36,100);dry();
    midi(0x99,36,100);blocks(5);assert(block(128,true)>0.001);
    midi(0x99,36,0);dry();
    midi(0x99,36,100);blocks(5);button(17);midi(0x89,36,0);dry();button(16);
    for(const cc of [120,123]){midi(0x99,36,100);blocks(5);midi(0xb9,cc,0);dry();}
    midi(0x99,36,100);blocks(5);button(15);midi(0x89,36,0);dry();button(10);
    midi(0x99,36,100);blocks(5);param(19,0);dry();param(19,1);
    param(18,120);button(21);
    const step=rate/8;
    for(let i=0;i<Math.ceil(step*1.1/256);++i)block(256,true);
    midi(0x99,36,100);for(let i=0;i<Math.ceil(step*0.55/256);++i)block(256,true);
    midi(0x89,36,0);button(22);blocks(5);button(15);button(23);
    let at=0,wet=0,blank=0;while(at<step*2.7){let d=block(128,true);if(at>step*0.2&&at<step*0.7)blank+=d;if(at>step*1.3&&at<step*1.7)wet+=d;at+=128;}
    assert.equal(blank,0,'blank first step');assert(wet>0.005,'raw MIDI recorded second step');
    button(22);dry();
    console.log(`MIDI ${rate} Hz: channel filter, release, panic CC, page changes, disable, record and playback PASS`);
}
/* Wet headroom is not a master limiter. A clean full-level input must stay dry. */
{
    const h=host(48000,new Map(),(n,r,c)=>0.99*Math.sin(n*(c?0.072:0.11)));
    assert.equal(h.block(256,true),0,'loud dry input unchanged');
    h.param(0,15);h.button(14);h.button(4);h.enc(6,-6);h.button(24);h.block(256,true);h.button(3);
    for(let i=0;i<500;++i)h.block(256,true);
    h.button(13);for(let i=0;i<5;++i)h.block(256,true);assert.equal(h.block(256,true),0,'loud bypass unchanged');
    console.log('Loud dry and bypass transparency PASS');
}

/* VINYL SLOPE must be audible even with CURVE at its neutral midpoint. */
{
    function render(slope){
        const h=host(48000);
        h.param(20,0);h.param(18,128);h.param(0,13);
        const v=[300,slope,75,12,50,4,0,56,100];
        for(let i=0;i<9;++i)h.param(ids[13][i],v[i]);
        for(let i=0;i<375;++i)h.block(256,true);
        h.button(14);h.button(3);
        let sum=0;
        for(let i=0;i<750;++i)sum+=h.block(256,true);
        return sum;
    }
    const a=render(0),b=render(100);
    assert(Math.abs(a-b)>0.001,'VINYL SLOPE independently changes output at neutral CURVE');
    console.log('VINYL independent SLOPE / CURVE PASS');
}

/* Dense native processing: all 19 lanes active across a complete bar, with
   variable input levels, independent stereo, and optional host transport. */
for(const rate of rates){
    const h=host(rate,new Map(),(n,r,c)=>0.77*Math.sin(n*(c?0.043:0.067))+0.17*Math.sin(n*0.13));
    h.param(20,0);h.param(18,128);h.button(15);
    for(let i=0;i<19;++i){h.param(0,i);h.button(24);h.block(256,true);}
    for(let i=0;i<Math.ceil(rate/256);++i)h.block(256,true);
    const dv=new DataView(h.x.memory.buffer),tp=h.x.vibe_wasm_transport();
    dv.setInt32(tp,1,true);dv.setInt32(tp+4,1,true);dv.setFloat32(tp+8,128,true);dv.setInt32(tp+12,4,true);dv.setInt32(tp+16,4,true);dv.setFloat64(tp+24,0,true);h.button(23);
    let times=[],diff=0;
    for(let i=0;i<Math.ceil(rate*2/128);++i){let start=performance.now();diff+=h.block(128,true);times.push(performance.now()-start);}
    assert(diff>0.001);times.sort((a,b)=>a-b);
    console.log(`Dense 19 lanes ${rate} Hz: bounded stereo PASS; JS inclusive p99 ${times[Math.floor(times.length*0.99)].toFixed(3)} ms, block budget ${(128000/rate).toFixed(3)} ms`);
    h.button(22);h.button(13);for(let i=0;i<10;++i)h.block(256,true);assert.equal(h.block(128,true),0);
}
/* Quantized local launch: a steady annotated 120 BPM pulse train, first step
   painted, launch at 10.25s. No partially played first step. */
{
    const h=host(48000,new Map(),(n,r,c)=>{let age=(n%24000)/r;return 0.13*Math.sin(n*0.051)+(age<0.08?0.65*Math.exp(-age*45)*Math.sin(age*408):0);});
    h.param(0,0);h.param(2,12);h.param(3,10);h.button(15);h.button(24);
    let pos=0;while(pos<492000){let n=Math.min(128,492000-pos);h.block(n,true);pos+=n;}
    h.event(6,1);h.button(23);h.event(6,0);
    let first=-1;while(pos<509000){let d=h.block(128,true);if(d>0.0001&&first<0)first=pos;pos+=128;}
    assert(first>=502000&&first<=506000,`quantized launch: first processed block at ${first}`);
    console.log(`Quantized next-beat launch error ${((first-504000)/48).toFixed(2)} ms PASS`);
}


/* Approved K2 -> DATA workflow, including immediate recall with queued
   edits: exact highlighted identity before commit and values afterward. */
{
    const h=host(48000);
    h.param(20,0);h.param(18,128);h.block(256,true);
    const before=h.get(6);
    h.button(22); // STOP enqueues cancel; do not drain before recall
    h.button(11);assert.equal(h.page(),'PRESET');
    h.enc(6,1);h.enc(4,20);h.enc(5,20);h.button(16);assert.equal(h.get(6),before);
    h.button(11);h.enc(6,1);h.button(24);assert.equal(h.page(),'LIVE');h.block(256,true);
    assert.deepEqual([h.get(23),h.get(2),h.get(6)],[6,6,250]);
    h.shift(12);h.enc(6,7);h.button(24); // explicit immediate switching for this regression
    h.button(23);let diff=0;for(let i=0;i<750;++i)diff+=h.block(256,true);assert(diff>0.1);
    h.button(11);h.enc(6,19);h.button(24);h.block(256,true);assert.equal(h.get(6),273);
    h.button(11);h.button(0);h.button(24);h.block(256,true);assert.equal(h.get(6),250);
    for(const k of [14,15,12,10]){h.button(k);let back=h.page();h.button(11);assert.equal(h.page(),'PRESET');h.button(16);assert.equal(h.page(),back);}
    h.button(15);h.button(0);h.enc(6,-1);h.button(24);h.button(24);h.block(256,true);
    h.button(10);h.shift(10);assert.equal(h.page(),'LIVE','reserved looper no action');
    h.shift(12);assert.equal(h.page(),'CLOCK');h.button(16);h.shift(11);assert.equal(h.page(),'SAVE');h.button(16);
    h.button(12);h.button(0);assert.equal(h.page(),'SETUP');h.button(1);h.block(256,true);assert(h.block(128,true)>=0);
    console.log('0.8 global K map, queued edit recall, DATA-only browse, page return, reserved keys and overlays PASS');
}

/* Default next-bar recall is audio-owned. Parameter/identity publication follows commit.
   Cancel and STOP preserve the current project; host beat jumps do not invent a bar. */
{
    const h=host(48000);
    h.param(20,0);h.param(18,120);h.button(23);for(let i=0;i<40;++i)h.block(256,true);
    h.button(11);h.enc(6,1);h.button(24);
    assert.equal(h.get(6),273,'queued selection does not publish new parameters');
    for(let i=0;i<320;++i)assert.equal(h.block(256,true),0,'old INIT audio until next bar');
    assert.equal(h.get(6),273);
    for(let i=0;i<20;++i)h.block(256,true);
    assert.deepEqual([h.get(23),h.get(2),h.get(6)],[6,6,250],'new pattern at next bar');
    h.button(11);h.enc(6,19);h.button(24);h.button(11);h.button(4);h.button(16);
    for(let i=0;i<400;++i)h.block(256,true);assert.equal(h.get(6),250,'UNQUEUE cancels');
    h.button(11);h.enc(6,19);h.button(24);h.button(22);h.block(256,true);assert.equal(h.get(6),250,'STOP cancels');
    h.button(23);h.shift(12);h.enc(6,7);h.button(24);h.button(11);h.enc(6,19);h.button(24);h.block(128,true);assert.equal(h.get(6),273,'explicit immediate recall');
    console.log('Next-bar recall, old-state retention, explicit cancellation, STOP and immediate mode PASS');
}
{
    const h=host(48000),dv=new DataView(h.x.memory.buffer),tp=h.x.vibe_wasm_transport();
    h.param(20,0);dv.setInt32(tp,1,true);dv.setInt32(tp+4,1,true);dv.setFloat32(tp+8,120,true);dv.setInt32(tp+12,4,true);dv.setInt32(tp+16,4,true);
    dv.setFloat64(tp+24,3.8,true);h.button(23);h.block(128,true);h.button(11);h.enc(6,1);h.button(24);
    dv.setFloat64(tp+24,3.95,true);h.block(128,true);assert.equal(h.get(6),273);
    dv.setFloat64(tp+24,4,true);h.block(128,true);assert.equal(h.get(6),250,'host next bar commits');
    console.log('Host-controlled four-beat boundary recall PASS');
}
/* TOOLS copies cell enable and packed primary automation, not whole lane parameters. */
{
    const h=host(48000);h.param(20,0);h.param(0,0);h.param(2,12);h.param(3,10);h.button(15);h.enc(6,4);h.button(24);h.block(128,true);
    const tool=(index,confirm=false)=>{h.button(1);h.enc(6,index);h.button(24);if(confirm)h.button(24);h.block(128,true);};
    tool(0);h.button(8);tool(1,true); // copy selected lane bar 1, paste bar 2
    tool(3);h.button(7);tool(5,true); // copy bar 2, clear bar 1
    tool(4,true); // paste complete bar back
    tool(2,true); // clear just selected lane in bar 1
    h.shift(11);h.button(24);
    const saved=h.store.get('pat-00.v1');assert(saved);const d=new DataView(saved.buffer,saved.byteOffset,saved.byteLength);
    assert.equal(d.getUint32(372+4*4,true),0,'clear lane bar 1');
    assert.equal(d.getUint32(372+20*4,true),(0x80000000|12|(10<<10))>>>0,'paste exact automated pair to bar 2');
    console.log('TOOLS copy/paste/clear lane and bar exact stored cell PASS');
}
/* Panic must be dry on its first callback, clear old delay/reverb memory
   in bounded chunks and preserve the project. */
for(const rate of rates){
    const h=host(rate,new Map(),(n,r,c)=>n<r?0.25*Math.sin(n*0.07):0);
    h.param(20,0);h.param(0,17);h.button(14);h.button(3);
    for(let i=0;i<Math.ceil(rate/256);++i)h.block(256,true);
    h.shift(22);assert.equal(h.block(128,true),0,'panic first block dry');
    let worst=0;for(let i=0;i<100;++i){const start=performance.now();assert.equal(h.block(128,true),0,'panic reset dry');worst=Math.max(worst,performance.now()-start);}
    h.button(3);for(let i=0;i<Math.ceil(rate/256);++i)assert.equal(h.block(256,true),0,'no stale delay after reset');
    assert.equal(h.get(0),17,'panic keeps project/lane');
    console.log('Panic dry / reset / no stale tail '+rate+' Hz PASS; max reset callback incl JS '+worst.toFixed(3)+' ms');
}
