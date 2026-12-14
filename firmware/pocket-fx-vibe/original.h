/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_ORIGINAL_H
#define PFX_ORIGINAL_H
#include <stdint.h>
#define PFX_HISTORY 96000u
typedef struct {
    int16_t history[PFX_HISTORY];
    unsigned write,filled,repeat_start,repeat_length,repeat_pos;
    float gate_phase,gate_gain;
    int frozen;
} pfx_original;
float original_gate(pfx_original *s,float x,float rate,float bpm,unsigned a,unsigned b);
float original_repeat(pfx_original *s,float x,float rate,float bpm,unsigned a,unsigned b,int active);
#endif
