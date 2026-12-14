/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_VIBE_ENGINE_H
#define PFX_VIBE_ENGINE_H
#include "pd_dsp.h"

enum { FX_CRUSH, FX_TREMOLO, FX_FILTER, FX_DRIVE, FX_COUNT };
typedef struct {
    pd_node nodes[FX_COUNT];
    _Alignas(8) uint8_t pool[4096];
    uint32_t rate;
    unsigned active;
    unsigned last_a[FX_COUNT], last_b[FX_COUNT];
    float wet, slew;
    int ready;
} pfx_engine;

int pfx_engine_init(pfx_engine *s, float rate);
/* Packed single-writer control: effect in bits 0..1, A/B/mix in successive 8-bit fields. */
uint32_t pfx_control(unsigned fx, unsigned a, unsigned b, unsigned mix);
void pfx_engine_audio(pfx_engine *s, uint32_t control, const float *in,
                      float *left, float *right, int frames);
#endif
