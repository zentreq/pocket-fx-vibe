/* SPDX-License-Identifier: GPL-3.0-only */
/* Optional licensed Pendel effects; the fourteen core families use full_dsp. */
#include "rack.h"
#include "pd_effects.h"
#include "pd_modules.h"
static const PendelDSP *const modules[5]={&PD_FX_TREMOLO,&PD_FX_DRIVE,&PD_FX_WAH,&PD_FX_FUZZ,&PD_FX_NOISE};
static const unsigned lanes[5]={1,3,5,6,7};
static float safe(float x){union{float f;uint32_t u;}b={.f=x};if((b.u&0x7f800000u)==0x7f800000u)return 0;return x>1?1:x< -1?-1:x;}
static float approach(float x,float y,float step){float d=y-x;return d>step?x+step:d< -step?x-step:y;}
int rack_init(performance_rack *r,float rate){
    unsigned char *p=(unsigned char *)r;for(unsigned i=0;i<sizeof *r;++i)p[i]=0;
    if(!pd_tables_select((uint32_t)rate))return 0;
    pd_arena a;pd_arena_init(&a,r->pool,sizeof r->pool);
    for(unsigned i=0;i<5;++i)if(pd_node_make(&r->nodes[i],&a,modules[i],(uint32_t)rate))return 0;
    r->slew=1/(rate*0.004f);return r->ready=1;
}
void rack_process(performance_rack *r,const uint32_t words[RACK_LANES],unsigned mask,unsigned mix,float bpm,const float *in,float *l,float *rr,unsigned n){
    (void)mix;(void)bpm;if(n>PD_BLOCK)return;
    for(unsigned j=0;j<n;++j)l[j]=safe(in?in[j]:0);
    if(r->ready)for(unsigned i=0;i<5;++i){
        unsigned lane=lanes[i];float target=(mask&(1u<<lane))?(words[lane]&255u)/255.0f:0;
        if(target==0&&r->gain[i]==0)continue;
        pd_node *node=&r->nodes[i];unsigned v=words[lane]>>16;
        if(r->last[i]!=(uint16_t)v||r->gain[i]==0){
            node->dsp->set_param(node->state,0,((v&255u)*32767u+127u)/255u);
            node->dsp->set_param(node->state,1,((v>>8)*32767u+127u)/255u);r->last[i]=v;
        }
        pd_sample q[PD_BLOCK];for(unsigned j=0;j<n;++j)q[j]=pd_sat16((int32_t)(l[j]*32768.0f));
        node->dsp->process(node->state,q,q,n);
        for(unsigned j=0;j<n;++j){r->gain[i]=approach(r->gain[i],target,r->slew);l[j]=safe(l[j]+((float)pd_sat16(q[j])/32768.0f-l[j])*r->gain[i]);}
    }
    for(unsigned j=0;j<n;++j)rr[j]=l[j];
}
