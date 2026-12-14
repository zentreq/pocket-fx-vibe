/* SPDX-License-Identifier: GPL-3.0-only */
#include "sequence.h"
#include "pattern_bank_full.h"
int pfx_bars_valid(unsigned b){return b&&b<=64&&!(b&(b-1));}
void pfx_sequence_clear(pfx_sequence *s){for(unsigned l=0;l<PFX_LANES;++l)for(unsigned j=0;j<PFX_STEPS_MAX;++j)pfx_cell_set(s,l,j,0);}
void pfx_sequence_resize(pfx_sequence *s,unsigned from,unsigned to){
    if(!pfx_bars_valid(from)||!pfx_bars_valid(to))return;
    unsigned a=16*from,b=16*to;
    for(unsigned l=0;l<PFX_LANES;++l){
        for(unsigned j=a;j<b;++j)pfx_cell_set(s,l,j,pfx_cell(s,l,j&(a-1)));
        for(unsigned j=b;j<a;++j)pfx_cell_set(s,l,j,0);
    }
}
void pfx_sequence_rotate(pfx_sequence *s,unsigned lane,unsigned bar,int right){
    if(lane>=PFX_LANES||bar>=64)return;
    unsigned j=bar*16;uint32_t end=pfx_cell(s,lane,j+(right?15:0));
    if(right)for(unsigned i=15;i>0;--i)pfx_cell_set(s,lane,j+i,pfx_cell(s,lane,j+i-1));
    else for(unsigned i=0;i<15;++i)pfx_cell_set(s,lane,j+i,pfx_cell(s,lane,j+i+1));
    pfx_cell_set(s,lane,j+(right?0:15),end);
}
uint16_t pfx_sequence_mask(const pfx_sequence *s,unsigned lane,unsigned bar){
    if(lane>=PFX_LANES||bar>=64)return 0;
    uint16_t bits=0;for(unsigned i=0;i<16;++i)if(pfx_cell(s,lane,bar*16+i)&PFX_ON)bits|=1u<<i;return bits;
}
void pfx_snapshot_init(pfx_snapshot *d,unsigned bars){
    unsigned char *p=(unsigned char *)d;for(unsigned i=0;i<sizeof *d;++i)p[i]=0;
    d->magic=PFX_SNAPSHOT_MAGIC;d->version=1;d->bars=bars;d->assign[0]=9;d->assign[1]=13;d->assign[2]=2;
    for(unsigned i=0;i<PFX_LANES;++i)for(unsigned j=0;j<9;++j)d->values[i][j]=pfx_defaults[i][j];
}
void pfx_snapshot_factory(pfx_snapshot *d,unsigned id,unsigned bars){
    pfx_snapshot_init(d,bars);if(id>=FACTORY_PATTERNS)return;
    const bank_record *r=&bank_records[id];
    for(unsigned t=0;t<r->count;++t){
        const bank_event *e=&bank_events[r->first+t];unsigned l=e->lane;
        for(unsigned k=0;k<9;++k)d->values[l][k]=e->v[k];
        for(unsigned j=0;j<16*bars;++j)if(e->mask&(1u<<(j&31)))d->cells[l][j]=PFX_ON|e->pair[j&31];
    }
    for(unsigned k=0;k<3;++k)d->assign[k]=r->assign[k];
}
void pfx_snapshot_take(pfx_snapshot *d,const pfx_sequence *s,unsigned bars){
    d->magic=PFX_SNAPSHOT_MAGIC;d->version=1;d->bars=bars;
    for(unsigned l=0;l<PFX_LANES;++l)for(unsigned j=0;j<PFX_STEPS_MAX;++j)d->cells[l][j]=j<bars*16?pfx_cell(s,l,j):0;
}
void pfx_snapshot_apply(pfx_sequence *s,const pfx_snapshot *d,unsigned bars){
    unsigned count=16*d->bars;
    for(unsigned l=0;l<PFX_LANES;++l)for(unsigned j=0;j<PFX_STEPS_MAX;++j)pfx_cell_set(s,l,j,j<bars*16?d->cells[l][j&(count-1)]:0);
}
uint32_t pfx_snapshot_hash(const pfx_snapshot *s){
    const unsigned char *p=(const unsigned char *)s;uint32_t h=2166136261u;
    unsigned offset=(unsigned)((const unsigned char *)&s->check-p);
    for(unsigned i=0;i<sizeof *s;++i){if(i<offset||i>=offset+4){h^=p[i];h*=16777619u;}}
    return h;
}
int pfx_snapshot_valid(const pfx_snapshot *s){
    if(s->magic!=PFX_SNAPSHOT_MAGIC||s->version!=1||!pfx_bars_valid(s->bars)||s->check!=pfx_snapshot_hash(s))return 0;
    for(unsigned k=0;k<3;++k)if(s->assign[k]>=PFX_LANES)return 0;
    for(unsigned l=0;l<PFX_LANES;++l){
        for(unsigned k=0;k<9;++k)if(s->values[l][k]>pfx_knobs[l][k].max)return 0;
        for(unsigned j=0;j<PFX_STEPS_MAX;++j){uint32_t p=s->cells[l][j];if(p&~(PFX_ON|PFX_PAIR_MASK))return 0;
            if((p&PFX_ON)&&(j>=s->bars*16||pfx_pair_get(p,0)>pfx_knobs[l][0].max||pfx_pair_get(p,1)>pfx_knobs[l][1].max))return 0;}
    }
    return 1;
}
