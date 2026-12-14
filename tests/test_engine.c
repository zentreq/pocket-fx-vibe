/* SPDX-License-Identifier: GPL-3.0-only */
#include "engine.h"
#include "pd_effects.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static pfx_engine s;
static float in[256], l[256], r[256];
static void render(unsigned fx, unsigned a, unsigned b, unsigned mix, int n) {
    for (int i = 0; i < 256; ++i) l[i] = r[i] = NAN;
    pfx_engine_audio(&s, pfx_control(fx,a,b,mix), in, l, r, n);
    for (int i = 0; i < n; ++i) {
        assert(isfinite(l[i]) && l[i] >= -1 && l[i] <= 1 && l[i] == r[i]);
    }
    for (int i = n; i < 256; ++i) assert(isnan(l[i]) && isnan(r[i]));
}
static void test_rate(unsigned rate) {
    assert(pfx_engine_init(&s,(float)rate));
    for (int i=0; i<256; ++i) in[i]=(float)((i*97)%257-128)/150.0f;
    render(FX_CRUSH,128,45,0,256);
    for (int i=0;i<256;++i) assert(l[i]==in[i]);
    for (unsigned fx=0; fx<FX_COUNT; ++fx) {
        for (int n=1;n<=256;++n) render(fx, 128, 45, 255, n);
        assert(s.active==fx && s.wet==1.0f);
        int differs=0;
        for(int i=0;i<256;++i) if(fabsf(l[i]-in[i])>0.001f) differs=1;
        assert(differs);
        for(unsigned v=0;v<=255;v+=51) {
            render(fx,v,255-v,255,255);
            render(fx,255-v,v,255,17);
        }
    }
    for(int k=0;k<8;++k) render(FX_DRIVE,128,45,0,256);
    assert(s.wet==0);
    for (int i=0;i<256;++i) assert(l[i]==in[i]);
    pfx_engine_audio(&s,pfx_control(0,0,0,0),NULL,l,r,256);
    for(int i=0;i<256;++i) assert(l[i]==0 && r[i]==0);
    printf("%u Hz: all effects, variable blocks, endpoints, bounds PASS\n",rate);
}
static void reference_crush(void) {
    assert(pfx_engine_init(&s,48000));
    _Alignas(8) unsigned char memory[512];
    pd_arena a; pd_node node;
    pd_arena_init(&a,memory,sizeof memory);
    assert(pd_node_make(&node,&a,&PD_FX_CRUSH,48000)==0);
    node.dsp->set_param(node.state,0,(128u*32767u+127u)/255u);
    node.dsp->set_param(node.state,1,(45u*32767u+127u)/255u);
    for(int block=0;block<40;++block) {
        pd_sample samples[32];
        for(int i=0;i<32;++i) {
            samples[i]=(int32_t)(((i*71+block*127)%1024-512)*32);
            in[i]=(float)samples[i]/32768.0f;
        }
        node.dsp->process(node.state,samples,samples,32);
        render(FX_CRUSH,128,45,255,32);
        if(s.wet==1.0f && block>12)
            for(int i=0;i<32;++i) assert(l[i]==(float)pd_sat16(samples[i])/32768.0f);
    }
    puts("Crush: exact upstream Q15 reference after wet ramp PASS");
}
int main(void) {
    unsigned rates[]={44100,44118,48000,88200,96000};
    for(unsigned i=0;i<sizeof rates/sizeof rates[0];++i) test_rate(rates[i]);
    reference_crush();
    assert(!pfx_engine_init(&s,192000));
    in[0]=0.5f; in[1]=NAN; in[2]=INFINITY; in[3]=2;
    render(0,0,0,255,4);
    assert(l[0]==0.5f && l[1]==0 && l[2]==0 && l[3]==1);
    puts("Unsupported rate: bounded dry bypass PASS");
    return 0;
}
