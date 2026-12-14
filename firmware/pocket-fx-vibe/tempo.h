/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_TEMPO_H
#define PFX_TEMPO_H
#include <stdint.h>
enum { TEMPO_SEARCH, TEMPO_LOCK, TEMPO_HOLD };
typedef struct {
    float rate, low, alpha, energy, prev, baseline, bpm;
    unsigned hop, count, ticks, last, intervals[5], n, at, status;
} pfx_tempo;
void tempo_init(pfx_tempo *t,float rate);
void tempo_feed(pfx_tempo *t,const float *in,unsigned n);
#endif
