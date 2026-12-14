/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_RACK_H
#define PFX_RACK_H
#include "pd_dsp.h"
#include "parity_data.h"
#define RACK_LANES PFX_LANES
#define RACK_STEPS 16
typedef struct {
    pd_node nodes[5];
    _Alignas(8) uint8_t pool[16384];
    float gain[5],slew;
    uint16_t last[5];
    int ready;
} performance_rack;
int rack_init(performance_rack *r,float rate);
void rack_process(performance_rack *r,const uint32_t words[RACK_LANES],unsigned mask,unsigned mix,float bpm,const float *in,float *l,float *rr,unsigned n);
#endif
