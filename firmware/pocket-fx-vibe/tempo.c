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
                t->bpm=t->status==INTERVAL_LOCK?0.8f*t->bpm+0.2f*bpm:bpm;
                t->status=INTERVAL_LOCK;t->lock_tick=t->ticks;
            }
        }
    }else if(t->last){t->n=t->at=0;}
    t->last=t->ticks;
}
/* Compact, causal autocorrelation of the onset feature history. Scan three
 * lags per hop to amortize bounded work across the audio callback.
 * Correlation is squared (threshold 0.35^2), and strong onsets must concentrate
 * near a common grid. This is a quality gate, not calibrated confidence. */
static float history(const pfx_primary *p,unsigned back){
    return p->onset[(p->ticks-1u-back)&511u];
}
static float lag_score(const pfx_primary *p,unsigned lag){
    unsigned n=p->ticks<400?p->ticks:400;
    if(n<=lag+100)return 0;
    n-=lag;
    float sx=0,sy=0,xx=0,yy=0,xy=0;
    for(unsigned i=0;i<n;++i){
        float x=history(p,i),y=history(p,i+lag);
        sx+=x;sy+=y;xx+=x*x;yy+=y*y;xy+=x*y;
    }
    float cov=xy-sx*sy/n,vx=xx-sx*sx/n,vy=yy-sy*sy/n;
    if(cov<=0||vx<0.00001f||vy<0.00001f)return 0;
    return cov*cov/(vx*vy);
}
static int grid_ok(const pfx_primary *p,unsigned lag){
    unsigned n=p->ticks<400?p->ticks:400;
    float peak=0,sum=0;
    for(unsigned i=0;i<n;++i){float v=history(p,i);if(v>peak)peak=v;sum+=v;}
    if(peak<0.008f||peak<4*sum/n)return 0;
    float bins[101]={0};unsigned attacks=0;
    for(unsigned i=1;i+1<n;++i){
        float v=history(p,i);
        if(v>=peak*0.35f&&v>history(p,i-1)&&v>=history(p,i+1)){
            bins[i%lag]+=1;++attacks;
        }
    }
    if(attacks<4)return 0;
    float best=0;
    for(unsigned i=0;i<lag;++i){
        float count=0;
        for(int d=-4;d<=4;++d)count+=bins[(i+lag+(unsigned)(d+lag))%lag];
        if(count>best)best=count;
    }
    return best>=0.75f*attacks;
}
void tempo_observe(pfx_tempo *t,int credible,float bpm){
    pfx_primary *p=&t->primary;
    if(p->observed&&p->last_observation==t->ticks)return;
    p->observed=1;p->last_observation=t->ticks;
    int accepted=0;
    if(credible&&bpm>=50&&bpm<=200){
        float delta=absf(bpm-p->candidate);
        if(!p->votes||delta>p->candidate*0.01f){p->candidate=bpm;p->votes=1;}
        else{p->candidate=0.75f*p->candidate+0.25f*bpm;if(p->votes<6)++p->votes;}
        unsigned need=p->target>0&&absf(p->candidate-p->target)>p->target*0.04f?6:3;
        if(p->votes>=need){p->target=p->candidate;p->source=TEMPO_PRIMARY;p->weak=0;accepted=1;}
    }else p->votes=0;
    if(!accepted){
        if(p->weak<1000)++p->weak;
        if(p->weak>=4&&t->status==INTERVAL_LOCK&&t->ticks-t->lock_tick<=100){
            p->source=TEMPO_FALLBACK;p->target=t->bpm;
        }else if(p->target>0)p->source=TEMPO_HOLD;
        else p->source=TEMPO_SEARCH;
    }
    t->target=p->target;t->source=p->source;
}
static void primary_hop(pfx_tempo *t,float feature){
    pfx_primary *p=&t->primary;
    p->onset[p->ticks++&511u]=feature;
    if(p->ticks<175)return;
    if(!p->lag)p->lag=34;
    for(unsigned k=0;k<3;++k){
        float score=lag_score(p,p->lag);
        /* Retain the shorter period if two harmonics are nearly equal. */
        if(score>p->best_score+0.025f){p->best_score=score;p->best_lag=p->lag;}
        if(++p->lag>100){
            unsigned lag=p->best_lag;
            int credible=lag&&p->best_score>=0.1225f&&grid_ok(p,lag);
            tempo_observe(t,credible,lag?60*t->rate/(t->hop*(float)lag):0);
            p->lag=34;p->best_score=0;p->best_lag=0;
            break;
        }
    }
}
void tempo_feed(pfx_tempo *t,const float *in,unsigned n){
    for(unsigned i=0;i<n;++i){
        float x=in?in[i]:0;
        union {float f;uint32_t u;} bits={.f=x};
        if((bits.u&0x7f800000u)==0x7f800000u)x=0;
        if(x>1)x=1;
        if(x< -1)x=-1;
        t->low+=t->alpha*(x-t->low);
        t->energy+=absf(t->low)+0.12f*absf(x);
        if(++t->count<t->hop)continue;
        float e=t->energy/(float)t->hop;
        float rise=e-t->prev;
        if(e>0.008f&&rise>0.004f&&rise>t->baseline*2.7f)onset(t);
        t->baseline=0.96f*t->baseline+0.04f*(rise>0?rise:0);
        primary_hop(t,rise>0?rise:0);
        t->prev=e;t->energy=0;t->count=0;++t->ticks;
        if(t->status==INTERVAL_LOCK&&t->ticks-t->lock_tick>200)t->status=INTERVAL_HOLD;
        if(t->ticks-t->last>500){t->status=INTERVAL_SEARCH;t->n=t->at=0;t->last=0;t->bpm=0;}
    }
}
