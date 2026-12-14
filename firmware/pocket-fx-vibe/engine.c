/* SPDX-License-Identifier: GPL-3.0-only */
#include "engine.h"
#include "pd_effects.h"
#include "pd_modules.h"

static const PendelDSP *const modules[FX_COUNT] = {
    &PD_FX_CRUSH, &PD_FX_TREMOLO, &PD_FX_FILTER, &PD_FX_DRIVE
};

static float safe_sample(float x) {
    union { float f; uint32_t u; } bits = { .f = x };
    if ((bits.u & 0x7f800000u) == 0x7f800000u) return 0.0f;
    return x > 1.0f ? 1.0f : x < -1.0f ? -1.0f : x;
}

static int32_t q15(unsigned v) { return (int32_t)((v * 32767u + 127u) / 255u); }

uint32_t pfx_control(unsigned fx, unsigned a, unsigned b, unsigned mix) {
    return (fx & 3u) | ((a & 255u) << 2) | ((b & 255u) << 10) | ((mix & 255u) << 18);
}

int pfx_engine_init(pfx_engine *s, float rate) {
    *s = (pfx_engine){0};
    /* No rate substitution: unsupported rates safely pass dry audio. */
    if (!(rate == 44100.0f || rate == 44118.0f || rate == 48000.0f ||
          rate == 88200.0f || rate == 96000.0f)) return 0;
    s->rate = (uint32_t)rate;
    if (!pd_tables_select(s->rate)) return 0;
    pd_arena arena;
    pd_arena_init(&arena, s->pool, sizeof s->pool);
    for (unsigned i = 0; i < FX_COUNT; ++i) {
        if (pd_node_make(&s->nodes[i], &arena, modules[i], s->rate)) return 0;
        s->last_a[i] = s->last_b[i] = 256u;
    }
    s->slew = 1.0f / (0.008f * rate);
    return s->ready = 1;
}

void pfx_engine_audio(pfx_engine *s, uint32_t control, const float *in,
                      float *left, float *right, int frames) {
    unsigned wanted = control & 3u, a = (control >> 2) & 255u, b = (control >> 10) & 255u;
    float target = (float)((control >> 18) & 255u) / 255.0f;
    for (int off = 0; off < frames;) {
        unsigned n = (unsigned)(frames - off);
        if (n > PD_BLOCK) n = PD_BLOCK;
        if (!s->ready) {
            for (unsigned i = 0; i < n; ++i)
                left[off+i] = right[off+i] = safe_sample(in ? in[off+i] : 0.0f);
            off += (int)n;
            continue;
        }
        /* Fade to dry before changing modules; DSP state lives only on the audio flow. */
        if (s->active != wanted && s->wet <= 0.0f) s->active = wanted;
        float goal = s->active == wanted ? target : 0.0f;
        pd_sample samples[PD_BLOCK];
        pd_node *node = &s->nodes[s->active];
        int process = s->wet > 0.0f || goal > 0.0f;
        if (process) {
            if (s->active == wanted) {
                if (s->last_a[wanted] != a) {
                    node->dsp->set_param(node->state, 0, q15(a));
                    s->last_a[wanted] = a;
                }
                if (s->last_b[wanted] != b) {
                    node->dsp->set_param(node->state, 1, q15(b));
                    s->last_b[wanted] = b;
                }
            }
            for (unsigned i = 0; i < n; ++i) {
                float dry = safe_sample(in ? in[off+i] : 0.0f);
                samples[i] = pd_sat16((int32_t)(dry * 32768.0f));
            }
            node->dsp->process(node->state, samples, samples, n);
        }
        for (unsigned i = 0; i < n; ++i) {
            float dry = safe_sample(in ? in[off+i] : 0.0f);
            float diff = goal - s->wet;
            if (diff > s->slew) s->wet += s->slew;
            else if (diff < -s->slew) s->wet -= s->slew;
            else s->wet = goal;
            float y = dry;
            if (process && s->wet > 0.0f) {
                float wet = (float)pd_sat16(samples[i]) / 32768.0f;
                y = dry + (wet - dry) * s->wet;
            }
            left[off+i] = right[off+i] = safe_sample(y);
        }
        off += (int)n;
    }
}
