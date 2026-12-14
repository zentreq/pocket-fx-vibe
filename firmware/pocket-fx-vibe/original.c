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

/* New independent engines: variable-rate history, overlap grains, ring
 * multiplication, slowing history reader, multi-tap spectral color, tuned comb.
 * All storage is bounded and owned by the audio flow. */
static float clip(float x){return x>0.999969f?0.999969f:x< -1?-1:x;}
static float triangle(float p){p-=(unsigned)p;return 1-4*(p>0.5f?p-0.5f:0.5f-p);}
void original_history(pfx_original *s,float x){
    s->recent[s->recent_write]=(int16_t)(clip(x)*32768);
    if(++s->recent_write==PFX_HISTORY)s->recent_write=0;
    if(s->recent_count<PFX_HISTORY)++s->recent_count;
}
static float read_delay(const pfx_original *s,float back,float fallback){
    if(back<1)back=1;
    if(back+2>s->recent_count)return fallback;
    unsigned n=(unsigned)back;
    float f=back-n;
    unsigned i=(s->recent_write+PFX_HISTORY-n)%PFX_HISTORY;
    unsigned j=(i+PFX_HISTORY-1)%PFX_HISTORY;
    return (s->recent[i]+(s->recent[j]-s->recent[i])*f)/32768.0f;
}
float original_extra(pfx_original *s,unsigned id,float x,float rate,float bpm,unsigned a,unsigned b,int active){
    float u=a/255.0f,v=b/255.0f;
    if(!active){s->age[id]=0;s->motion[id]=0;return x;}
    unsigned age=++s->age[id];
    switch(id){
    case 0:{ /* variable speed, periodically reset read position, ramp seams */
        float length=rate*60/bpm/(1u<<(a/64));
        if(length>PFX_HISTORY/3)length=PFX_HISTORY/3;
        float speed=0.25f+1.75f*v;
        float p=s->motion[id];float back=length+(1-speed)*p;
        if(back<1)back=1;
        float y=read_delay(s,back,x);
        float edge=rate*0.004f,f=p/edge;if(f>1)f=1;
        float end=(length-p)/edge;if(end<f)f=end;if(f<0)f=0;
        p+=1;if(p>=length)p=0;s->motion[id]=p;
        return x+(y-x)*f;
    }
    case 1:{ /* two staggered triangular grains, moving read heads */
        float length=rate*(0.025f+0.12f*u),speed=0.5f+1.5f*v;
        float p=s->motion[id];float q=p+0.5f;if(q>=1)q-=1;
        float w1=1-2*(p>0.5f?p-0.5f:0.5f-p),w2=1-w1;
        float y=read_delay(s,length*(2+(1-speed)*p),x)*w1+
                read_delay(s,length*(2.5f+(1-speed)*q),x)*w2;
        p+=1/length;if(p>=1)p-=1;s->motion[id]=p;return y;
    }
    case 2:{ /* bipolar triangle ring oscillator */
        float p=s->motion[id]+(25+1200*u*u)/rate;if(p>=1)p-=1;
        s->motion[id]=p;return x*(1-v+v*triangle(p));
    }
    case 3:{ /* brake/start envelope using delayed variable-rate playback */
        float duration=rate*(0.08f+1.2f*u),z=age/duration;if(z>1)z=1;
        float speed=v<0.5f?1-z:z;
        s->motion[id]+=1-speed;
        if(s->motion[id]>PFX_HISTORY-3)s->motion[id]=PFX_HISTORY-3;
        return read_delay(s,s->motion[id]+1,x)*speed;
    }
    case 4:{ /* spaced, alternating colored taps */
        float d=rate*(0.001f+0.022f*u);
        float y=(read_delay(s,d,x)-read_delay(s,2.1f*d,x)+read_delay(s,3.8f*d,x))/3;
        return x+(y-x)*v;
    }
    default:{ /* pitch-tuned feedforward comb with smoothed response */
        float hz=55*(1+7*u);float d=rate/hz;
        float y=0.5f*(x+read_delay(s,d,x));
        s->state[0]+=0.12f*(y-s->state[0]);
        return x+(s->state[0]-x)*v;
    }}
}
