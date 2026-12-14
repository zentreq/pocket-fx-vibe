/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_RACK_H
#define PFX_RACK_H
#include "pd_dsp.h"
#include "original.h"
#define RACK_LANES 19
#define PENDEL_LANES 8
#define RACK_STEPS 16
typedef struct {
    pd_node nodes[PENDEL_LANES], extra[3];
    pfx_original original;
    float rate;
    _Alignas(8) uint8_t pool[262144];
    float gain[RACK_LANES], slew, master;
    uint16_t last[RACK_LANES];
    int ready;
} performance_rack;
int rack_init(performance_rack *r, float rate);
/* Words contain 16 step bits, 8 bits per parameter. Only the audio flow owns r. */
void rack_process(performance_rack *r, const uint32_t words[RACK_LANES],
                  unsigned mask, unsigned mix, float bpm, const float *in, float *l, float *rr, unsigned n);
#endif
