/* SPDX-License-Identifier: GPL-3.0-only */
#include "tempo.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static void feed(pfx_tempo *t,float rate,float bpm,unsigned seconds,int kind){
    float block[128];
    unsigned total=(unsigned)(rate*seconds),rng=0x9c4343a1u;
    for(unsigned off=0;off<total;){
        unsigned n=total-off<128?total-off:128;
        for(unsigned j=0;j<n;++j){
            double time=(off+j)/rate;
            double beat=time*bpm/60;
            double age=(beat-floor(beat))*60/bpm;
            rng=rng*1664525u+1013904223u;
            float noise=(float)(rng>>8)/8388608.0f-1;
            float x=(kind==0||kind==5)?(age<0.09?0.8f*expf((float)(-age*45))*sinf((float)(age*6.2831853*65)):0)
                   :kind==4?(age<0.09?0.02f*expf((float)(-age*45))*sinf((float)(age*6.2831853*65)):0)
                   :kind==1?0.20f*noise:kind==2?0.20f*sinf((float)(time*6.2831853*2200)):0;
            if(kind==5&&((unsigned)beat&3u)!=0)x*=0.35f;
            block[j]=x;
        }
        tempo_feed(t,block,n);off+=n;
    }
}
static void observation(pfx_tempo *t,int good,float bpm,int fresh){
    t->ticks+=23;
    if(fresh){t->status=INTERVAL_LOCK;t->lock_tick=t->ticks;t->bpm=121;}
    tempo_observe(t,good,bpm);
}
static void test_selector(void){
    pfx_tempo t;tempo_init(&t,48000);
    observation(&t,1,120,0);
    for(int i=0;i<8;++i)tempo_observe(&t,1,120);
    assert(t.source==TEMPO_SEARCH&&t.primary.votes==1);
    observation(&t,1,120,0);observation(&t,1,120,0);
    assert(t.source==TEMPO_PRIMARY);
    for(int i=0;i<3;++i){observation(&t,0,0,1);assert(t.source==TEMPO_HOLD);}
    observation(&t,0,0,1);assert(t.source==TEMPO_FALLBACK&&t.target==121);
    for(int i=0;i<2;++i){observation(&t,1,120,1);assert(t.source==TEMPO_FALLBACK);}
    observation(&t,1,120,1);assert(t.source==TEMPO_PRIMARY);
    for(int i=0;i<5;++i){observation(&t,1,145,0);assert(t.source!=TEMPO_PRIMARY);}
    observation(&t,1,145,0);assert(t.source==TEMPO_PRIMARY&&t.target==145);
    for(int i=0;i<6;++i)observation(&t,0,0,0);
    assert(t.source==TEMPO_HOLD&&t.target==145);
    tempo_init(&t,48000);
    observation(&t,1,128,0);observation(&t,1,128,0);observation(&t,1,128,0);
    for(int i=0;i<8;++i){t.ticks+=23;t.status=INTERVAL_LOCK;t.lock_tick=t.ticks;t.bpm=104;tempo_observe(&t,0,0);}
    assert(t.source==TEMPO_HOLD&&t.target==128);
    puts("Primary selector fresh/duplicate votes, grace, fallback, recovery, challenger and stale hold PASS");
}
int main(void){
    test_selector();
    static pfx_tempo t;
    const unsigned rates[]={44100,44118,48000,88200,96000};
    const float bpms[]={90,120,150,190,220};
    for(unsigned r=0;r<5;++r){
        for(unsigned b=0;b<5;++b){
            tempo_init(&t,(float)rates[r]);
            feed(&t,(float)rates[r],bpms[b],9,0);
            printf("tempo %u Hz %.0f BPM: %.2f source %u\n",rates[r],bpms[b],t.target,t.source);fflush(stdout);
            assert(t.source==TEMPO_PRIMARY);
            assert(fabsf(t.target-bpms[b])<4);
            feed(&t,(float)rates[r],bpms[b],7,3);
            assert(t.source==TEMPO_HOLD);
        }
    }
    for(int k=1;k<=3;++k){tempo_init(&t,48000);feed(&t,48000,120,15,k);printf("reject fixture %d: %.2f source %u\n",k,t.target,t.source);fflush(stdout);assert(t.source==TEMPO_SEARCH);}
    tempo_init(&t,48000);feed(&t,48000,128,12,4);
    printf("Quiet pulse 128 BPM: %.2f source %u\n",t.target,t.source);
    assert(t.source==TEMPO_PRIMARY&&fabsf(t.target-128)<3);
    tempo_init(&t,48000);feed(&t,48000,120,10,0);
    float phase=0;assert(tempo_phase(&t,&phase));
    printf("Beat phase at pulse boundary: %.3f\n",phase);
    assert(phase<0.15f||phase>0.85f);
    float zero[128]={0};for(unsigned i=0;i<47;++i)tempo_feed(&t,zero,128);
    assert(tempo_phase(&t,&phase));assert(phase>0.10f&&phase<0.40f);
    feed(&t,48000,120,7,3);assert(!tempo_phase(&t,&phase));
    tempo_init(&t,48000);feed(&t,48000,120,16,5);
    float bar=0;assert(tempo_bar_phase(&t,&bar));printf("Accented bar phase at 16s: %.3f\n",bar);assert(bar<0.20f||bar>3.80f);
    tempo_init(&t,48000);feed(&t,48000,120,16,0);assert(!tempo_bar_phase(&t,&bar));
    puts("Hybrid detector causal pulse acquisition, quiet input, beat phase, hold, rejection and accented-bar confidence PASS");
}
