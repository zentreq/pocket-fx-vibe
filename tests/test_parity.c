/* SPDX-License-Identifier: GPL-3.0-only */
#include "sequence.h"
#include "full_dsp.h"
#include "pattern_bank_full.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static pfx_snapshot snap;
static pfx_sequence seq;
static pfx_full_dsp dsp;
static uint16_t controls[PFX_LANES][9];
static void sequence_tests(void){
    for(unsigned id=0;id<FACTORY_PATTERNS;++id){
        pfx_snapshot_factory(&snap,id,64);snap.check=pfx_snapshot_hash(&snap);
        assert(pfx_snapshot_valid(&snap));
        pfx_snapshot_apply(&seq,&snap,64);
        for(unsigned l=0;l<PFX_LANES;++l)for(unsigned j=32;j<1024;++j)assert(pfx_cell(&seq,l,j)==pfx_cell(&seq,l,j&31));
    }
    pfx_sequence_clear(&seq);pfx_cell_set(&seq,0,0,PFX_ON|pfx_pair(8,3));pfx_cell_set(&seq,0,1,PFX_ON|pfx_pair(14,32));
    pfx_sequence_resize(&seq,1,64);assert(pfx_cell(&seq,0,1008)==(PFX_ON|pfx_pair(8,3)));
    pfx_sequence_rotate(&seq,0,63,1);assert(pfx_cell(&seq,0,1009)==(PFX_ON|pfx_pair(8,3)));
    pfx_sequence_resize(&seq,64,2);assert(pfx_cell(&seq,0,1009)==0);
    pfx_snapshot_init(&snap,2);pfx_snapshot_take(&snap,&seq,2);snap.check=pfx_snapshot_hash(&snap);assert(pfx_snapshot_valid(&snap));snap.cells[0][0]^=1;assert(!pfx_snapshot_valid(&snap));
    for(unsigned f=0;f<14;++f)for(unsigned j=0;j<6;++j)for(unsigned k=0;k<9;++k)assert(pfx_sounds[f][j].v[k]<=pfx_knobs[pfx_lane_for_core[f]][k].max);
    puts("PASS: 440 exact expanded factory records, 84 sound domains, 64-bar repeat/truncate, automation rotation and corruption checks");
}
static float run(float rate,unsigned f,unsigned preset){
    unsigned l=pfx_lane_for_core[f];
    memcpy(controls,pfx_defaults,sizeof controls);
    memcpy(controls[l],pfx_sounds[f][preset].v,sizeof controls[l]);
    full_init(&dsp,rate);
    float dry[128],other[128],a[128],b[128],delta=0;
    unsigned count=(unsigned)(rate*2),n=0;
    for(unsigned i=0;i<count;i+=128){
        for(unsigned j=0;j<128;++j){float t=(i+j)/rate;dry[j]=a[j]=0.28f*sinf(t*1667)+0.18f*sinf(t*4901);other[j]=b[j]=0.22f*sinf(t*2201)+0.13f*sinf(t*7831);}
        full_process(&dsp,controls,i<rate*0.7f?0:1u<<l,128,dry,other,a,b,128,1,0);
        for(unsigned j=0;j<128;++j){assert(isfinite(a[j])&&isfinite(b[j])&&fabsf(a[j])<=1&&fabsf(b[j])<=1);if(i>rate){delta+=fabsf(a[j]-dry[j])+fabsf(b[j]-other[j]);++n;}}
    }
    return delta/n;
}
int main(void){
    sequence_tests();
    const float rates[]={44100,44118,48000,88200,96000};
    for(unsigned r=0;r<5;++r){
        for(unsigned f=0;f<14;++f){float d=run(rates[r],f,0);printf("DSP %.0f Hz family %u diff %.6f\n",rates[r],f,d);fflush(stdout);assert(d>0.0001f);}
        printf("PASS: all fourteen original families at %.0f Hz\n",rates[r]);
    }
    for(unsigned f=0;f<14;++f)for(unsigned j=0;j<6;++j){float d=run(48000,f,j);printf("Factory sound family %u slot %u diff %.6f\n",f,j,d);assert(isfinite(d));}
    puts("PASS: all 84 original factory sounds render finite bounded stereo at 48 kHz");
    return 0;
}
