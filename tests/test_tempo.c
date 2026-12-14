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
            float x=kind==0?(age<0.09?0.8f*expf((float)(-age*45))*sinf((float)(age*6.2831853*65)):0)
                   :kind==1?0.20f*noise:kind==2?0.20f*sinf((float)(time*6.2831853*2200)):0;
            block[j]=x;
        }
        tempo_feed(t,block,n);off+=n;
    }
}
int main(void){
    static pfx_tempo t;
    const unsigned rates[]={44100,44118,48000,88200,96000};
    const float bpms[]={90,120,150};
    for(unsigned r=0;r<5;++r){
        for(unsigned b=0;b<3;++b){
            tempo_init(&t,(float)rates[r]);
            feed(&t,(float)rates[r],bpms[b],9,0);
            printf("tempo %u Hz %.0f BPM: %.2f source %u\n",rates[r],bpms[b],t.target,t.source);fflush(stdout);
            assert(t.source==TEMPO_PRIMARY||t.source==TEMPO_FALLBACK);
            assert(fabsf(t.target-bpms[b])<4);
            feed(&t,(float)rates[r],bpms[b],7,3);
            assert(t.source==TEMPO_HOLD);
        }
    }
    for(int k=1;k<=3;++k){tempo_init(&t,48000);feed(&t,48000,120,15,k);printf("reject fixture %d: %.2f source %u\n",k,t.target,t.source);fflush(stdout);assert(t.source==TEMPO_SEARCH);}
    puts("Hybrid detector causal pulse acquisition, hold and rejection PASS");
}
