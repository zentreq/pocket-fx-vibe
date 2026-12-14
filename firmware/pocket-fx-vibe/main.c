/* SPDX-License-Identifier: GPL-3.0-only */
#include "vibe.h"
#include "vibe_gfx.h"
#include "engine.h"

VIBE_PARALLEL_AUDIO

enum { P_EFFECT, P_MIX, P_CRUSH_A, P_CRUSH_B, P_TREM_A, P_TREM_B,
       P_FILTER_A, P_FILTER_B, P_DRIVE_A, P_DRIVE_B, P_COUNT };
static const char *const names[FX_COUNT] = {"Crush", "Tremolo", "Filter", "Drive"};
static const char *const upper[FX_COUNT] = {"CRUSH", "TREM", "FILTER", "DRIVE"};
static const uint32_t colors[FX_COUNT] = {0xf5a65b, 0x5bc5b7, 0x88aaff, 0xe9a1d1};
static const vibe_param params[P_COUNT] = {
    {"effect", "Effect", 0, 3, 0, "", 4, names},
    {"mix", "Wet mix", 0, 100, 0, "%", 0, 0},
    {"crush_bits", "Crush amount", 0, 100, 50, "%", 0, 0},
    {"crush_hold", "Sample hold", 0, 100, 18, "%", 0, 0},
    {"trem_rate", "Tremolo rate", 0, 100, 58, "%", 0, 0},
    {"trem_depth", "Tremolo depth", 0, 100, 61, "%", 0, 0},
    {"filter_cutoff", "Filter cutoff", 0, 100, 61, "%", 0, 0},
    {"filter_resonance", "Filter resonance", 0, 100, 18, "%", 0, 0},
    {"drive_amount", "Drive amount", 0, 100, 37, "%", 0, 0},
    {"drive_tone", "Drive tone", 0, 100, 61, "%", 0, 0},
};
static const char *const groups[P_COUNT] = {
    "PERFORM", "PERFORM", "CRUSH", "CRUSH", "TREMOLO", "TREMOLO",
    "FILTER", "FILTER", "DRIVE", "DRIVE"
};
static pfx_engine engine;
static uint32_t command;
static int help, rate_ok;
static float last_mix = 100.0f;
static const char *const help_rows[] = {
    "IN 1", "mono audio in / dual mono out",
    "ENC 1 / 2", "selected effect parameters",
    "ENC 3", "wet / dry",
    "ENC 4", "choose effect",
    "F1-F4 / PADS 1-4", "choose effect",
    "F5 / PAD 5", "toggle wet / dry",
    "F6", "enable audio input",
    "DATA + ENTER", "focus controls",
    "HOME / RETURN", "close help"
};

