/* SPDX-License-Identifier: GPL-3.0-only */
/* Independently authored rhythmic gain and circular-buffer repeat engines. */
#include "original.h"
static float slew(float x,float y,float step){float d=y-x;return d>step?x+step:d< -step?x-step:y;}
float original_gate(pfx_original *s,float x,float rate,float bpm,unsigned a,unsigned b){
    unsigned divisions=1+a/64;
    float duty=0.10f+0.8f*(float)b/255;
    s->gate_phase+=bpm*(float)(divisions*4)/(60*rate);
    if(s->gate_phase>=1)s->gate_phase-=1;
    s->gate_gain=slew(s->gate_gain,s->gate_phase<duty?1:0,1.0f/(rate*0.002f));
    return x*s->gate_gain;
}
float original_repeat(pfx_original *s,float x,float rate,float bpm,unsigned a,unsigned b,int active){
    if(active&&!s->frozen){
        unsigned division=1u<<(a/64);
        unsigned len=(unsigned)(rate*30.0f/(bpm*(float)division));
        if(len>PFX_HISTORY)len=PFX_HISTORY;
        if(len>s->filled)len=s->filled;
        if(len>=32){
            s->repeat_length=len;s->repeat_start=(s->write+PFX_HISTORY-len)%PFX_HISTORY;
            s->repeat_pos=0;s->frozen=1;
        }
    }
    if(!active)s->frozen=0;
    if(!s->frozen){
        float bounded=x>0.999969f?0.999969f:x< -1?-1:x;
        s->history[s->write]=(int16_t)(bounded*32768);
        if(++s->write==PFX_HISTORY)s->write=0;
        if(s->filled<PFX_HISTORY)++s->filled;
        return x;
    }
    unsigned p=s->repeat_pos;
    float y=(float)s->history[(s->repeat_start+p)%PFX_HISTORY]/32768;
    /* Short seam fade to live signal rather than hard discontinuity. */
    unsigned edge=(unsigned)(rate*0.003f);
    if(edge>s->repeat_length/4)edge=s->repeat_length/4;
    unsigned dist=p<s->repeat_length-1-p?p:s->repeat_length-1-p;
    float fade=edge&&dist<edge?(float)dist/(float)edge:1;
    if(++s->repeat_pos==s->repeat_length)s->repeat_pos=0;
    return x+(y-x)*fade*(float)b/255;
}
