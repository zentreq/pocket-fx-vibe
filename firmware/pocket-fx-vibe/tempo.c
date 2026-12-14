/* SPDX-License-Identifier: GPL-3.0-only */
/* Original onset-interval detector; no imported detector or external model. */
#include "tempo.h"
static float absf(float x){return x<0?-x:x;}
void tempo_init(pfx_tempo *t,float rate){
    *t=(pfx_tempo){0};t->rate=rate>8000&&rate<200000?rate:48000;
    t->hop=(unsigned)(t->rate/100.0f+0.5f);
    t->alpha=750.0f/(t->rate+750.0f);
    const float cut[3]={500,1600,6500};
    for(unsigned i=0;i<3;++i)t->primary.alpha[i]=cut[i]/(t->rate+cut[i]);
}
static void onset(pfx_tempo *t){
    unsigned dt=t->ticks-t->last;
    if(t->last&&dt<25)return;
    if(t->last&&dt<=150){
        /* Preserve beat intervals up to 240 BPM instead of forcing half-time. */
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
/* Independent multiband relative-onset primary: bounded, causal, no raw-audio window.
 * 100 Hz feature ring, 4–8 s scoring, positive mean-centered correlation.
 * The arithmetic mean of the two variances gives a conservative normalization
 * without a square root and penalizes windows whose amplitude has changed. */
static float history(const pfx_primary *p,unsigned back){
    return p->onset[(p->ticks-1u-back)&1023u];
}
static float lag_score(const pfx_primary *p,unsigned lag){
    unsigned n=p->ticks<800?p->ticks:800;
    if(n<=lag+120)return 0;
    n-=lag;
    float sx=0,sy=0,xx=0,yy=0,xy=0;
    for(unsigned i=0;i<n;++i){
        float x=history(p,i),y=history(p,i+lag);
        sx+=x;sy+=y;xx+=x*x;yy+=y*y;xy+=x*y;
    }
    float cov=xy-sx*sy/n,vx=xx-sx*sx/n,vy=yy-sy*sy/n;
    if(vx+vy<0.00001f)return 0;
    return 2*cov/(vx+vy);
}
static float max3(const pfx_primary *p,unsigned l){
    float a=p->corr[l-1],b=p->corr[l],c=p->corr[l+1];
    return a>b?(a>c?a:c):(b>c?b:c);
}
static float candidate_score(const pfx_primary *p,unsigned lag){
    float a=p->corr[lag],b=max3(p,2*lag);
    if(a<0.10f||b<0.10f)return 0;
    return a+0.65f*b+(lag>=38&&lag<=75?0.035f:0);
}
static int active_history(const pfx_primary *p){
    float sum=0,peak=0,recent=0;
    unsigned n=p->ticks<800?p->ticks:800;
    for(unsigned i=0;i<n;++i){
        float v=history(p,i);sum+=v;if(v>peak)peak=v;
        if(i<150&&v>recent)recent=v;
    }
    return peak>0.15f&&peak>2.5f*sum/n&&recent>0.10f;
}
void tempo_observe(pfx_tempo *t,int credible,float bpm){
    pfx_primary *p=&t->primary;
    if(p->observed&&p->last_observation==t->ticks)return;
    p->observed=1;p->last_observation=t->ticks;
    int accepted=0;
    if(credible&&bpm>=59&&bpm<=242){
        float delta=absf(bpm-p->candidate);
        if(!p->votes||delta>p->candidate*0.01f){p->candidate=bpm;p->votes=1;}
        else{p->candidate=0.75f*p->candidate+0.25f*bpm;if(p->votes<6)++p->votes;}
        unsigned need=p->target>0&&absf(p->candidate-p->target)>p->target*0.04f?6:3;
        if(p->votes>=need){p->target=p->candidate;p->source=TEMPO_PRIMARY;p->weak=0;accepted=1;}
    }else p->votes=0;
    if(!accepted){
        if(p->weak<1000)++p->weak;
        /* Never let an uncorroborated fallback drag a stable dance clock to a different metrical level. */
        if(p->weak>=4&&t->status==INTERVAL_LOCK&&t->ticks-t->lock_tick<=100&&(p->target||t->bpm<=180)&&(!p->target||absf(t->bpm-p->target)<=p->target*0.04f)){
            p->source=TEMPO_FALLBACK;p->target=t->bpm;
        }else if(p->target>0)p->source=TEMPO_HOLD;
        else p->source=TEMPO_SEARCH;
    }
    t->target=p->target;t->source=p->source;
}
/* Project-authored low-band beat-phase estimate. Fold onset history against
 * the accepted period. A concentrated peak gives beat phase, not bar identity. */
static void estimate_phase(pfx_tempo *t){
    pfx_primary *p=&t->primary;
    p->bar_valid=0;
    if(t->target<59||t->target>242)return;
    float period=60*t->rate/(t->hop*t->target);
    unsigned n=p->ticks<600?p->ticks:600;
    if(n<period*4)return;
    float bins[64]={0},sum=0,recent=0,peak=0;
    for(unsigned i=0;i<n;++i){
        float v=p->kick[(p->ticks-1u-i)&1023u];
        if(v>peak)peak=v;
        if(i<period*2&&v>recent)recent=v;
    }
    if(peak<0.0001f||recent<peak*0.12f)return;
    for(unsigned i=0;i<n;++i){
        float v=p->kick[(p->ticks-1u-i)&1023u];
        if(v<peak*0.15f)continue;
        float q=((float)i+0.5f)/period;q-=(unsigned)q;
        unsigned bin=(unsigned)(q*64)&63u;
        bins[bin]+=v;sum+=v;
    }
    if(sum<=0)return;
    unsigned best=0;float highest=0;
    for(unsigned i=0;i<64;++i){
        float v=bins[(i+62)&63]+bins[(i+63)&63]+bins[i]+bins[(i+1)&63]+bins[(i+2)&63];
        if(v>highest){best=i;highest=v;}
    }
    if(highest<sum*0.32f)return;
    float offset=0;
    for(int j=-2;j<=2;++j)offset+=j*bins[(best+64+j)&63];
    p->phase=((float)best+0.5f+offset/highest)/64;
    if(p->phase<0)p->phase+=1;
    if(p->phase>=1)p->phase-=1;
    p->phase_period=period;p->phase_tick=t->ticks+1;p->phase_valid=1;
    /* Optional 4/4 accent hypothesis: three complete groups of four past beats.
       Decline when beats are even, competing accents or inconsistent. */
    if(p->ticks<(p->phase+13)*period)return;
    float accents[4]={0};unsigned votes[4]={0};
    for(unsigned group=0;group<3;++group){
        float a[4]={0};unsigned win=0;
        for(unsigned j=0;j<4;++j){unsigned k=1+4*group+j;float center=(p->phase+k)*period;
            int start=(int)(center-period*0.15f),end=(int)(center+period*0.15f);
            for(int i=start;i<=end;++i){if(i<0||i>=1024)continue;float v=p->kick[(p->ticks-1u-(unsigned)i)&1023u];if(v>a[j])a[j]=v;}
            accents[k&3]+=a[j];if(a[j]>a[win])win=j;
        }
        float runner=0;for(unsigned j=0;j<4;++j)if(j!=win&&a[j]>runner)runner=a[j];
        if(a[win]>0.0001f&&a[win]>1.35f*runner)++votes[(win+1)&3];
    }
    for(unsigned k=0;k<4;++k)if(votes[k]==3){float runner=0;for(unsigned j=0;j<4;++j)if(j!=k&&accents[j]>runner)runner=accents[j];
        if(accents[k]>1.4f*runner){p->bar_phase=k+p->phase;p->bar_valid=1;}
    }
}
int tempo_phase(const pfx_tempo *t,float *phase){
    const pfx_primary *p=&t->primary;
    if(!p->phase_valid||t->ticks<p->phase_tick||t->ticks-p->phase_tick>150||t->source==TEMPO_SEARCH)return 0;
    float q=p->phase+((float)(t->ticks-p->phase_tick)+(float)t->count/t->hop)/p->phase_period;
    *phase=q-(unsigned)q;return 1;
}
int tempo_bar_phase(const pfx_tempo *t,float *phase){
    const pfx_primary *p=&t->primary;float beat;
    if(!p->bar_valid||!tempo_phase(t,&beat))return 0;
    float q=p->bar_phase+((float)(t->ticks-p->phase_tick)+(float)t->count/t->hop)/p->phase_period;
    *phase=q-4*(unsigned)(q/4);return 1;
}
static void primary_hop(pfx_tempo *t,float feature){
    pfx_primary *p=&t->primary;
    p->onset[p->ticks++&1023u]=feature;
    if(p->ticks<400)return;
    if(!p->lag)p->lag=24;
    for(unsigned k=0;k<6;++k){
        p->corr[p->lag]=lag_score(p,p->lag);
        if(++p->lag>201){
            unsigned best=0;float score=0;
            for(unsigned l=25;l<=100;++l){
                if(p->corr[l]<p->corr[l-1]||p->corr[l]<p->corr[l+1])continue;
                float v=candidate_score(p,l);
                if(v>score){best=l;score=v;}
            }
            /* A strong double-period peak is not automatically a half-tempo
               beat. Prefer a supported dance-range interpretation at acquisition,
               then preserve the established metrical level while evidence is weak. */
            /* An integer-multiple lag can win because its period lands on
               a feature sample more precisely. Only choose a shorter period
               with its own strong correlation and two-period support. */
            unsigned original=best;float original_score=score;
            for(unsigned divisor=4;divisor>=2;--divisor){
                unsigned center=(original+divisor/2)/divisor;
                if(center<25||center>100)continue;
                unsigned h=center;
                if(center>25&&p->corr[center-1]>p->corr[h])h=center-1;
                if(center<100&&p->corr[center+1]>p->corr[h])h=center+1;
                float fast=candidate_score(p,h);
                if(fast>=0.78f*original_score&&p->corr[h]>=0.72f*p->corr[original]){
                    best=h;score=fast;break;
                }
            }
            if(p->target>0){
                unsigned near=(unsigned)(60*t->rate/(t->hop*p->target)+0.5f);
                if(near>=25&&near<=100){
                    unsigned l=near;
                    if(p->corr[near-1]>p->corr[l])l=near-1;
                    if(p->corr[near+1]>p->corr[l])l=near+1;
                    float continuity=candidate_score(p,l);
                    if(continuity>0&&continuity>=0.68f*score){best=l;score=continuity;}
                    else if(best&&((best>=near*2-3&&best<=near*2+3)||(near>=best*2-3&&near<=best*2+3)))best=0;
                }
            }
            float lag=(float)best;
            if(best){
                float x=p->corr[best-1],y=p->corr[best],z=p->corr[best+1],den=x-2*y+z;
                if(den< -0.0001f){float d=0.5f*(x-z)/den;if(d>0.5f)d=0.5f;if(d< -0.5f)d=-0.5f;lag+=d;}
            }
            float bpm=best?60*t->rate/(t->hop*lag):0;
            int confident=best&&score>=0.22f&&active_history(p);
            if(bpm>180)confident=confident&&score>=0.65f&&p->corr[best]>=0.30f;
            tempo_observe(t,confident,bpm);
            if(t->source==TEMPO_PRIMARY||t->source==TEMPO_FALLBACK)estimate_phase(t);
            p->lag=24;
            break;
        }
    }
}
static void primary_sample(pfx_primary *p,float x){
    for(unsigned i=0;i<3;++i)p->low[i]+=p->alpha[i]*(x-p->low[i]);
    p->energy[0]+=absf(p->low[0]);p->energy[1]+=absf(p->low[1]-p->low[0]);
    p->energy[2]+=absf(p->low[2]-p->low[1]);p->energy[3]+=absf(x-p->low[2]);
}
static float primary_feature(pfx_primary *p,unsigned hop){
    const float weights[4]={0.45f,0.25f,0.20f,0.10f};
    float flux=0;
    for(unsigned i=0;i<4;++i){
        float e=p->energy[i]/hop, rise=e-p->prev[i];
        p->mean[i]=0.97f*p->mean[i]+0.03f*e;
        float z=rise/(p->mean[i]+0.00003f);
        if(z>3)z=3;
        if(e>0.00006f&&z>0.12f)flux+=weights[i]*(z-0.12f);
        p->prev[i]=e;p->energy[i]=0;
    }
    float result=0.6f*flux+0.3f*p->prev_flux[0]+0.1f*p->prev_flux[1];
    p->prev_flux[1]=p->prev_flux[0];p->prev_flux[0]=flux;
    return result;
}
void tempo_feed(pfx_tempo *t,const float *in,unsigned n){
    for(unsigned i=0;i<n;++i){
        float x=in?in[i]:0;
        union {float f;uint32_t u;} bits={.f=x};
        if((bits.u&0x7f800000u)==0x7f800000u)x=0;
        if(x>1)x=1;
        if(x< -1)x=-1;
        primary_sample(&t->primary,x);
        t->low+=t->alpha*(x-t->low);
        t->energy+=absf(t->low)+0.12f*absf(x);
        if(++t->count<t->hop)continue;
        float e=t->energy/(float)t->hop;
        float rise=e-t->prev;
        if(e>0.008f&&rise>0.004f&&rise>t->baseline*2.7f)onset(t);
        t->baseline=0.96f*t->baseline+0.04f*(rise>0?rise:0);
        float kick=t->primary.energy[0]/t->hop-t->primary.prev[0];
        t->primary.kick[t->primary.ticks&1023u]=kick>0?kick:0;
        primary_hop(t,primary_feature(&t->primary,t->hop));
        t->prev=e;t->energy=0;t->count=0;++t->ticks;
        if(t->status==INTERVAL_LOCK&&t->ticks-t->lock_tick>200)t->status=INTERVAL_HOLD;
        if(t->ticks-t->last>500){t->status=INTERVAL_SEARCH;t->n=t->at=0;t->last=0;t->bpm=0;}
    }
}