static float bound(float v, float max) {
    union { float f; uint32_t u; } bits = {.f = v};
    if ((bits.u & 0x7f800000u) == 0x7f800000u) return 0;
    return v < 0 ? 0 : v > max ? max : v;
}
static unsigned selected(void) { return (unsigned)(bound(vibe_param_get(P_EFFECT), 3) + 0.5f); }
static unsigned quant(float v) { return (unsigned)(bound(v, 100) * 2.55f + 0.5f); }
static void publish(void) {
    unsigned fx = selected();
    uint32_t c = pfx_control(fx, quant(vibe_param_get(P_CRUSH_A + (int)fx*2)),
                            quant(vibe_param_get(P_CRUSH_B + (int)fx*2)),
                            quant(vibe_param_get(P_MIX)));
    __atomic_store_n(&command, c, __ATOMIC_RELEASE);
}
static void toggle(void) {
    float m = vibe_param_get(P_MIX);
    if (m > 0.01f) { last_mix = m; vibe_param_set(P_MIX, 0); }
    else vibe_param_set(P_MIX, last_mix);
}
static void controls(void) {
    unsigned fx = selected();
    for (unsigned i = 0; i < FX_COUNT; ++i) {
        vibe_label(VB_F1 + (int)i, upper[i]);
        vibe_led_pad((int)i, colors[i], i == fx ? 1.0f : 0.15f);
        vibe_led_button(VB_F1 + (int)i, colors[i], i == fx ? 1.0f : 0.15f);
    }
    vibe_label(VB_F5, "WET/DRY"); vibe_label(VB_F6, "INPUT");
    float active = rate_ok && vibe_param_get(P_MIX) > 0.01f ? 1.0f : 0.12f;
    vibe_led_pad(4, 0xf2f2f2, active);
    vibe_led_button(VB_F5, 0xf2f2f2, active);
}
void vibe_on_init(float sample_rate) {
    help = 0; last_mix = 100.0f;
    rate_ok = pfx_engine_init(&engine, sample_rate);
    vibe_params(params, P_COUNT);
    vibe_param_groups(groups);
    vf_clicks(1);
    vibe_request(VIBE_REQ_AUDIO_INPUT);
    publish(); controls();
}
void vibe_on_event(const vibe_event *e) {
    if (e->type == VIBE_EV_BUTTON && e->down && e->id == VB_HOME) {
        help = !help;
        return;
    }
    if (help && e->type == VIBE_EV_BUTTON && e->down && e->id == VB_RETURN) {
        help = 0;
        return;
    }
    if (help && e->type != VIBE_EV_PARAM) return;
    int id;
    if (!help && vf_event(e, &id) != VF_NO) return;
    if (e->type == VIBE_EV_BUTTON && e->id == VB_RETURN) return;
    unsigned fx = selected();
    if (e->type == VIBE_EV_ENCODER) {
        if (e->id == VE_1 || e->id == VE_2) {
            int p = P_CRUSH_A + (int)fx * 2 + (e->id == VE_2);
            vibe_param_set(p, bound(vibe_param_get(p) + e->value, 100));
        } else if (e->id == VE_3) {
            vibe_param_set(P_MIX, bound(vibe_param_get(P_MIX) + e->value, 100));
        } else if (e->id == VE_4) {
            vibe_param_set(P_EFFECT, bound((float)fx + (e->value > 0 ? 1 : e->value < 0 ? -1 : 0), 3));
        }
    } else if (e->type == VIBE_EV_PAD && e->down) {
        if (e->id < FX_COUNT) vibe_param_set(P_EFFECT, (float)e->id);
        else if (e->id == 4) toggle();
    } else if (e->type == VIBE_EV_BUTTON && e->down) {
        if (e->id >= VB_F1 && e->id <= VB_F4) vibe_param_set(P_EFFECT, (float)(e->id - VB_F1));
        else if (e->id == VB_F5) toggle();
        else if (e->id == VB_F6) vibe_request(VIBE_REQ_AUDIO_INPUT);
    } else if (e->type != VIBE_EV_PARAM) return;
    publish(); controls();
}
void vibe_on_audio(const float *in, float *left, float *right, int frames) {
    pfx_engine_audio(&engine, __atomic_load_n(&command, __ATOMIC_ACQUIRE), in, left, right, frames);
}
void vibe_on_draw(uint16_t *fb) {
    (void)fb;
    if (help) { vg_controls("POCKET FX", help_rows, sizeof help_rows / sizeof help_rows[0] / 2); return; }
    unsigned fx = selected();
    vg_clear(0x10151c);
    vg_rect(0, 0, 480, 5, colors[fx]);
    vg_text("POCKET FX", 12, 14, VG_BIG, 0xf2f2f2, 0);
    vg_text(rate_ok ? "NATIVE AUDIO / IN 1" : "RATE UNSUPPORTED / DRY", 12, 45, VG_MED, 0x9ba9b7, 0);
    vg_text(names[fx], 12, 83, VG_HUGE, colors[fx], 0);
    vg_text("PENDEL DSP", 12, 134, VG_SMALL, 0x9ba9b7, 0);
    vf_begin();
    for (int i = 0; i < 4; ++i) {
        int p = i < 2 ? P_CRUSH_A + (int)fx*2 + i : i == 2 ? P_MIX : P_EFFECT;
        int x = 10 + i * 117;
        char value[24];
        float v = vibe_param_get(p);
        vg_rect(x, 174, 108, 94, 0x202c38);
        vg_text(i == 3 ? "Effect" : params[p].name, x+5, 182, VG_SMALL, 0xb9c6d1, 0);
        vg_text(i == 3 ? names[fx] : vg_ftoa(v, 0, value), x+5, 207, VG_BIG, 0xf2f2f2, 0);
        vg_rect(x+5, 251, 98, 6, 0x354352);
        vg_rect(x+5, 251, (int)(98.0f * bound(v, i == 3 ? 3 : 100) / (i == 3 ? 3 : 100)), 6, colors[fx]);
        vibe_led_ring(VE_1+i, bound(v, i == 3 ? 3 : 100) / (i == 3 ? 3 : 100), 0);
        vf_encoder(VE_1+i, x, 174, 108, 94);
    }
    for (int i = 0; i < 6; ++i) {
        int x = i * 80;
        vg_rect(x+1, 282, 78, 37, i == (int)fx ? colors[fx] : 0x202c38);
        vg_text(i < 4 ? upper[i] : i == 4 ? "WET/DRY" : "INPUT",
                x+4, 293, VG_SMALL, i == (int)fx ? 0x10151c : 0xf2f2f2, 0);
        vf_key(VB_F1+i, x+1, 282, 78, 37);
    }
    vf_end(colors[fx]);
}
