// SPDX-License-Identifier: GPL-3.0-only
// Test-only local page: use the actual pinned SDK worklet and controller module.
// The page supplies real IndexedDB storage and simulated controller ports;
// it is not the public Playground page or a physical controller connection.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import http from 'node:http';
import path from 'node:path';
import {chromium} from 'playwright';
const wasm=fs.readFileSync(process.argv[2]);
const sdk=path.resolve(process.argv[3]);
const profile=JSON.parse(fs.readFileSync('controllers/smc-pad-pocket-configured.json','utf8'));
const server=http.createServer((req,res)=>{
    const p=new URL(req.url,'http://localhost').pathname;
    if(p==='/'){res.setHeader('content-type','text/html');res.end('<!doctype html><meta charset="utf-8"><title>Pocket FX qualification</title>');}
    else if(p==='/pocket-fx-vibe.wasm'){res.setHeader('content-type','application/wasm');res.end(wasm);}
    else if(p==='/controllers.json'){res.setHeader('content-type','application/json');res.end(JSON.stringify([profile]));}
    else if(/^\/sdk\/[a-zA-Z0-9._-]+\.js$/.test(p)){
        try{res.setHeader('content-type','text/javascript');res.end(fs.readFileSync(path.join(sdk,path.basename(p))));}catch{res.writeHead(404);res.end();}
    }else{res.writeHead(404);res.end();}
});
await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
let browser;
try{
    browser=await chromium.launch({channel:'chrome',headless:true,args:['--no-sandbox','--autoplay-policy=no-user-gesture-required','--disable-dev-shm-usage']});
    const context=await browser.newContext(),page=await context.newPage();
    page.setDefaultTimeout(15000);
    page.on('pageerror',e=>console.log('PAGE ERROR',e.message));
    const url='http://127.0.0.1:'+server.address().port;
    async function boot(){
        await page.goto(url);
        return page.evaluate(async()=>{
            const {Controllers}=await import('/sdk/controllers.js');
            const db=await new Promise((ok,no)=>{const r=indexedDB.open('pfx-qualification',1);r.onupgradeneeded=()=>r.result.createObjectStore('files');r.onsuccess=()=>ok(r.result);r.onerror=()=>no(r.error);});
            function read(){return new Promise((ok,no)=>{const s=db.transaction('files').objectStore('files'),c=s.openCursor(),result={};c.onsuccess=()=>{const p=c.result;if(p){result[p.key]=p.value;p.continue();}else ok(result);};c.onerror=()=>no(c.error);});}
            function write(k,v){return new Promise((ok,no)=>{const t=db.transaction('files','readwrite'),s=t.objectStore('files');if(v===null)s.delete(k);else s.put(v,k);t.oncomplete=ok;t.onerror=()=>no(t.error);});}
            const ctx=new AudioContext({sampleRate:48000});
            await ctx.audioWorklet.addModule('/sdk/worklet.js');
            const module=await WebAssembly.compileStreaming(fetch('/pocket-fx-vibe.wasm'));
            const node=new AudioWorkletNode(ctx,'vibe-host',{numberOfInputs:1,numberOfOutputs:1,outputChannelCount:[2],processorOptions:{module,store:await read(),fwid:'pocket-fx-vibe',media:[]}});
            let ready,drawResolve,errors=[],writes=Promise.resolve(),sent=[],events=[];
            const waitReady=new Promise(resolve=>ready=resolve);
            node.port.onmessage=e=>{const d=e.data;
                if(d.t==='ready')ready(d);
                if(d.t==='crash'){errors.push(d.error);ready(d);}
                if(d.t==='store')writes=writes.then(()=>write(d.name,d.data));
                if(d.t==='frame'&&drawResolve){const f=drawResolve;drawResolve=null;f(d);}
            };
            const input=new OscillatorNode(ctx,{frequency:441}),amp=new GainNode(ctx,{gain:0.31}),analyser=new AnalyserNode(ctx,{fftSize:2048}),mute=new GainNode(ctx,{gain:0});
            input.connect(amp).connect(node).connect(analyser).connect(mute).connect(ctx.destination);input.start();
            await ctx.resume();
            const r=await Promise.race([waitReady,new Promise((_,no)=>setTimeout(()=>no(Error('worklet init timeout')),5000))]);
            if(r.t==='crash')throw Error(r.error);
            node.port.postMessage({t:'edwant',on:true});
            function ev(type,id,down,value=0,midi=0){events.push({type,id,down,value,midi});node.port.postMessage({t:'ev',type,id,down,value,midi});}
            function button(id){ev(3,id,1);ev(3,id,0);}
            function enc(id,value){ev(4,id,0,value);}
            function param(i,v){node.port.postMessage({t:'pset',i,v});}
            function frame(){return new Promise((resolve,reject)=>{let timer=setTimeout(()=>{drawResolve=null;reject(Error('frame timeout '+errors.join(';')));},3000);drawResolve=d=>{clearTimeout(timer);resolve(d);};node.port.postMessage({t:'draw'});});}
            const delay=ms=>new Promise(r=>setTimeout(r,ms));
            const ctl=new Controllers(ev,()=>{},()=>{});
            const profiles=await (await fetch('/controllers.json')).json();ctl.profiles=profiles;
            ctl.lpOut={send:m=>sent.push(Array.from(m))};ctl.lpMode(1);
            async function led(){const f=await frame();ctl.lastLed=-1000;ctl.lights(f.leds,f.padx);return {pad0:new Float32Array(f.leds)[16],rgb:ctl.lpState.get(81),sent:sent.slice(),values:f.pv};}
            window.h={button,enc,param,ev,frame,led,delay,events,sent,errors,ctl,flush:async()=>{await writes;return read();},
                inputGain:v=>amp.gain.setValueAtTime(v,ctx.currentTime),rms:()=>{const d=new Float32Array(analyser.fftSize);analyser.getFloatTimeDomainData(d);return Math.sqrt(d.reduce((a,b)=>a+b*b,0)/d.length);}};
            return {sdk:r.sdk,sampleRate:r.sampleRate,state:ctx.state};
        });
    }
    const result=await boot();assert.equal(result.sampleRate,48000);assert.equal(result.state,'running');
    const before=await page.evaluate(async()=>{await h.delay(400);return h.rms()});
    assert(before>0.15&&before<0.30,'actual browser dry RMS '+before);
    const reconnect=await page.evaluate(async()=>{h.inputGain(0);await h.delay(600);const silent=h.rms();h.button(12);h.button(0);h.button(0);h.inputGain(0.31);await h.delay(300);const restored=h.rms();h.inputGain(0);await h.delay(600);h.button(1);await h.delay(150);const test=h.rms();await h.delay(600);const after=h.rms();h.inputGain(0.31);h.button(10);await h.delay(250);return {silent,restored,test,after};});
    assert(reconnect.silent<0.001&&reconnect.restored>0.15&&reconnect.test>0.015&&reconnect.after<0.001,JSON.stringify(reconnect));
    console.log('Actual worklet silent input recovery and explicit output test PASS',JSON.stringify(reconnect));
    const controller=await page.evaluate(async()=>{
        h.param(20,0);h.param(0,0);h.param(2,12);h.param(3,10);
        let a=await h.led();
        h.ctl.launchpad([0x90,81,127]);await h.delay(80);let b=await h.led();
        h.ctl.launchpad([0x80,81,0]);await h.delay(80);let c=await h.led();
        h.ctl.generic('SMC-PAD Pocket',[0x99,36,100]);await h.delay(80);let d=await h.led();
        h.ctl.generic('SMC-PAD Pocket',[0x99,36,0]);await h.delay(80);let e=await h.led();
        h.ctl.generic('SMC-PAD Pocket',[0x99,52,100]);h.ctl.generic('SMC-PAD Pocket',[0x89,52,0]);
        h.ctl.generic('SMC-PAD Pocket',[0x99,53,100]);h.ctl.generic('SMC-PAD Pocket',[0x89,53,0]);
        return {levels:[a.pad0,b.pad0,c.pad0,d.pad0,e.pad0],rgb:[a.rgb,b.rgb,c.rgb],events:h.events,sysex:e.sent.filter(m=>m[0]===240&&m[1]===0&&m[2]===32&&m[3]===41&&m.at(-1)===247).length};
    });
    assert(controller.levels[1]>0.9&&controller.levels[2]<0.3&&controller.levels[3]>0.9&&controller.levels[4]<0.3,JSON.stringify(controller.levels));
    assert(controller.rgb[0]!==controller.rgb[1]&&controller.rgb[0]===controller.rgb[2]);assert(controller.sysex>=3);
    for(const id of [23,22])assert(controller.events.some(e=>e.type===3&&e.id===id&&e.down===1));
    console.log('SDK controller translation and Launchpad LED SysEx (mock ports) PASS',JSON.stringify({levels:controller.levels,sysex:controller.sysex}));
    const bank=await page.evaluate(async()=>{
        h.button(11);h.enc(6,1);h.enc(4,20);h.enc(5,20);let highlight=await h.frame();h.button(24);await h.delay(150);
        const f=await h.frame(),pv=f.pv;return {values:[pv[23],pv[2],pv[6]],highlightLink:highlight.link,appliedLink:f.link,events:h.events.slice(-10)};
    });
    console.log('BANK ordered event and frame evidence',JSON.stringify(bank));assert.deepEqual(bank.values,[6,6,250],'actual worklet BANK + DATA recall');
    console.log('Actual SDK single-encoder BANK recall PASS');
    const transition=await page.evaluate(async()=>{
        h.param(18,120);h.button(23);await h.delay(120);
        h.button(11);h.enc(6,19);h.button(24);await h.delay(120);
        const queued=(await h.frame()).pv[6];
        await h.delay(2100);const applied=(await h.frame()).pv[6];
        h.button(11);h.enc(6,-19);h.button(24);h.button(11);h.button(4);h.button(16);
        await h.delay(2100);const canceled=(await h.frame()).pv[6];
        h.ev(3,6,1);h.button(22);h.ev(3,6,0);await h.delay(350);
        h.button(11);h.enc(6,-19);h.button(24);await h.delay(150);
        return {queued,applied,canceled,back:(await h.frame()).pv[6],errors:h.errors};
    });
    assert.deepEqual([transition.queued,transition.applied,transition.canceled,transition.back],[250,273,273,250]);assert.equal(transition.errors.length,0);
    console.log('Actual SDK next-bar recall / UNQUEUE / panic / stopped recall PASS',JSON.stringify(transition));
    const stored=await page.evaluate(async()=>{
        // Restore INIT before the independent storage fixture.
        h.button(11);h.enc(6,-1);h.button(24);await h.delay(100);
        // LEVEL gain mode produces an unambiguous silence test on the real worklet.
        h.param(0,8);h.param(21,6);h.param(22,0);h.button(14);h.button(3);await h.delay(400);let wet=h.rms();
        h.button(4);h.enc(6,6);h.button(1);await h.delay(200);
        h.button(22);h.button(15);h.button(24);await h.delay(150);
        h.ev(3,6,1);h.button(11);h.ev(3,6,0);await h.delay(150);h.button(24);await h.delay(250);
        let files=await h.flush();return {wet,files:Object.fromEntries(Object.entries(files).map(([k,v])=>[k,v.byteLength])),errors:h.errors};
    });
    assert(stored.wet<0.005,'actual browser sustained wet gain RMS '+stored.wet);
    assert(stored.files['sounds.v1']>0&&stored.files['pat-00.v1']>0,JSON.stringify(stored));assert.equal(stored.errors.length,0);
    console.log('Actual SDK AudioWorklet stereo processing and IndexedDB writes PASS',JSON.stringify({dryRms:before,wetRms:stored.wet,files:stored.files}));
    await boot();
    const restored=await page.evaluate(async()=>{
        h.param(20,0);h.param(0,8);h.button(14);h.button(4);h.enc(6,-4);h.button(24);await h.delay(200);
        const sound=(await h.frame()).pv;h.button(22);h.button(15);h.button(11);
        for(let i=0;i<16;++i)h.enc(6,32);h.enc(6,-31);await h.delay(200);h.button(24);await h.delay(200);
        const pattern=(await h.frame()).pv;const led=(await h.led()).pad0;
        return {sound:[sound[21],sound[22]],pattern:[pattern[21],pattern[22]],led,errors:h.errors};
    });
    assert.deepEqual(restored.sound,[6,0]);assert.deepEqual(restored.pattern,[6,0]);assert(restored.led>0.5);assert.equal(restored.errors.length,0);
    console.log('Actual IndexedDB page reload, native sound and pattern recall PASS',JSON.stringify(restored));
}finally{if(browser)await browser.close();await new Promise(resolve=>server.close(resolve));}
