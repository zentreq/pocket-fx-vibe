// SPDX-License-Identifier: GPL-3.0-only
// Original flat manual diagrams. No embedded font binaries or reference glyph data.
import fs from 'node:fs';
import path from 'node:path';
function buildDiagrams(){
  const ink="#292a2b",screen="#414449",displayText="#f1f1ed",ivory="#efeee8",wood="#b89a6d",rgb=["#efa5e7","#f2acc7","#a4dff2","#f5d477","#a0e8c7","#efeee8"];
  // An original simple 5x7 block alphabet for schematic display lettering.
  // It uses conventional pixel geometry, not extracted glyphs or font files.
  const glyphs={
    A:["01110","11011","10001","10001","11111","10001","10001"],
    B:["11110","10001","10001","11110","10001","10001","11110"],
    C:["01111","11000","10000","10000","10000","11000","01111"],
    D:["11100","10010","10001","10001","10001","10010","11100"],
    E:["11111","10000","10000","11110","10000","10000","11111"],
    F:["11111","10000","10000","11110","10000","10000","10000"],
    G:["01111","10000","10000","10111","10001","10001","01111"],
    H:["10001","10001","10001","11111","10001","10001","10001"],
    I:["111","010","010","010","010","010","111"],
    J:["00111","00010","00010","00010","00010","10010","01100"],
    K:["10001","10010","10100","11000","10100","10010","10001"],
    L:["10000","10000","10000","10000","10000","10000","11111"],
    M:["10001","11011","10101","10101","10001","10001","10001"],
    N:["10001","11001","11001","10101","10011","10011","10001"],
    O:["01110","10001","10001","10001","10001","10001","01110"],
    P:["11110","10001","10001","11110","10000","10000","10000"],
    Q:["01110","10001","10001","10001","10101","10010","01101"],
    R:["11110","10001","10001","11110","10100","10010","10001"],
    S:["01111","10000","10000","01110","00001","00001","11110"],
    T:["11111","00100","00100","00100","00100","00100","00100"],
    U:["10001","10001","10001","10001","10001","10001","01110"],
    V:["10001","10001","10001","10001","01010","01010","00100"],
    W:["10001","10001","10001","10101","10101","11011","10001"],
    X:["10001","10001","01010","00100","01010","10001","10001"],
    Y:["10001","10001","01010","00100","00100","00100","00100"],
    Z:["11111","00001","00010","00100","01000","10000","11111"],
    "0":["01110","10001","10011","10101","11001","10001","01110"],
    "1":["010","110","010","010","010","010","111"],
    "2":["01110","10001","00001","00010","00100","01000","11111"],
    "3":["11110","00001","00001","01110","00001","00001","11110"],
    "4":["00010","00110","01010","10010","11111","00010","00010"],
    "5":["11111","10000","10000","11110","00001","00001","11110"],
    "6":["00111","01000","10000","11110","10001","10001","01110"],
    "7":["11111","00001","00010","00100","01000","01000","01000"],
    "8":["01110","10001","10001","01110","10001","10001","01110"],
    "9":["01110","10001","10001","01111","00001","00010","11100"],
    ".":["0","0","0","0","0","0","1"],
    ":":["0","1","1","0","1","1","0"],
    "/":["00001","00001","00010","00100","01000","10000","10000"],
    "-":["000","000","000","111","000","000","000"],
    "+":["00000","00100","00100","11111","00100","00100","00000"],
    "*":["00000","10101","01110","11111","01110","10101","00000"],
    "%":["11001","11010","00010","00100","01000","01011","10011"],
    " ":["000","000","000","000","000","000","000"]
  };
  const esc=s=>String(s).replaceAll("&","&amp;").replaceAll("<","&lt;").replaceAll(">","&gt;").replaceAll('"',"&quot;");
  const out={};
  const text=(x,y,s,size=20,cls="ink",anchor="start",fit="")=>`<text x="${x}" y="${y}" font-size="${size}" class="${cls}" text-anchor="${anchor}"${fit?` data-fit="${fit}"`:""}>${esc(s)}</text>`;
  const rect=(x,y,w,h,fill="none",stroke="none",rx=3)=>`<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="${rx}" fill="${fill}" stroke="${stroke}"/>`;
  const line=(x,y,X,Y,stroke="currentColor",sw=2)=>`<path d="M${x} ${y}L${X} ${Y}" stroke="${stroke}" stroke-width="${sw}" fill="none" stroke-linecap="round"/>`;
  const circ=(x,y,r,fill="none",stroke="none")=>`<circle cx="${x}" cy="${y}" r="${r}" fill="${fill}" stroke="${stroke}" stroke-width="1.5"/>`;
  const outline=(x,y,w,h)=>`<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="5" class="outline"/>`;
  const arrow=(x,y,X,Y=y)=>{let a=Math.atan2(Y-y,X-x),b=a+.55,c=a-.55;return `<g class="arrow">${line(x,y,X,Y,"currentColor",2)}<path d="M${X-10*Math.cos(b)} ${Y-10*Math.sin(b)}L${X} ${Y}L${X-10*Math.cos(c)} ${Y-10*Math.sin(c)}" stroke="currentColor" fill="none" stroke-width="2"/></g>`;};
  const pixel=(x,y,s,scale=2,fill=displayText,anchor="start",fit="")=>{
    const chars=[...s.toUpperCase()].map(c=>{if(!glyphs[c])throw Error("unsupported pixel character "+c);return glyphs[c]});
    let width=chars.reduce((v,g)=>v+g[0].length+1,0)-1;
    let dx=anchor==="middle"?Math.floor(width*scale/2):anchor==="end"?width*scale:0;
    let xx=x-dx,paths=[];
    for(const g of chars){for(let row=0;row<7;row++)for(let col=0;col<g[row].length;col++)if(g[row][col]==="1")paths.push(`M${xx+col*scale} ${y+row*scale}h${scale}v${scale}h-${scale}z`);xx+=(g[0].length+1)*scale;}
    return `<g class="pixel" role="img" aria-label="${esc(s)}"${fit?` data-fit="${fit}"`:""}><path d="${paths.join("")}" fill="${fill}" shape-rendering="crispEdges"/></g>`;
  };
  const button=(x,y,w,h,label,fill=ivory,size=17)=>rect(x,y,w,h,fill,"#777874",3)+text(x+w/2,y+h/2+size*.33,label,size,"keylabel","middle",`${x+3} ${y+2} ${w-6} ${h-4}`);
  const knob=(x,y,r)=>circ(x,y,r,ink,"#777a7b")+line(x,y-r+5,x,y-r+13,"#eeeee8",2);
  const externalKnob=(x,y,r)=>circ(x,y,r,ink,"#777a7b")+circ(x,y,r+8,"none","#888b8c")+line(x,y-r+4,x,y-r+15,ivory,2);
  const svg=(id,w,h,title,body)=>`<svg xmlns="http://www.w3.org/2000/svg" width="${w}" height="${h}" viewBox="0 0 ${w} ${h}" role="img" aria-labelledby="${id}-title"><title id="${id}-title">${esc(title)}</title>
<style>
  text { font-family: "Univers 45 Light", "Univers LT Std 45 Light", "Univers Next", Univers, "Helvetica Neue", Arial, sans-serif; font-weight: 400; }
  .ink { fill: #7e8388; } .muted { fill: #7e8388; }
  .device { fill: #efeee8; } .keylabel { fill: #26282a; }
  .outline { fill: none; stroke: #878b8f; stroke-width: 1.5; }
  .arrow { color: #777d82; }
  @media (prefers-color-scheme: dark) {
    .ink { fill: #d3d5d7; } .muted { fill: #b7bbbf; }
    .outline { stroke: #8d9297; } .arrow { color: #a7abb0; }
  }
</style>
${body}
</svg>\n`;
  const add=(id,w,h,title,body)=>out[id+".svg"]=svg(id,w,h,title,body);
  // One complete 480x320 logical display, using the firmware's actual areas.
  // Every example retains header, visible content, preset strip, four value
  // columns and all six contextual captions. No stretching or cropped crops.
  const neutral="#303236",cell="#414449",panel2="#50545a";
  const label=(x,y,s,scale=1.5,fill=displayText)=>pixel(x,y,s,scale,fill);
  function displayFrame(view,group,name,soft,values,{queued=false,run=true,dirty=false,bar="1/2"}={}){
    let s='<rect class="display-frame" x="0" y="0" width="480" height="320" rx="0" fill="'+neutral+'"/>';
    s+=rect(0,0,480,3,rgb[2],"none",0)+label(10,9,"POCKET FX",2)+label(160,8,view,1.5,rgb[2]);
    s+=label(10,27,"WET 100",1.3)+label(150,27,"128.0",1.5)+label(210,27,"MAN",1.3)+label(10,45,bar,1.3);
    s+=label(276,8,"IN",1.2)+label(276,23,"OUT",1.2)+rect(304,10,66,7,cell,"none",0)+rect(304,25,66,7,cell,"none",0)+rect(304,10,44,7,rgb[4],"none",0)+rect(304,25,38,7,rgb[3],"none",0);
    s+=label(395,12,run?"RUN":"STOP",1.5)+label(395,28,"STEREO",1.25,rgb[4])+label(395,44,run?"FX ON":"DRY",1.25);
    s+=rect(8,198,464,18,cell,"none",0)+label(12,203,group,1.2,rgb[2])+label(127,203,name,1.2);
    if(dirty)s+=label(281,203,"*",1.2,rgb[3]);
    if(queued)s+=label(300,203,"NEXT",1.2,rgb[3])+label(336,203,"RATCHET ROLL",1.2);
    for(let i=0;i<4;i++){let x=9+i*117;let [n,v]=values[i];s+=rect(x,218,108,60,cell,"none",0)+label(x+5,223,n,1.25)+circ(x+22,258,15,"#55595e")+line(x+22,258,x+28,250,rgb[2],2)+label(x+43,249,v,1.65);}
    for(let i=0;i<6;i++)s+=rect(i*80+1,282,78,37,cell,"none",0)+label(i*80+6,296,soft[i],1.3);
    return s;
  }
  const liveValues=[["BITS","10"],["RATE","1920"],["FX MIX","67"],["BPM","128.0"]];
  const liveKeys=["LOOP","CRUSH","LEVEL","HOLD","ASSIGN","TAP"];
  const seqKeys=["LENGTH","TOOLS","PAINT","ERASE","MUTE","TAP"];
  const editKeys=["BANK-","BANK+","ALL","AUDIT","SOUND","TAP"];
  function liveDisplay(overlay=false){
    let s=displayFrame("LIVE","GLITCH","GLITCH GRID",overlay?["CAT-","CAT+","LOAD","","","BACK"]:liveKeys,liveValues,{queued:false});
    if(!overlay){
      for(let j=0;j<3;j++){let x=10+j*155;s+=rect(x,60,148,63,cell,"none",0)+label(x+8,78,liveKeys[j],1.6,rgb[j])+label(x+8,103,String(j+1),1.2);}
      for(let j=0;j<16;j++)s+=rect(10+j*29,133,25,17,j===4?rgb[2]:cell,"none",0);
      for(let j=0;j<19;j++)s+=rect(10+j*24,160,20,20,[0,2,9].includes(j)?rgb[j%5]:cell,"none",0);
      s+=label(10,183,"ACTIVE FX",1.2)+label(310,183,"MASTER WET",1.2)+label(426,182,"100",1.5,rgb[2]);
    }else{
      // Visible parts of the underlying live workspace outside the modal.
      s+=rect(10,60,32,63,cell,"none",0)+rect(438,60,30,63,cell,"none",0);
      s+=rect(10,133,32,17,cell,"none",0)+rect(438,133,30,17,cell,"none",0);
      s+=rect(10,160,32,20,cell,"none",0)+rect(438,160,30,20,cell,"none",0);
      s+=rect(42,57,396,140,"#242527","none",0)+rect(44,59,392,136,"#45484d","none",0)+rect(44,59,392,2,rgb[2],"none",0);
      s+=label(54,67,"PRESET",1.3)+label(129,67,"STUTTER",1.5,rgb[2])+label(349,67,"1/18",1.3);
      s+=rect(52,106,376,29,"#60646a","none",0)+rect(52,106,3,29,rgb[2],"none",0)+label(62,115,"RATCHET ROLL",1.5);
      s+=label(66,141,"STUTTER TRIPLET 2",1.3)+label(54,163,"TURN DATA / CLICK TO LOAD",1.25)+label(54,180,"NEXT BAR / RETURN BACK",1.25);
    }
    return s;
  }
  function seqDisplay(){
    let s=displayFrame("PATTERN","BASIC","INIT",seqKeys,[["BITS","10"],["RATE","2824"],["FX MIX","100"],["BPM","128.0"]],{dirty:true,queued:false});
    const names=["CRUSH","TREM","FILTER","DRIVE","PHASER","WAH","FUZZ","NOISE","LEVEL","LOOP"];
    for(let j=0;j<4;j++)s+=label(87+j*96,45,String(j+1),1.2);
    for(let j=0;j<10;j++){let y=58+j*14;s+=rect(8,y,464,13,j===0?panel2:"#3b3e42","none",0)+rect(8,y,3,13,rgb[j%5],"none",0)+label(16,y+2,names[j],1.25);
      for(let k=0;k<16;k++){let x=86+k*24,on=(j===0&&(k===4||k===12))||(j===2&&k===8)||(j===9&&k===0);
        s+=rect(x,y+2,20,10,on?rgb[j%5]:k%4===0?"#55595e":cell,"none",0);
        if(j===0&&k===4)s+=rect(x,y,20,13,"none","#f1f1ed",0);
        if(k===8)s+=rect(x+8,y+2,4,10,ivory,"none",0);
      }
    }
    return s;
  }
  function fxDisplay(){
    let s=displayFrame("FX EDIT","BASIC","INIT",editKeys,[["BITS","8"],["RATE","48000"],["DRIVE","100"],["LOW","100"]],{run:false,dirty:true});
    s+=label(10,66,"CRUSH",2.4,rgb[2])+label(10,95,"8 BIT",1.5)+label(350,66,"BANK 1",1.5)+label(350,95,"COARSE",1.3)+label(350,114,"ALL",1.3);
    return s;
  }
  add("grid",480,320,"Complete sequencer display, 480 by 320",seqDisplay());
  add("editor",480,320,"Complete FX display, 480 by 320",fxDisplay());
  add("bank",480,320,"Complete BANK overlay on LIVE, 480 by 320",liveDisplay(true));
  add("triggers",480,320,"Complete LIVE display with assigned triggers, 480 by 320",liveDisplay());
  add("cover",800,156,"Pocket FX VIBE operation manual",
      text(18,38,"pocket fx vibe",30)+text(18,90,"operation manual",45)+text(20,132,"0.8.1-dev",20,"muted")+rgb.map((c,i)=>rect(540+i*41,46,32,36,c,"#777874",3)).join(""));
  // Proportions and control locations follow the supplied physical reference.
  let box=rect(18,18,764,316,ink,"none",5)+rect(18,12,25,328,wood,"none",3)+rect(757,12,25,328,wood,"none",3);
  for(let i=1;i<=4;i++)box+=line(18+i*5,18,18+i*5,334,"#92784e",1)+line(757+i*5,18,757+i*5,334,"#92784e",1);
  box+=knob(65,59,15)+text(65,88,"VOL",13,"device","middle");
  for(let i=0;i<3;i++){let y=116+i*45;box+=circ(65,y,15,ivory)+text(65,y+5,["↩","⌂","⇧"][i],18,"keylabel","middle");}
  box+='<g transform="translate(120 43) scale(0.43333333333333335)">'+liveDisplay()+'</g>';
  for(let i=0;i<6;i++)box+=button(120+i*35,188,32,24,"F"+(i+1),ivory,12);
  for(let i=0;i<4;i++){let x=393+i*66;box+=knob(x,61,19)+text(x,98,String(i+1),15,"device","middle");}
  box+=knob(718,61,25)+text(718,103,"DATA",15,"device","middle");
  for(let i=0;i<6;i++)box+=button(364+i*64,140,56,31,"K"+(i+1),rgb[i],15);
  for(let i=0;i<5;i++)box+=button(120+i*43,270,37,35,["−","+","●","■","▶"][i],i===4?rgb[4]:ivory,18);
  box+=text(222,323,"transport",13,"device","middle")+text(405,294,"VIBE Box",24,"device")+knob(644,284,20)+text(644,321,"A",14,"device","middle")+knob(718,284,20)+text(718,321,"B",14,"device","middle");
  add("box",800,352,"VIBE Box, front panel controls",box);
  add("architecture",800,160,"Permanent primary K keys and SHIFT functions",
      ["LIVE","BANK","SETUP","BYPASS","FX","SEQ"].map((s,i)=>button(13+i*130,18,123,53,"K"+(i+1),rgb[i],21)+text(74.5+i*130,97,s,19,"ink","middle")+text(74.5+i*130,133,["looper*","save","clock","mixer*","sounds","song*"][i],16,"muted","middle")).join(""));
  add("data",800,210,"Turn DATA to browse, click to confirm",
      outline(12,12,378,138)+outline(410,12,378,138)+externalKnob(201,86,33)+externalKnob(599,86,33)+`<path class="arrow" d="M155 51 Q201 10 247 51 M155 51l2 -13 M155 51l13 -2 M247 51l-2 -13 M247 51l-13 -2" stroke="currentColor" stroke-width="2" fill="none"/>`+`<path d="M589 85l7 8l15 -17" stroke="${ivory}" stroke-width="3" fill="none"/>`+text(201,180,"turn to browse",23,"ink","middle")+text(599,180,"click to confirm",23,"ink","middle"));
  add("signal-flow",800,180,"Input, active effects, master wet and output",
      [ [12,134,"input"],[212,155,"active FX"],[446,155,"master wet"],[670,118,"output"] ].map(([x,w,s])=>outline(x,23,w,62)+text(x+w/2,61,s,22,"ink","middle")).join("")+arrow(146,54,208)+arrow(367,54,442)+arrow(601,54,666)+`<path d="M79 85V134H524V85" stroke="#8a8e93" stroke-width="2" fill="none" stroke-dasharray="6 5"/>`+text(301,160,"dry reference / bypass",18,"muted","middle"));
  add("audio-routing",800,147,"Common to BlackHole to VIBE to physical output",
      ["Common","BlackHole","VIBE input","speakers"].map((s,i)=>outline(12+i*201,18,173,68)+text(98.5+i*201,48,s,20,"ink","middle")+text(98.5+i*201,72,["source","2 channels","line input","output"][i],15,"muted","middle")+(i<3?arrow(185+i*201,52,209+i*201):"")).join("")+text(400,125,"do not route output back into BlackHole",19,"muted","middle"));
  add("effects",800,152,"Four effect families",
      ["time","texture","tone","space"].map((s,i)=>outline(12+i*196,12,188,117)+rect(24+i*196,25,23,23,rgb[i],"#777874",2)+text(59+i*196,44,s,22)+text(106+i*196,83,["loop / vinyl","grain / crush","filter / tonal","delay / level"][i],17,"ink","middle")+text(106+i*196,108,["repeat","modulate","shape","echo"][i],16,"muted","middle")).join(""));
  let clock=line(45,76,755,76,"#8a8e93",2);
  for(let i=0;i<5;i++)clock+=line(60+i*170,56,60+i*170,91,"#8a8e93",2)+text(60+i*170,42,String(i+1),20,"ink","middle");
  clock+=line(152,55,152,99,"#b58e50",3)+arrow(152,106,230)+text(145,133,"SHIFT+PLAY",17,"ink","end")+text(230,133,"bar 1",18,"ink")+text(230,159,"next credible beat",17,"muted");
  add("clock",800,176,"Next-beat launch after SHIFT+PLAY",clock);
  add("save",800,126,"Stop, open SAVE, choose slot, confirm",
      ["STOP","SHIFT+K2","user slot","click DATA"].map((s,i)=>(i<2?button(12+i*199,17,172,49,s,i===1?rgb[1]:ivory,19):outline(12+i*199,17,172,49)+text(98+i*199,49,s,20,"ink","middle"))+(i<3?arrow(184+i*199,42,207+i*199):"")).join("")+text(400,105,"click again to confirm an overwrite",20,"muted","middle"));
  let diag=button(12,17,170,47,"K3 SETUP",rgb[2],19)+arrow(182,40,208)+button(208,17,170,47,"F1 AUDIO",ivory,19)+arrow(378,40,404)+button(404,17,170,47,"F2 TEST",ivory,19)+arrow(574,40,598)+outline(598,17,190,47)+text(693,47,"hear tone?",20,"ink","middle")+line(693,64,693,88,"#8a8e93")+line(213,88,693,88,"#8a8e93")+line(213,88,213,106,"#8a8e93")+line(603,88,603,106,"#8a8e93")+outline(12,106,378,88)+outline(410,106,378,88)+text(201,137,"yes — check input",22,"ink","middle")+text(201,166,"source / input / stream",18,"muted","middle")+text(599,137,"no — check output",22,"ink","middle")+text(599,166,"device / volume / mute",18,"muted","middle");
  add("diagnostics",800,211,"Output test diagnostic path",diag);
  return out;
}
const assets=buildDiagrams();
const dir='docs/wiki/assets';
for(const [name,svg] of Object.entries(assets)){
 const p=path.join(dir,name);
 if(process.argv.includes('--check')){if(fs.readFileSync(p,'utf8')!==svg)throw Error('Regenerate '+p+' using node tools/draw_manual.mjs');}
 else fs.writeFileSync(p,svg);
}
console.log(Object.keys(assets).length+' manual diagrams '+(process.argv.includes('--check')?'verified':'generated'));
