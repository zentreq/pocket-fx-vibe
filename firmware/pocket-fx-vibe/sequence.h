/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PFX_SEQUENCE_H
#define PFX_SEQUENCE_H
#include "parity_data.h"
#define PFX_STEPS_MAX 1024u
#define PFX_ON 0x80000000u
#define PFX_PAIR_MASK 0x000fffffu
#define PFX_SNAPSHOT_MAGIC 0x32584650u
typedef struct {
    uint32_t magic,version,bars,assign[3],check;
    uint16_t values[PFX_LANES][9];
    uint32_t cells[PFX_LANES][PFX_STEPS_MAX];
} pfx_snapshot;
typedef struct {uint32_t cell[PFX_LANES][PFX_STEPS_MAX];} pfx_sequence;
static inline uint32_t pfx_cell(const pfx_sequence *s,unsigned lane,unsigned step){
    return __atomic_load_n(&s->cell[lane][step],__ATOMIC_ACQUIRE);
}
static inline void pfx_cell_set(pfx_sequence *s,unsigned lane,unsigned step,uint32_t v){
    __atomic_store_n(&s->cell[lane][step],v,__ATOMIC_RELEASE);
}
static inline unsigned pfx_pair(unsigned a,unsigned b){return a|(b<<10);}
static inline unsigned pfx_pair_get(uint32_t p,unsigned k){return k?(p>>10)&1023u:p&1023u;}
static inline unsigned pfx_pair_edit(uint32_t p,unsigned k,unsigned v){return k?(p&~(1023u<<10))|(v<<10):(p&~1023u)|v;}
int pfx_bars_valid(unsigned bars);
void pfx_sequence_clear(pfx_sequence *s);
void pfx_sequence_resize(pfx_sequence *s,unsigned from,unsigned to);
void pfx_sequence_rotate(pfx_sequence *s,unsigned lane,unsigned bar,int right);
uint16_t pfx_sequence_mask(const pfx_sequence *s,unsigned lane,unsigned bar);
void pfx_snapshot_init(pfx_snapshot *d,unsigned bars);
void pfx_snapshot_factory(pfx_snapshot *d,unsigned id,unsigned bars);
void pfx_snapshot_take(pfx_snapshot *d,const pfx_sequence *s,unsigned bars);
void pfx_snapshot_apply(pfx_sequence *s,const pfx_snapshot *d,unsigned bars);
uint32_t pfx_snapshot_hash(const pfx_snapshot *s);
int pfx_snapshot_valid(const pfx_snapshot *s);
#endif
