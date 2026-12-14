/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_TEMPO_H
#define PFX_TEMPO_H
#include <stdint.h>
enum { TEMPO_SEARCH, TEMPO_PRIMARY, TEMPO_FALLBACK, TEMPO_HOLD };
enum { INTERVAL_SEARCH, INTERVAL_LOCK, INTERVAL_HOLD };
typedef struct {
    float onset[1024], corr[203];
    float low[3], alpha[3], energy[4], mean[4], prev[4], prev_flux[2];
    unsigned ticks, lag, votes, weak, source, observed, last_observation;
    float candidate, target;
} pfx_primary;
typedef struct {
    float rate, low, alpha, energy, prev, baseline, bpm;
    unsigned hop, count, ticks, last, intervals[5], n, at, status, lock_tick;
    pfx_primary primary;
    float target;
    unsigned source;
} pfx_tempo;
void tempo_init(pfx_tempo *t,float rate);
/* One fresh primary observation per completed scan; duplicate ticks ignored. */
void tempo_observe(pfx_tempo *t,int credible,float bpm);
void tempo_feed(pfx_tempo *t,const float *in,unsigned n);
#endif
