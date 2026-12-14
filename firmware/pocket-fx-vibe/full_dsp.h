/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_FULL_DSP_H
#define PFX_FULL_DSP_H
#include "parity_data.h"
#define PFX_CAP 131072u
#define PFX_ECHO 262144u
#define PFX_SHORT 32768u
typedef struct {float b0,b1,b2,a1,a2,z1,z2;} pfx_biquad;
typedef struct {
    unsigned write,valid,tick,quality,age,tail,cycle,hold;
    float phase[2],read,span,gate,held[2],sum[2],smooth[2],f[2][8],gain;
    pfx_biquad bi[2][6];
} pfx_fx_state;
typedef struct {
    float rate,master;
    pfx_fx_state fx[14];
    int16_t captures[4][2][PFX_CAP];
    int16_t echo[2][PFX_ECHO];
    int16_t lines[4][2][PFX_SHORT];
} pfx_full_dsp;
void full_init(pfx_full_dsp *s,float rate);
void full_process(pfx_full_dsp *s,const uint16_t values[PFX_LANES][9],unsigned mask,float bpm,const float *dry_l,const float *dry_r,float *left,float *right,unsigned n,float master,int wrap);
#endif
