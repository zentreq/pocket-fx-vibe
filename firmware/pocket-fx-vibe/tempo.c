/* SPDX-License-Identifier: GPL-3.0-only */
/* Original onset-interval detector; no imported detector or external model. */
#include "tempo.h"
static float absf(float x){return x<0?-x:x;}
void tempo_init(pfx_tempo *t,float rate){
    *t=(pfx_tempo){0};t->rate=rate>8000&&rate<200000?rate:48000;
    t->hop=(unsigned)(t->rate/100.0f+0.5f);
    t->alpha=750.0f/(t->rate+750.0f);
}
static void onset(pfx_tempo *t){
    unsigned dt=t->ticks-t->last;
    if(t->last&&dt<25)return;
    if(t->last&&dt<=150){
        /* Fold plausible subdivisions into 60–180 BPM, then require a cluster. */
        while(dt<34)dt*=2;
        while(dt>100)dt=(dt+1)/2;
        t->intervals[t->at++%5]=dt;if(t->n<5)++t->n;
        if(t->n>=4){
            unsigned best=0,sum=0;
            for(unsigned i=0;i<t->n;++i){
                unsigned count=0,s=0;
                for(unsigned j=0;j<t->n;++j){
                    int diff=(int)t->intervals[i]-(int)t->intervals[j];
                    if(diff>=-3&&diff<=3){++count;s+=t->intervals[j];}
                }
                if(count>best){best=count;sum=s;}
            }
            if(best>=4){
                float bpm=60*t->rate/(float)t->hop*(float)best/(float)sum;
                t->bpm=t->status==TEMPO_LOCK?0.8f*t->bpm+0.2f*bpm:bpm;
                t->status=TEMPO_LOCK;
            }
        }
    }else if(t->last){t->n=t->at=0;}
    t->last=t->ticks;
}
void tempo_feed(pfx_tempo *t,const float *in,unsigned n){
    for(unsigned i=0;i<n;++i){
        float x=in?in[i]:0;
        union {float f;uint32_t u;} bits={.f=x};
        if((bits.u&0x7f800000u)==0x7f800000u)x=0;
        if(x>1)x=1;if(x< -1)x=-1;
        t->low+=t->alpha*(x-t->low);
        t->energy+=absf(t->low)+0.12f*absf(x);
        if(++t->count<t->hop)continue;
        float e=t->energy/(float)t->hop;
        float rise=e-t->prev;
        if(e>0.008f&&rise>0.004f&&rise>t->baseline*2.7f)onset(t);
        t->baseline=0.96f*t->baseline+0.04f*(rise>0?rise:0);
        t->prev=e;t->energy=0;t->count=0;++t->ticks;
        if(t->status==TEMPO_LOCK&&t->ticks-t->last>200)t->status=TEMPO_HOLD;
        if(t->ticks-t->last>500){t->status=TEMPO_SEARCH;t->n=t->at=0;t->last=0;t->bpm=0;}
    }
}
