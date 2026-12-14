/* SPDX-License-Identifier: GPL-3.0-only */
#include "rack.h"
#include "pd_effects.h"
#include "pd_modules.h"
static const PendelDSP *const modules[PENDEL_LANES] = {
    &PD_FX_CRUSH, &PD_FX_TREMOLO, &PD_FX_FILTER, &PD_FX_DRIVE,
    &PD_FX_PHASER, &PD_FX_WAH, &PD_FX_FUZZ, &PD_FX_NOISE
};
static float safe(float x) {
    union {float f; uint32_t u;} b={.f=x};
    if ((b.u & 0x7f800000u)==0x7f800000u) return 0;
    return x>1?1:x< -1?-1:x;
}
static float approach(float x,float target,float step) {
    float d=target-x;
    return d>step?x+step:d< -step?x-step:target;
}
int rack_init(performance_rack *r,float rate) {
    /* Large history buffers live in static memory, never on the stack. */
    unsigned char *bytes=(unsigned char *)r;
    for(unsigned i=0;i<sizeof *r;++i)bytes[i]=0;
    if (!(rate==44100 || rate==44118 || rate==48000 || rate==88200 || rate==96000)) return 0;
    if (!pd_tables_select((uint32_t)rate)) return 0;
    pd_arena a;
    pd_arena_init(&a,r->pool,sizeof r->pool);
    for(unsigned i=0;i<PENDEL_LANES;++i) {
        if(pd_node_make(&r->nodes[i],&a,modules[i],(uint32_t)rate)) return 0;
    }
    const PendelDSP *extra[3]={&PD_FX_FLANGER,&PD_FX_DELAY,&PD_FX_ROOM};
    for(unsigned i=0;i<3;++i)if(pd_node_make(&r->extra[i],&a,extra[i],(uint32_t)rate))return 0;
    r->rate=rate;
    r->slew=1.0f/(rate*0.004f);
    r->master=1;
    return r->ready=1;
}
void rack_process(performance_rack *r,const uint32_t words[RACK_LANES],
                  unsigned mask,unsigned mix,float bpm,const float *in,float *l,float *rr,unsigned n) {
    if(n>PD_BLOCK) return; /* caller partitions at step boundaries and PD_BLOCK */
    float dry[PD_BLOCK], signal[PD_BLOCK];
    for(unsigned j=0;j<n;++j) signal[j]=dry[j]=safe(in?in[j]:0);
    if(r->ready) {
        for(unsigned i=0;i<PENDEL_LANES;++i) {
            float target=(mask&(1u<<i))?1.0f:0.0f;
            if(r->gain[i]==0 && target==0) continue;
            pd_node *node=&r->nodes[i];
            unsigned values=words[i]>>16;
            if(r->last[i]!=(uint16_t)values || r->gain[i]==0) {
                node->dsp->set_param(node->state,0,(int32_t)(((values&255u)*32767u+127u)/255u));
                node->dsp->set_param(node->state,1,(int32_t)(((values>>8)*32767u+127u)/255u));
                r->last[i]=(uint16_t)values;
            }
            pd_sample q[PD_BLOCK];
            for(unsigned j=0;j<n;++j) q[j]=pd_sat16((int32_t)(signal[j]*32768.0f));
            node->dsp->process(node->state,q,q,n);
            for(unsigned j=0;j<n;++j) {
                r->gain[i]=approach(r->gain[i],target,r->slew);
                signal[j]=safe(signal[j]+((float)pd_sat16(q[j])/32768.0f-signal[j])*r->gain[i]);
            }
        }
        for(unsigned j=0;j<n;++j){
            unsigned a=words[8]>>16&255u,b=words[8]>>24;
            float gated=original_gate(&r->original,signal[j],r->rate,bpm,a,b);
            r->gain[8]=approach(r->gain[8],(mask&256u)?1:0,r->slew);
            signal[j]+= (gated-signal[j])*r->gain[8];
            r->gain[9]=approach(r->gain[9],(mask&512u)?1:0,r->slew);
            float repeated=original_repeat(&r->original,signal[j],r->rate,bpm,words[9]>>16&255u,words[9]>>24,r->gain[9]>0);
            signal[j]=safe(signal[j]+(repeated-signal[j])*r->gain[9]);
            original_history(&r->original,signal[j]);
            for(unsigned k=0;k<6;++k){unsigned i=10+k;float target=(mask&(1u<<i))?1:0;
                r->gain[i]=approach(r->gain[i],target,r->slew);
                float y=original_extra(&r->original,k,signal[j],r->rate,bpm,words[i]>>16&255u,words[i]>>24,r->gain[i]>0);
                signal[j]=safe(signal[j]+(y-signal[j])*r->gain[i]);
            }
        }
        for(unsigned k=0;k<3;++k){
            unsigned i=16+k;float target=(mask&(1u<<i))?1:0;
            if(r->gain[i]==0&&target==0)continue;
            pd_node *node=&r->extra[k];unsigned values=words[i]>>16;
            if(r->last[i]!=(uint16_t)values||r->gain[i]==0){
                node->dsp->set_param(node->state,0,(int32_t)(((values&255u)*32767u+127u)/255u));
                node->dsp->set_param(node->state,1,(int32_t)(((values>>8)*32767u+127u)/255u));
                r->last[i]=(uint16_t)values;
            }
            pd_sample q[PD_BLOCK];
            for(unsigned j=0;j<n;++j)q[j]=pd_sat16((int32_t)(signal[j]*32768.0f));
            node->dsp->process(node->state,q,q,n);
            for(unsigned j=0;j<n;++j){
                r->gain[i]=approach(r->gain[i],target,r->slew);
                signal[j]=safe(signal[j]+((float)pd_sat16(q[j])/32768.0f-signal[j])*r->gain[i]);
            }
        }
    }
    for(unsigned j=0;j<n;++j) {
        r->master=approach(r->master,(float)mix/255.0f,r->slew);
        float y=r->ready?safe(dry[j]+(signal[j]-dry[j])*r->master):dry[j];
        l[j]=rr[j]=y;
    }
}
