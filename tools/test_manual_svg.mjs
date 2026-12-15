// SPDX-License-Identifier: GPL-3.0-only
// Test SVG geometry and actual browser typography, in light and dark modes.
import fs from 'node:fs';
import path from 'node:path';
import assert from 'node:assert/strict';
import {chromium} from 'playwright';
const dir='docs/wiki/assets',names=fs.readdirSync(dir).filter(n=>n.endsWith('.svg')).sort();
const out=process.env.MANUAL_PREVIEW_DIR||'manual-preview';
fs.mkdirSync(out,{recursive:true});
const browser=await chromium.launch({channel:'chrome',headless:true,args:['--no-sandbox','--disable-dev-shm-usage']});
const errors=[];
try {
  const page=await browser.newPage({viewport:{width:900,height:1200}});
  for(const mode of ['light','dark']){
    await page.emulateMedia({colorScheme:mode});
    for(const name of names){
      const svg=fs.readFileSync(path.join(dir,name),'utf8');
      if(['grid.svg','editor.svg','bank.svg','triggers.svg'].includes(name))assert(svg.includes('viewBox="0 0 480 320"'),name+' full display ratio');
      await page.setContent('<!doctype html><meta charset="utf-8"><style>body{margin:0;color-scheme:'+mode+';background:'+(mode==='dark'?'#0d1117':'#ffffff')+'}svg{display:block;width:100%;height:auto;max-width:800px}</style>'+svg);
      await page.evaluate(()=>document.fonts.ready);
      const result=await page.evaluate(()=>{
        const svg=document.querySelector('svg'),v=svg.viewBox.baseVal;
        const labels=[...svg.querySelectorAll('text,g.pixel')].map(e=>{
          const b=e.getBBox(),fit=e.getAttribute('data-fit');
          const matrix=svg.getCTM().inverse().multiply(e.getCTM());
          const pts=[[b.x,b.y],[b.x+b.width,b.y],[b.x,b.y+b.height],[b.x+b.width,b.y+b.height]].map(([x,y])=>new DOMPoint(x,y).matrixTransform(matrix));
          const xs=pts.map(p=>p.x),ys=pts.map(p=>p.y);
          return {label:e.getAttribute('aria-label')||e.textContent,x:Math.min(...xs),y:Math.min(...ys),w:Math.max(...xs)-Math.min(...xs),h:Math.max(...ys)-Math.min(...ys),fit:fit?fit.split(' ').map(Number):null};
        });
        const errors=[],tol=1.5;
        for(const screen of svg.querySelectorAll('.display-frame')){const b=screen.getBBox();if(b.width!==480||b.height!==320)errors.push('display must retain 480x320');}
        const within=(a,x,y,w,h)=>a.x>=x-tol&&a.y>=y-tol&&a.x+a.w<=x+w+tol&&a.y+a.h<=y+h+tol;
        for(const a of labels){
          if(!within(a,v.x,v.y,v.width,v.height))errors.push('out of viewBox: '+JSON.stringify(a));
          if(a.fit&&!within(a,...a.fit))errors.push('out of control bounds: '+JSON.stringify(a));
        }
        for(let i=0;i<labels.length;i++)for(let j=i+1;j<labels.length;j++){
          const a=labels[i],b=labels[j],dx=Math.min(a.x+a.w,b.x+b.w)-Math.max(a.x,b.x),dy=Math.min(a.y+a.h,b.y+b.h)-Math.max(a.y,b.y);
          if(dx>2&&dy>2)errors.push('overlap: '+a.label+' / '+b.label+' ('+dx.toFixed(1)+' × '+dy.toFixed(1)+')');
        }
        const ink=svg.querySelector('.ink'),fill=ink?getComputedStyle(ink).fill:null;
        return {errors,count:labels.length,fill};
      });
      if(result.fill)assert.equal(result.fill,mode==='dark'?'rgb(211, 213, 215)':'rgb(126, 131, 136)',name+' theme');
      for(const e of result.errors)errors.push(mode+' '+name+': '+e);
      console.log(mode+' '+name+': '+result.count+' labels, '+result.errors.length+' geometry issues');
    }
    // Render the same external-image usage as the Wiki. Two viewport sizes.
    for(const width of [390,900]){
      await page.setViewportSize({width,height:1000});
      const imgs=names.map(n=>'<figure><img alt="'+n+'" src="data:image/svg+xml;base64,'+Buffer.from(fs.readFileSync(path.join(dir,n))).toString('base64')+'"><figcaption>'+n+'</figcaption></figure>').join('');
      await page.setContent('<!doctype html><meta charset="utf-8"><style>html{color-scheme:'+mode+'}body{margin:16px;background:'+(mode==='dark'?'#0d1117;color:#e6edf3':'#fff;color:#24292f')+';font:16px Arial,sans-serif}figure{margin:0 0 30px}img{display:block;max-width:100%;height:auto}figcaption{margin-top:8px;opacity:.7}</style>'+imgs);
      await page.evaluate(async()=>{await Promise.all([...document.images].map(i=>i.decode()));});
      const fit=await page.evaluate(()=>[...document.images].every(i=>i.complete&&i.naturalWidth>0&&i.getBoundingClientRect().right<=innerWidth));
      assert(fit,'images fit '+mode+' '+width);
      await page.screenshot({path:path.join(out,mode+'-'+width+'.png'),fullPage:true});
    }
  }
  assert.equal(errors.length,0,errors.join('\n'));
  console.log('All '+names.length+' SVGs: no intersecting label boxes or out-of-bounds labels; both themes and mobile/desktop previews passed.');
}finally{await browser.close();}
