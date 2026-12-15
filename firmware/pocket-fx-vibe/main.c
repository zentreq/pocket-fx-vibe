/* SPDX-License-Identifier: GPL-3.0-only */
#include "vibe.h"
#include "vibe_gfx.h"
#include "vibe_dsp.h"
#include "rack.h"
#include "tempo.h"
#include "full_dsp.h"
#include "sequence.h"
#include "pattern_bank_full.h"
VIBE_PARALLEL_AUDIO
enum { P_LANE=0,P_MIX=1,P_TEMPO=18,P_RAW_MIDI=19,P_AUTO=20,P_BYPASS=25,P_COUNT=137 };
enum { GRID,LIVE,EDIT,BANK,SOUNDS,LENGTH,PERFORM,SETUP,AUDIO,MIDI,CTRL,CV,SYSTEM,CLOCK,SAVE,ASSIGN,TOOLS };
static const char *const names[PFX_LANES]={"CRUSH","TREM","FILTER","DRIVE","PHASER","WAH","FUZZ","NOISE","LEVEL","LOOP","VARSPEED","GRAIN","RING","VINYL","SPECTRUM","TONAL","MOD","DELAY","REVERB"};
static const char *const *const labels=names;
static const uint32_t colors[PFX_LANES]={0xe6a45e,0x68c8b7,0x8cacf2,0xdf97c6,0xb6a1e8,0x87c9e8,0xe68c7e,0xb6c882,0x70c7a2,0xe5ca72,0xbda2f2,0x73cdd0,0xeac077,0xea9996,0x91b3eb,0xb9c982,0x75bcd4,0xdea776,0xabb7ec};

static const vibe_param params[P_COUNT]={
{"effect","Edit lane",0,18,0,"",19,names},
{"mix","Master wet",0,100,100,"%",0,0},
{"crush_1","CRUSH BITS",0,14,6,"state",0,0},
{"crush_2","CRUSH RATE",0,63,16,"state",0,0},
{"trem_1","TREM Rate",0,100,58,"%",0,0},
{"trem_2","TREM Depth",0,100,61,"%",0,0},
{"filter_1","FILTER CUTOFF",0,479,273,"state",0,0},
{"filter_2","FILTER MODE",0,15,4,"state",0,0},
{"drive_1","DRIVE Drive",0,100,37,"%",0,0},
{"drive_2","DRIVE Tone",0,100,61,"%",0,0},
{"phaser_1","PHASER FREQ",0,479,273,"state",0,0},
{"phaser_2","PHASER LFO AMT",0,100,53,"%",0,0},
{"wah_1","WAH Sense",0,100,45,"%",0,0},
{"wah_2","WAH Reso",0,100,45,"%",0,0},
{"fuzz_1","FUZZ Fuzz",0,100,40,"%",0,0},
{"fuzz_2","FUZZ Bias",0,100,25,"%",0,0},
{"noise_1","NOISE Hiss",0,100,20,"%",0,0},
{"noise_2","NOISE Crackle",0,100,15,"%",0,0},
{"tempo","Internal tempo",40,240,120,"BPM",0,0},
{"raw_midi","Raw MIDI ch 10",0,1,0,"",2,0},
{"auto_tempo","Audio BPM detection",0,1,1,"",2,0},
{"level_1","LEVEL MODE",0,6,2,"state",0,0},
{"level_2","LEVEL RATE/GAIN",0,100,11,"state",0,0},
{"loop_1","LOOP LENGTH",0,8,5,"state",0,0},
{"loop_2","LOOP SPEED/DIR",0,400,300,"state",0,0},
{"bypass","Master bypass",0,1,0,"",2,0},
{"varspeed_1","VARSPEED LENGTH",0,8,5,"state",0,0},
{"varspeed_2","VARSPEED SPEED",0,375,149,"state",0,0},
{"grain_1","GRAIN SIZE",0,120,64,"state",0,0},
{"grain_2","GRAIN PITCH",0,96,62,"state",0,0},
{"ring_1","RING FREQ",0,383,212,"state",0,0},
{"ring_2","RING LFO AMT",0,100,26,"state",0,0},
{"vinyl_1","VINYL TIME",0,400,13,"state",0,0},
{"vinyl_2","VINYL SLOPE",0,100,53,"%",0,0},
{"spectrum_1","SPECTRUM DELAY",0,100,53,"%",0,0},
{"spectrum_2","SPECTRUM RESO",0,100,53,"%",0,0},
{"tonal_1","TONAL NOTE",0,48,17,"state",0,0},
{"tonal_2","TONAL FEEDBACK",0,90,48,"state",0,0},
{"mod_1","MOD RATE",0,63,11,"state",0,0},
{"mod_2","MOD DEPTH",0,100,53,"state",0,0},
{"delay_1","DELAY TIME L",0,8,5,"state",0,0},
{"delay_2","DELAY FEEDBACK",0,90,48,"state",0,0},
{"reverb_1","REVERB SIZE",0,132,70,"state",0,0},
{"reverb_2","REVERB DAMP",0,100,53,"%",0,0},
{"crush_3","CRUSH DRIVE",0,500,0,"state",0,0},
{"crush_4","CRUSH LOW",0,200,100,"state",0,0},
{"crush_5","CRUSH MID",0,200,100,"state",0,0},
{"crush_6","CRUSH HIGH",0,200,100,"state",0,0},
{"crush_9","CRUSH MIX",0,100,100,"%",0,0},
{"trem_9","TREM MIX",0,100,100,"%",0,0},
{"filter_3","FILTER RESO",0,100,0,"%",0,0},
{"filter_4","FILTER VOWEL",0,100,0,"%",0,0},
{"filter_5","FILTER VOWEL A",0,8,1,"state",0,0},
{"filter_6","FILTER VOWEL B",0,8,3,"state",0,0},
{"filter_7","FILTER V RESO",0,100,53,"%",0,0},
{"filter_8","FILTER A/B",0,100,53,"%",0,0},
{"filter_9","FILTER MIX",0,100,100,"%",0,0},
{"drive_9","DRIVE MIX",0,100,100,"%",0,0},
{"phaser_3","PHASER FEEDBACK",0,134,67,"state",0,0},
{"phaser_4","PHASER POLES",0,3,3,"state",0,0},
{"phaser_5","PHASER LFO SPD",0,63,19,"state",0,0},
{"phaser_6","PHASER STEREO",0,180,0,"state",0,0},
{"phaser_9","PHASER MIX",0,100,100,"%",0,0},
{"wah_9","WAH MIX",0,100,100,"%",0,0},
{"fuzz_9","FUZZ MIX",0,100,100,"%",0,0},
{"noise_9","NOISE MIX",0,100,100,"%",0,0},
{"level_3","LEVEL VOLUME",0,100,100,"%",0,0},
{"level_4","LEVEL PAN",0,200,100,"state",0,0},
{"level_5","LEVEL GAIN",0,300,0,"state",0,0},
{"level_6","LEVEL LIMITER",0,120,120,"state",0,0},
{"level_7","LEVEL STEREO",0,200,100,"state",0,0},
{"level_9","LEVEL MIX",0,100,100,"%",0,0},
{"loop_3","LOOP SIZE +/-",0,50,25,"state",0,0},
{"loop_4","LOOP PAN",0,200,100,"state",0,0},
{"loop_5","LOOP DECAY",0,100,100,"%",0,0},
{"loop_6","LOOP SWING",0,50,25,"state",0,0},
{"loop_7","LOOP VOLUME",0,100,100,"%",0,0},
{"loop_8","LOOP QUALITY",0,4,0,"state",0,0},
{"loop_9","LOOP MIX",0,100,100,"%",0,0},
{"varspeed_3","VARSPEED END SPD",0,375,149,"state",0,0},
{"varspeed_4","VARSPEED SLOPE",0,100,53,"%",0,0},
{"varspeed_5","VARSPEED DECAY",0,100,100,"%",0,0},
{"varspeed_6","VARSPEED SWING",0,50,25,"state",0,0},
{"varspeed_7","VARSPEED VOLUME",0,100,100,"%",0,0},
{"varspeed_8","VARSPEED QUALITY",0,4,0,"state",0,0},
{"varspeed_9","VARSPEED MIX",0,100,100,"%",0,0},
{"grain_3","GRAIN TEMPO",0,150,49,"state",0,0},
{"grain_4","GRAIN DENSITY",0,100,53,"%",0,0},
{"grain_5","GRAIN STEREO",0,200,106,"state",0,0},
{"grain_6","GRAIN JITTER",0,100,0,"%",0,0},
{"grain_7","GRAIN CURVE",0,100,53,"%",0,0},
{"grain_9","GRAIN MIX",0,100,100,"%",0,0},
{"ring_3","RING LFO SPD",0,63,19,"state",0,0},
{"ring_4","RING WIDTH",0,180,0,"state",0,0},
{"ring_5","RING DRIVE",0,300,0,"state",0,0},
{"ring_6","RING WAVE",0,3,0,"state",0,0},
{"ring_9","RING MIX",0,100,100,"%",0,0},
{"vinyl_3","VINYL SCRATCH",0,100,0,"%",0,0},
{"vinyl_4","VINYL SPEED",0,63,19,"state",0,0},
{"vinyl_5","VINYL CURVE",0,100,53,"%",0,0},
{"vinyl_6","VINYL PATTERN",0,6,0,"state",0,0},
{"vinyl_7","VINYL MODE",0,2,0,"state",0,0},
{"vinyl_8","VINYL SMOOTH",0,100,53,"%",0,0},
{"vinyl_9","VINYL MIX",0,100,100,"%",0,0},
{"spectrum_3","SPECTRUM DIFFUSE",0,100,0,"%",0,0},
{"spectrum_4","SPECTRUM INPUT",0,100,100,"%",0,0},
{"spectrum_5","SPECTRUM FREQ",0,100,53,"%",0,0},
{"spectrum_6","SPECTRUM BANDS",0,3,3,"state",0,0},
{"spectrum_7","SPECTRUM PAN",0,200,100,"state",0,0},
{"spectrum_8","SPECTRUM MODE",0,2,0,"state",0,0},
{"spectrum_9","SPECTRUM MIX",0,100,100,"%",0,0},
{"tonal_3","TONAL SPREAD",0,24,7,"state",0,0},
{"tonal_4","TONAL STEREO",0,200,100,"state",0,0},
{"tonal_5","TONAL INPUT",0,100,100,"%",0,0},
{"tonal_6","TONAL CUTOFF",0,480,461,"state",0,0},
{"tonal_7","TONAL RESO",0,100,0,"%",0,0},
{"tonal_9","TONAL MIX",0,100,100,"%",0,0},
{"mod_3","MOD OFFSET",0,45,0,"state",0,0},
{"mod_4","MOD FEEDBACK",0,180,123,"state",0,0},
{"mod_5","MOD WIDTH",0,180,90,"state",0,0},
{"mod_6","MOD CUTOFF",0,479,206,"state",0,0},
{"mod_7","MOD RESO",0,100,0,"%",0,0},
{"mod_8","MOD F MODE",0,2,1,"state",0,0},
{"mod_9","MOD MIX",0,100,100,"%",0,0},
{"delay_3","DELAY TIME R",0,8,4,"state",0,0},
{"delay_4","DELAY PITCH",0,48,24,"state",0,0},
{"delay_5","DELAY PAN",0,100,53,"%",0,0},
{"delay_6","DELAY CUTOFF",0,480,461,"state",0,0},
{"delay_7","DELAY RESO",0,100,0,"%",0,0},
{"delay_8","DELAY QUALITY",0,4,0,"state",0,0},
{"delay_9","DELAY WET",0,100,100,"%",0,0},
{"reverb_3","REVERB STEREO",0,200,100,"state",0,0},
{"reverb_4","REVERB PREDELAY",0,40,0,"state",0,0},
{"reverb_5","REVERB PAN",0,200,100,"state",0,0},
{"reverb_6","REVERB LOW CUT",0,480,0,"state",0,0},
{"reverb_7","REVERB HIGH CUT",0,480,461,"state",0,0},
{"reverb_9","REVERB WET",0,100,100,"%",0,0}
};
static const char *const groups[P_COUNT]={"PERFORM","PERFORM","CRUSH","CRUSH","TREM","TREM","FILTER","FILTER","DRIVE","DRIVE","PHASER","PHASER","WAH","WAH","FUZZ","FUZZ","NOISE","NOISE","PERFORM","PERFORM","PERFORM","LEVEL","LEVEL","LOOP","LOOP","PERFORM","VARSPEED","VARSPEED","GRAIN","GRAIN","RING","RING","VINYL","VINYL","SPECTRUM","SPECTRUM","TONAL","TONAL","MOD","MOD","DELAY","DELAY","REVERB","REVERB","CRUSH","CRUSH","CRUSH","CRUSH","CRUSH","TREM","FILTER","FILTER","FILTER","FILTER","FILTER","FILTER","FILTER","DRIVE","PHASER","PHASER","PHASER","PHASER","PHASER","WAH","FUZZ","NOISE","LEVEL","LEVEL","LEVEL","LEVEL","LEVEL","LEVEL","LOOP","LOOP","LOOP","LOOP","LOOP","LOOP","LOOP","VARSPEED","VARSPEED","VARSPEED","VARSPEED","VARSPEED","VARSPEED","VARSPEED","GRAIN","GRAIN","GRAIN","GRAIN","GRAIN","GRAIN","RING","RING","RING","RING","RING","VINYL","VINYL","VINYL","VINYL","VINYL","VINYL","VINYL","SPECTRUM","SPECTRUM","SPECTRUM","SPECTRUM","SPECTRUM","SPECTRUM","SPECTRUM","TONAL","TONAL","TONAL","TONAL","TONAL","TONAL","MOD","MOD","MOD","MOD","MOD","MOD","MOD","DELAY","DELAY","DELAY","DELAY","DELAY","DELAY","DELAY","REVERB","REVERB","REVERB","REVERB","REVERB","REVERB"};
static const int16_t parameter_id[PFX_LANES][9]={
{2,3,44,45,46,47,-1,-1,48},
{4,5,-1,-1,-1,-1,-1,-1,49},
{6,7,50,51,52,53,54,55,56},
{8,9,-1,-1,-1,-1,-1,-1,57},
{10,11,58,59,60,61,-1,-1,62},
{12,13,-1,-1,-1,-1,-1,-1,63},
{14,15,-1,-1,-1,-1,-1,-1,64},
{16,17,-1,-1,-1,-1,-1,-1,65},
{21,22,66,67,68,69,70,-1,71},
{23,24,72,73,74,75,76,77,78},
{26,27,79,80,81,82,83,84,85},
{28,29,86,87,88,89,90,-1,91},
{30,31,92,93,94,95,-1,-1,96},
{32,33,97,98,99,100,101,102,103},
{34,35,104,105,106,107,108,109,110},
{36,37,111,112,113,114,115,-1,116},
{38,39,117,118,119,120,121,122,123},
{40,41,124,125,126,127,128,129,130},
{42,43,131,132,133,134,135,-1,136}
};
static const char *const extras_sounds[]={"BASE","SOFT","HARD","PULSE","DEEP","ALT","USER 1","USER 2","USER 3","USER 4","INIT","EDITED"};
static performance_rack extras_l,extras_r;
static pfx_full_dsp full;
static pfx_tempo detector;
static pfx_sequence sequence;
static pfx_snapshot staging, saved[32];
static uint32_t pending, recall_cutoff, saved_valid, cached_valid, staging_id;
static unsigned recall_immediate, audio_bars;
static uint16_t audio_values[PFX_LANES][9];
static uint32_t momentary_word, panic_request, panic_active, clipboard_valid;
static unsigned reset_offset;
static uint32_t clipboard[PFX_LANES][16];
static unsigned assign_stage,assign_slot;
typedef struct {uint32_t magic,version,check,valid[PFX_LANES];uint16_t v[PFX_LANES][4][9];} sound_storage;
static sound_storage sound_bank;
static unsigned sound_slot[PFX_LANES],menu_index,menu_return,menu_confirm,knob_bank,scope_step;
static unsigned assign[3],trigger_down,trigger_lane[3],paint_mask,erase_mask;
static unsigned sequence_bars,edit_bar,selected_step,pattern_id,pattern_dirty;
static uint32_t tone_request,tone_active;static unsigned tone_left,signal_age;
static int page,help,local_run,recording,host_inhibit,ready;
static unsigned raw_held,held,latched,audition,muted,input_retried,shift_down;
static unsigned preview_mask,preview_frames,phase_follow,previous_run;
static uint32_t phase_reset,tempo_view,meters_word,input_word,mute_word,activity_word,visual_word,global_word,live_word,paint_word,erase_word;
static uint32_t published[PFX_LANES][5];
static uint16_t observed[PFX_LANES][9];
static float discrete_delta[3], knob_delta[4],sr,clock_bpm,meter_in,meter_out;
static uint64_t tap_frame;
static double local_step;
static unsigned last_audio_step;
static int storage_status;
enum { CMD_TOGGLE,CMD_TAP,CMD_ROTATE_LEFT,CMD_ROTATE_RIGHT,CMD_PREVIEW,CMD_CANCEL_PREVIEW,CMD_RESIZE,CMD_ALL_PAIR,CMD_ONE_KNOB,CMD_ALL_KNOB,CMD_PAINT,CMD_ERASE,CMD_SET_CELL,CMD_CLEAR_CELL,CMD_COPY_LANE,CMD_PASTE_LANE,CMD_CLEAR_LANE,CMD_COPY_BAR,CMD_PASTE_BAR,CMD_CLEAR_BAR };
typedef struct {uint8_t kind,lane,knob;uint16_t step;uint32_t value;} edit_command;
#define EDIT_QUEUE 256u
static edit_command edits[EDIT_QUEUE];
static uint32_t edit_write,edit_read;
static float bound(float v,float max){
    union{float f;uint32_t u;}b={.f=v};if((b.u&0x7f800000u)==0x7f800000u)return 0;return v<0?0:v>max?max:v;
}
static unsigned lane(void){return (unsigned)(bound(vibe_param_get(P_LANE),PFX_LANES-1)+0.5f);}
static unsigned q(float v){return (unsigned)(bound(v,100)*2.55f+0.5f);}
static unsigned knob_get(unsigned l,unsigned k){int id=k<9?parameter_id[l][k]:-1;return id<0?0:(unsigned)(bound(vibe_param_get(id),pfx_knobs[l][k].max)+0.5f);}
static void knob_set(unsigned l,unsigned k,unsigned v){int id=parameter_id[l][k];if(id>=0){unsigned max=pfx_knobs[l][k].max;v=v>max?max:v;vibe_param_set(id,v);observed[l][k]=(uint16_t)v;}}
static uint32_t default_pair(unsigned l){return pfx_pair(knob_get(l,0),knob_get(l,1));}
static unsigned cursor_step(void){return edit_bar*16+selected_step;}
static uint16_t pattern_at(unsigned l){return pfx_sequence_mask(&sequence,l,edit_bar);}
static int queue_idle(void){return __atomic_load_n(&edit_read,__ATOMIC_ACQUIRE)==__atomic_load_n(&edit_write,__ATOMIC_RELAXED)&&!__atomic_load_n(&pending,__ATOMIC_ACQUIRE);}
static int enqueue(unsigned kind,unsigned l,unsigned step,unsigned k,uint32_t value){
    if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)&&kind!=CMD_CANCEL_PREVIEW){storage_status=-2;return 0;}
    uint32_t w=__atomic_load_n(&edit_write,__ATOMIC_RELAXED),rd=__atomic_load_n(&edit_read,__ATOMIC_ACQUIRE);
    if(w-rd>=EDIT_QUEUE){storage_status=-2;return 0;}
    edits[w%EDIT_QUEUE]=(edit_command){(uint8_t)kind,(uint8_t)l,(uint8_t)k,(uint16_t)step,value};
    __atomic_store_n(&edit_write,w+1,__ATOMIC_RELEASE);if(kind!=CMD_PREVIEW&&kind!=CMD_CANCEL_PREVIEW&&kind!=CMD_COPY_LANE&&kind!=CMD_COPY_BAR)pattern_dirty=1;return 1;
}
static int detent(float *state,float delta){float a=*state+delta;a=a>32?32:a< -32?-32:a;int n=(int)a;*state=a-n;return n;}
static unsigned bank_category_for(unsigned id){
    for(unsigned i=0;i<BANK_CATEGORIES;++i)if(id>=bank_categories[i].first&&id<bank_categories[i].first+bank_categories[i].count)return i;return 0;
}
static const char *sound_name(unsigned l,unsigned slot){int f=pfx_core[l];return f>=0&&slot<6?pfx_sounds[f][slot].name:extras_sounds[slot<12?slot:11];}
static const char *input_caption(void){
    unsigned w=__atomic_load_n(&input_word,__ATOMIC_ACQUIRE);return !(w&4u)?"WAIT":!(w&3u)?"NO IN":!(w&8u)?"SILENT":(w&3u)==3u?"STEREO":(w&1u)?"IN 1":"IN 2";
}
static void request_input(void){vibe_input_mode(0,VIBE_IN_LINE);vibe_input_mode(1,VIBE_IN_LINE);vibe_input_link(1);vibe_request(VIBE_REQ_AUDIO_INPUT);}
static unsigned bar_exponent(unsigned b){unsigned e=0;while(b>1){++e;b>>=1;}return e;}
static void publish(void){
    for(unsigned l=0;l<PFX_LANES;++l)for(unsigned j=0;j<5;++j){unsigned a=knob_get(l,2*j),b=j<4?knob_get(l,2*j+1):0;__atomic_store_n(&published[l][j],a|(b<<16),__ATOMIC_RELEASE);}
    unsigned bpm=(unsigned)(bound(vibe_param_get(P_TEMPO),240)*10+0.5f);
    __atomic_store_n(&global_word,q(vibe_param_get(P_MIX))|(bpm<<8)|((unsigned)local_run<<20)|((unsigned)recording<<21)|((unsigned)host_inhibit<<22)|((unsigned)(vibe_param_get(P_AUTO)>0.5f)<<23)|((unsigned)(vibe_param_get(P_BYPASS)>0.5f)<<24)|(bar_exponent(sequence_bars)<<25),__ATOMIC_RELEASE);
    unsigned triggers=0;for(unsigned i=0;i<3;++i)if(trigger_down&(1u<<i))triggers|=1u<<trigger_lane[i];
    __atomic_store_n(&momentary_word,held|raw_held|triggers,__ATOMIC_RELEASE);
    __atomic_store_n(&live_word,held|latched|audition|raw_held|triggers,__ATOMIC_RELEASE);
    __atomic_store_n(&paint_word,paint_mask,__ATOMIC_RELEASE);__atomic_store_n(&erase_word,erase_mask,__ATOMIC_RELEASE);__atomic_store_n(&mute_word,muted,__ATOMIC_RELEASE);
}
static void set_page(int p){
    /* Navigation never changes held audio or project state. */
    page=p;storage_status=0;for(unsigned i=0;i<4;++i)knob_delta[i]=0;menu_confirm=0;
}
static int overlay(int p){return p==BANK||p==SOUNDS||p==LENGTH||p==CLOCK||p==SAVE||p==ASSIGN||p==TOOLS;}
static int workspace(void){return overlay(page)?menu_return:page;}
static void open_menu(int p,unsigned index){int back=workspace();if(page==p){set_page(back);return;}menu_return=back;menu_index=index;discrete_delta[2]=0;assign_stage=0;set_page(p);}
static void open_bank(int back){(void)back;unsigned p=__atomic_load_n(&pending,__ATOMIC_ACQUIRE);open_menu(BANK,p==2?staging_id:pattern_id);}
static int running(void){return vibe_transport()->has?(vibe_transport()->playing&&!host_inhibit):local_run;}

static void apply_sound(unsigned fx,unsigned slot,int hear){
    if(slot>=11||(slot>=6&&slot<=9&&!(sound_bank.valid[fx]&(1u<<(slot-6)))))return;
    if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE))return;
    int f=pfx_core[fx];for(unsigned j=0;j<9;++j){
        unsigned v=pfx_defaults[fx][j];
        if(slot<6&&f>=0)v=pfx_sounds[f][slot].v[j];
        else if(slot<6&&f<0&&j<2){static const unsigned pairs[6][2]={{50,50},{25,25},{85,85},{25,85},{85,25},{65,40}};if(slot)v=pairs[slot][j];}
        else if(slot>=6&&slot<=9)v=sound_bank.v[fx][slot-6][j];
        knob_set(fx,j,v);
    }
    enqueue(CMD_ALL_PAIR,fx,0,0,default_pair(fx));sound_slot[fx]=slot;
    (void)hear;
}
static void apply_knob(unsigned l,unsigned k,unsigned v,int linked){
    if(parameter_id[l][k]<0||__atomic_load_n(&pending,__ATOMIC_ACQUIRE))return;
    unsigned oldmode=knob_get(l,0),oldrate=knob_get(l,1);
    if(l==8&&k==1&&oldmode!=6&&v>63)v=63;
    knob_set(l,k,v);
    if(k<2)enqueue(linked?CMD_ALL_KNOB:CMD_ONE_KNOB,l,cursor_step(),k,knob_get(l,k));
    if(l==8&&k==0&&((oldmode==6)!=(v==6))){
        unsigned n=(oldrate*(v==6?100:63)+(oldmode==6?50:31))/(oldmode==6?100:63);
        knob_set(l,1,n);enqueue(linked?CMD_ALL_KNOB:CMD_ONE_KNOB,l,cursor_step(),1,n);
    }
    sound_slot[l]=11;pattern_dirty=1;
}
static unsigned edit_value(unsigned l,unsigned k){
    uint32_t p=pfx_cell(&sequence,l,cursor_step());
    if(workspace()==EDIT&&scope_step&&k<2&&(p&PFX_ON))return pfx_pair_get(p,k);return knob_get(l,k);
}
static unsigned editor_knob(unsigned l,unsigned slot){
    unsigned n=knob_bank*4+slot;
    for(unsigned k=0;k<9;++k)if(parameter_id[l][k]>=0){if(!n)return k;--n;}return 9;
}
static unsigned editor_banks(unsigned l){unsigned n=0;for(unsigned k=0;k<9;++k)if(parameter_id[l][k]>=0)++n;return (n+3)/4;}
static void tweak(unsigned l,unsigned k,int move){
    if(k>=9||!move)return;unsigned max=pfx_knobs[l][k].max,step=shift_down?1:pfx_knobs[l][k].coarse;
    if(l==8&&k==1&&edit_value(l,0)!=6){max=63;step=shift_down?1:2;}
    if(l==13&&k==0&&!shift_down)step=knob_get(l,6)==2?20:25;
    unsigned v=(unsigned)bound((float)((int)edit_value(l,k)+move*(int)step),max);
    apply_knob(l,k,v,!scope_step||page!=EDIT);
}
static void slot_name(char *b,unsigned n){b[0]='p';b[1]='a';b[2]='t';b[3]='-';b[4]='0'+n/10;b[5]='0'+n%10;b[6]='.';b[7]='v';b[8]='1';b[9]=0;}
static uint32_t sound_hash(void){
    const unsigned char *p=(const unsigned char *)&sound_bank;unsigned off=(unsigned)((const unsigned char *)&sound_bank.check-p);uint32_t h=2166136261u;
    for(unsigned i=0;i<sizeof sound_bank;++i)if(i<off||i>=off+4){h^=p[i];h*=16777619u;}return h;
}
static void load_storage(void){
    saved_valid=cached_valid=0;for(unsigned i=0;i<32;++i){char name[12];slot_name(name,i);if(vibe_store_size(name)==sizeof(pfx_snapshot))saved_valid|=1u<<i;}
    int n=vibe_store_read("sounds.v1",&sound_bank,sizeof sound_bank);
    int ok=n==sizeof sound_bank&&sound_bank.magic==PFX_SNAPSHOT_MAGIC&&sound_bank.version==1&&sound_bank.check==sound_hash();
    if(ok)for(unsigned l=0;l<PFX_LANES;++l){if(sound_bank.valid[l]&~15u)ok=0;for(unsigned j=0;j<4;++j)for(unsigned k=0;k<9;++k)if(sound_bank.v[l][j][k]>pfx_knobs[l][k].max)ok=0;}
    if(!ok){unsigned char *p=(unsigned char *)&sound_bank;for(unsigned i=0;i<sizeof sound_bank;++i)p[i]=0;sound_bank.magic=PFX_SNAPSHOT_MAGIC;sound_bank.version=1;}
}
static void save_sound(unsigned l,unsigned slot){
    if(slot<6||slot>9)return;unsigned k=slot-6;
    if((sound_bank.valid[l]&(1u<<k))&&!menu_confirm){menu_confirm=1;return;}
    for(unsigned j=0;j<9;++j)sound_bank.v[l][k][j]=knob_get(l,j);
    sound_bank.valid[l]|=1u<<k;sound_slot[l]=slot;sound_bank.check=sound_hash();
    storage_status=vibe_store_write("sounds.v1",&sound_bank,sizeof sound_bank)==0?1:-1;menu_confirm=0;
}
static void save_pattern(unsigned k){
    if(k>=32)return;
    if(running()||!queue_idle()){storage_status=-2;return;}
    if((saved_valid&(1u<<k))&&!menu_confirm){menu_confirm=1;return;}
    pfx_snapshot *d=&saved[k];pfx_snapshot_init(d,sequence_bars);pfx_snapshot_take(d,&sequence,sequence_bars);
    for(unsigned l=0;l<PFX_LANES;++l)for(unsigned j=0;j<9;++j)d->values[l][j]=knob_get(l,j);
    for(unsigned j=0;j<3;++j)d->assign[j]=assign[j];
    d->check=pfx_snapshot_hash(d);saved_valid|=1u<<k;cached_valid|=1u<<k;char name[12];slot_name(name,k);
    storage_status=vibe_store_write(name,d,sizeof *d)==0?1:-1;if(storage_status==1){pattern_id=FACTORY_PATTERNS+k;pattern_dirty=0;}menu_confirm=0;
}
static int recall_pattern(unsigned id){
    if(id>=FACTORY_PATTERNS+32||recording||__atomic_load_n(&pending,__ATOMIC_ACQUIRE)){storage_status=-2;return 0;}
    /* A committed recall replaces preceding queued edits. Only the audio thread advances edit_read. */
    recall_cutoff=__atomic_load_n(&edit_write,__ATOMIC_RELAXED);
    if(id<FACTORY_PATTERNS)pfx_snapshot_factory(&staging,id,sequence_bars);
    else{unsigned k=id-FACTORY_PATTERNS;if(!(saved_valid&(1u<<k))){storage_status=-4;return 0;}
        if(!(cached_valid&(1u<<k))){char name[12];slot_name(name,k);
            if(vibe_store_read(name,&saved[k],sizeof saved[k])!=sizeof saved[k]||!pfx_snapshot_valid(&saved[k])){saved_valid&=~(1u<<k);storage_status=-3;return 0;}cached_valid|=1u<<k;}
        const unsigned char *a=(const unsigned char *)&saved[k];unsigned char *b=(unsigned char *)&staging;for(unsigned j=0;j<sizeof staging;++j)b[j]=a[j];
    }
    staging_id=id;
    __atomic_store_n(&pending,running()&&!recall_immediate?2:1,__ATOMIC_RELEASE);
    storage_status=2;return 1;
}
static void sync_recall(void){
    if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)!=3)return;
    for(unsigned l=0;l<PFX_LANES;++l){for(unsigned j=0;j<9;++j)knob_set(l,j,staging.values[l][j]);sound_slot[l]=11;}
    for(unsigned k=0;k<3;++k)assign[k]=staging.assign[k];
    sequence_bars=staging.bars;if(edit_bar>=sequence_bars)edit_bar=sequence_bars-1;
    pattern_id=staging_id;pattern_dirty=0;muted=0;audition=latched=paint_mask=erase_mask=0;
    publish();__atomic_store_n(&pending,0,__ATOMIC_RELEASE);
}
static int cancel_recall(void){
    uint32_t expected=2;
    return __atomic_compare_exchange_n(&pending,&expected,0,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
}
static int length_apply(unsigned b){
    if(!pfx_bars_valid(b))return 0;if(b==sequence_bars)return 1;
    if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)){storage_status=-2;return 0;}
    unsigned old=sequence_bars;if(!enqueue(CMD_RESIZE,0,old,0,b))return 0;
    sequence_bars=b;if(edit_bar>=b)edit_bar=b-1;return 1;
}
static void transport(int play){
    local_run=play;host_inhibit=!play;enqueue(CMD_CANCEL_PREVIEW,0,0,0,0);
    if(!play){cancel_recall();recording=0;held=latched=raw_held=audition=paint_mask=erase_mask=trigger_down=0;}
    if(vibe_transport()->has)vibe_transport_ask_play(play);
}
static void record_toggle(void){if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)){storage_status=-2;return;}recording=!recording;if(recording){pattern_dirty=1;if(!running())transport(1);}}
static void toggle_cell(void){unsigned l=lane();enqueue(CMD_TOGGLE,l,cursor_step(),0,default_pair(l));}
static void pad_action(unsigned id,int down,int raw){
    if(!down){if(id<PFX_LANES){if(raw)raw_held&=~(1u<<id);else held&=~(1u<<id);}return;}
    if((page==LIVE||page==PERFORM)&&id<PFX_LANES){if(raw)raw_held|=1u<<id;else held|=1u<<id;if(recording)enqueue(CMD_TAP,id,0,0,default_pair(id));}
    else if(page==GRID&&id<16){selected_step=id;toggle_cell();}
}
enum { NOP,TRIG1,TRIG2,TRIG3,ASSIGN1,ASSIGN2,ASSIGN3,LATCH,UNLATCH,ASSIGN_MENU,TAP,AUTO,LENGTH_MENU,TOOLS_MENU,PAINT,ERASE,MUTE,BANK_PREV,BANK_NEXT,SCOPE,AUDIT,SOUND_MENU,CAT_PREV,CAT_NEXT,LOAD,SAVE_SLOT,CANCEL,PREV,NEXT,OPEN_AUDIO,OPEN_CLOCK,OPEN_MIDI,OPEN_CTRL,OPEN_CV,OPEN_SYSTEM,INPUT_RETRY,TEST_OUT,RAW_TOGGLE,CANCEL_QUEUE };
static unsigned soft_action(unsigned k){
    static const unsigned actions[][6]={
        {LENGTH_MENU,TOOLS_MENU,PAINT,ERASE,MUTE,TAP},
        {TRIG1,TRIG2,TRIG3,LATCH,ASSIGN_MENU,TAP},
        {BANK_PREV,BANK_NEXT,SCOPE,AUDIT,SOUND_MENU,TAP},
        {CAT_PREV,CAT_NEXT,LOAD,NOP,CANCEL_QUEUE,CANCEL},
        {PREV,SAVE_SLOT,LOAD,NEXT,NOP,CANCEL},
        {PREV,NEXT,LOAD,NOP,NOP,CANCEL},
        {TRIG1,TRIG2,TRIG3,LATCH,ASSIGN_MENU,TAP},
        {OPEN_AUDIO,OPEN_CLOCK,OPEN_MIDI,OPEN_CTRL,OPEN_CV,OPEN_SYSTEM},
        {INPUT_RETRY,TEST_OUT,NOP,NOP,NOP,CANCEL},
        {RAW_TOGGLE,NOP,NOP,NOP,NOP,CANCEL},
        {NOP,NOP,NOP,NOP,NOP,CANCEL},
        {NOP,NOP,NOP,NOP,NOP,CANCEL},
        {NOP,NOP,NOP,NOP,NOP,CANCEL},
        {PREV,NEXT,LOAD,NOP,NOP,CANCEL},
        {PREV,NEXT,SAVE_SLOT,NOP,NOP,CANCEL},
        {PREV,NEXT,LOAD,NOP,NOP,CANCEL},
        {PREV,NEXT,LOAD,NOP,NOP,CANCEL}
    };
    if(shift_down){
        if(page==LIVE||page==PERFORM){static const unsigned sh[6]={ASSIGN1,ASSIGN2,ASSIGN3,UNLATCH,NOP,AUTO};return sh[k];}
        if(page==GRID||page==EDIT)return k==5?AUTO:NOP;
        return NOP;
    }
    return actions[page][k];
}
static const char *soft_name(unsigned k){
    unsigned a=soft_action(k);
    if(a>=TRIG1&&a<=TRIG3)return labels[assign[a-TRIG1]];
    if(a==MUTE)return muted&(1u<<lane())?"UNMUTE":"MUTE";
    if(a==SCOPE)return scope_step?"STEP":"ALL";
    if(a==CANCEL_QUEUE)return __atomic_load_n(&pending,__ATOMIC_ACQUIRE)==2?"UNQUEUE":"";
    if(a==RAW_TOGGLE)return vibe_param_get(P_RAW_MIDI)>0.5f?"RAW ON":"RAW OFF";
    static const char *const names2[]={"","","","","ASGN 1","ASGN 2","ASGN 3","HOLD","REL ALL","ASSIGN","TAP","AUTO","LENGTH","TOOLS","PAINT","ERASE","MUTE","BANK-","BANK+","SCOPE","AUDIT","SOUND","CAT-","CAT+","LOAD","SAVE","BACK","PREV","NEXT","AUDIO","CLOCK","MIDI","CTRL","CV/PED","SYSTEM","INPUT","TEST","RAW","UNQUEUE"};
    return names2[a];
}
static const char *global_name(unsigned k){
    static const char *const primary[]={"LIVE","BANK","SETUP","BYPASS","FX","SEQ"};
    static const char *const secondary[]={"","SAVE","CLOCK","","SOUNDS",""};
    return shift_down?secondary[k]:primary[k];
}
static void lights(void){
    unsigned l=lane(),v=__atomic_load_n(&visual_word,__ATOMIC_ACQUIRE),step=v&1023u;int run=(v&1024)!=0;
    uint16_t bits=pattern_at(l);for(int i=0;i<16;++i){
        if(page==LIVE||page==PERFORM||(page==BANK&&(menu_return==LIVE||menu_return==PERFORM))){vibe_led_pad(i,colors[i],((held|latched|raw_held)&(1u<<i))?1:0.15f);}
        else vibe_led_pad(i,colors[l],run&&step/16==edit_bar&&(step&15)==(unsigned)i?1:bits&(1u<<i)?0.65f:0.04f);
    }
    for(unsigned i=0;i<6;++i)vibe_label(VB_F1+i,soft_name(i));
    for(unsigned i=0;i<6;++i)vibe_label(VB_K1+i,global_name(i));
    vibe_led_button(VB_K1,0xf2a6e7,page==LIVE?1:0.18f);vibe_led_button(VB_K2,0xf5aac3,page==BANK||page==SAVE?1:0.18f);vibe_led_button(VB_K3,0x9be0f5,page>=SETUP&&page<=CLOCK?1:0.18f);vibe_led_button(VB_K5,0xa0e7ce,page==EDIT||page==SOUNDS?1:0.18f);vibe_led_button(VB_K6,0xf1efe5,page==GRID?1:0.18f);
    vibe_led_button(VB_K4,0xe6a45e,vibe_param_get(P_BYPASS)>0.5f?1:0.1f);vibe_led_button(VB_REC,0xf36b72,recording?1:0.1f);vibe_led_button(VB_PLAY,0x68c8b7,run?1:0.1f);vibe_led_button(VB_STOP,0xf2f2f2,run?0.1f:0.8f);
    for(unsigned i=0;i<6;++i){unsigned act=soft_action(i);float level=act==NOP?0:0.22f;uint32_t c=colors[l];
        if(act>=TRIG1&&act<=TRIG3){unsigned k=act-TRIG1;c=colors[assign[k]];level=(trigger_down&(1u<<k))?1:0.35f;}
        if((act==LATCH&&(latched&(1u<<l)))||(act==AUDIT&&(audition&(1u<<l)))||(act==MUTE&&(muted&(1u<<l)))||(act==PAINT&&paint_mask)||(act==ERASE&&erase_mask)||(act==AUTO&&vibe_param_get(P_AUTO)>0.5f))level=1;
        vibe_led_button(VB_F1+i,c,level);}

}
void vibe_on_init(float rate){
    vibe_play_keys(0);sr=rate;ready=rack_init(&extras_l,rate)&&rack_init(&extras_r,rate);full_init(&full,rate);tempo_init(&detector,rate);
    tempo_view=1200;clock_bpm=120;tap_frame=0;page=LIVE;help=local_run=recording=host_inhibit=0;raw_held=held=latched=audition=paint_mask=erase_mask=trigger_down=0;
    local_step=0;previous_run=shift_down=0;phase_reset=input_word=mute_word=activity_word=visual_word=0;preview_mask=preview_frames=phase_follow=0;edit_write=edit_read=meters_word=pending=0;meter_in=meter_out=0;muted=input_retried=0;
    recall_immediate=reset_offset=panic_request=panic_active=clipboard_valid=momentary_word=0;audio_bars=2;sequence_bars=2;edit_bar=selected_step=pattern_id=pattern_dirty=0;tone_request=tone_active=tone_left=0;signal_age=(unsigned)rate;last_audio_step=0;menu_index=menu_confirm=knob_bank=scope_step=assign_stage=assign_slot=0;menu_return=GRID;storage_status=0;
    assign[0]=9;assign[1]=13;assign[2]=2;
    for(unsigned i=0;i<3;++i)discrete_delta[i]=0;for(unsigned i=0;i<4;++i)knob_delta[i]=0;
    pfx_sequence_clear(&sequence);vibe_params(params,P_COUNT);vibe_param_groups(groups);
    for(unsigned l=0;l<PFX_LANES;++l){sound_slot[l]=10;for(unsigned k=0;k<9;++k)observed[l][k]=knob_get(l,k);}
    load_storage();publish();request_input();lights();
}
static void tap_tempo(void){
    if(vibe_transport()->has)return;uint64_t now=vibe_frames();
    if(tap_frame&&now>tap_frame){float bpm=60*sr/(float)(now-tap_frame);if(bpm>=40&&bpm<=240){vibe_param_set(P_AUTO,0);vibe_param_set(P_TEMPO,bpm);}}
    tap_frame=now;
}
static void toggle_auto(void){if(!vibe_transport()->has)vibe_param_set(P_AUTO,vibe_param_get(P_AUTO)>0.5f?0:1);}
static void manual_tempo(float bpm){if(!vibe_transport()->has){vibe_param_set(P_AUTO,0);vibe_param_set(P_TEMPO,40+bound(bpm-40,200));}}
static unsigned menu_max(void){return page==BANK?FACTORY_PATTERNS+31:page==SOUNDS?10:page==LENGTH?6:page==SAVE?31:page==CLOCK?8:page==ASSIGN?(assign_stage?PFX_LANES-1:2):page==TOOLS?5:0;}
static void move_menu(int n){if(n){menu_index=(unsigned)bound((float)((int)menu_index+n),menu_max());menu_confirm=0;storage_status=0;}}
static void go_back(void){if(overlay(page))set_page(menu_return);else if(page>=AUDIO&&page<=SYSTEM)set_page(SETUP);else set_page(LIVE);}
static void confirm_menu(void){
    unsigned l=lane();
    if(page==BANK){if(recall_pattern(menu_index))go_back();}
    else if(page==SOUNDS){if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)){storage_status=-2;return;}if(menu_index>=6&&menu_index<=9&&!(sound_bank.valid[l]&(1u<<(menu_index-6))))storage_status=-4;else{apply_sound(l,menu_index,0);go_back();}}
    else if(page==LENGTH){unsigned b=1u<<menu_index;if(b<sequence_bars&&!menu_confirm){menu_confirm=1;return;}if(length_apply(b))go_back();}
    else if(page==SAVE)save_pattern(menu_index);
    else if(page==ASSIGN){if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)){storage_status=-2;return;}if(!assign_stage){assign_slot=menu_index;assign_stage=1;menu_index=assign[assign_slot];}else{assign[assign_slot]=menu_index;pattern_dirty=1;go_back();}}
    else if(page==TOOLS){
        unsigned cmd=CMD_COPY_LANE+menu_index;
        unsigned valid=__atomic_load_n(&clipboard_valid,__ATOMIC_ACQUIRE);
        if((menu_index==1&&valid!=1)||(menu_index==4&&valid!=2)){storage_status=-6;return;}
        if(menu_index!=0&&menu_index!=3&&!menu_confirm){menu_confirm=1;return;}
        if(enqueue(cmd,l,edit_bar,0,0))go_back();
    }
    else if(page==CLOCK){
        if(menu_index>=7){recall_immediate=menu_index==7;go_back();return;}
        if(vibe_transport()->has){storage_status=-5;return;}
        if(menu_index==0)vibe_param_set(P_AUTO,0);
        else if(menu_index==1)vibe_param_set(P_AUTO,1);
        else if(menu_index==2||menu_index==3){cancel_recall();__atomic_store_n(&phase_reset,menu_index-1,__ATOMIC_RELEASE);transport(1);}
        else if(menu_index==4||menu_index==5){float bpm=(__atomic_load_n(&tempo_view,__ATOMIC_ACQUIRE)&65535u)/10.0f;manual_tempo(bpm*(menu_index==4?0.5f:2.0f));}
        else {storage_status=-5;return;}go_back();
    }
}
static void perform_action(unsigned a){
    unsigned l=lane();
    if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)&&(a==PAINT||a==ERASE||a==MUTE||a==LATCH||a==AUDIT||(a>=ASSIGN1&&a<=ASSIGN3))){storage_status=-2;return;}
    if(a>=TRIG1&&a<=TRIG3){unsigned k=a-TRIG1;trigger_lane[k]=assign[k];trigger_down|=1u<<k;if(recording)enqueue(CMD_TAP,assign[k],0,0,default_pair(assign[k]));return;}
    if(a>=ASSIGN1&&a<=ASSIGN3){assign[a-ASSIGN1]=l;pattern_dirty=1;return;}
    switch(a){
    case LATCH:latched^=1u<<l;if(recording&&(latched&(1u<<l)))enqueue(CMD_TAP,l,0,0,default_pair(l));break;
    case UNLATCH:latched=0;break;
    case ASSIGN_MENU:open_menu(ASSIGN,0);break;
    case TAP:tap_tempo();break;case AUTO:toggle_auto();break;
    case LENGTH_MENU:open_menu(LENGTH,bar_exponent(sequence_bars));break;case TOOLS_MENU:open_menu(TOOLS,0);break;
    case PAINT:if(running()){paint_mask=1u<<l;if(!erase_mask)enqueue(CMD_PAINT,l,0,0,default_pair(l));}else enqueue(CMD_SET_CELL,l,cursor_step(),0,default_pair(l));break;
    case ERASE:if(running()){erase_mask=1u<<l;if(!paint_mask)enqueue(CMD_ERASE,l,0,0,0);}else enqueue(CMD_CLEAR_CELL,l,cursor_step(),0,0);break;
    case MUTE:muted^=1u<<l;break;
    case BANK_PREV:knob_bank=(knob_bank+editor_banks(l)-1)%editor_banks(l);break;
    case BANK_NEXT:knob_bank=(knob_bank+1)%editor_banks(l);break;
    case SCOPE:scope_step=!scope_step;break;
    case AUDIT:audition^=1u<<l;break;
    case SOUND_MENU:open_menu(SOUNDS,sound_slot[l]<11?sound_slot[l]:0);break;
    case CAT_PREV:case CAT_NEXT:{unsigned cat=bank_category_for(menu_index);menu_index=bank_categories[(cat+(a==CAT_PREV?BANK_CATEGORIES-1:1))%BANK_CATEGORIES].first;storage_status=menu_confirm=0;break;}
    case LOAD:confirm_menu();break;
    case SAVE_SLOT:if(page==SAVE)save_pattern(menu_index);else if(page==SOUNDS)save_sound(l,menu_index);break;
    case CANCEL_QUEUE:if(cancel_recall())storage_status=0;break;
    case CANCEL:go_back();break;case PREV:move_menu(-1);break;case NEXT:move_menu(1);break;
    case OPEN_AUDIO:set_page(AUDIO);break;case OPEN_CLOCK:open_menu(CLOCK,vibe_param_get(P_AUTO)>0.5f?1:0);break;
    case OPEN_MIDI:set_page(MIDI);break;case OPEN_CTRL:set_page(CTRL);break;case OPEN_CV:set_page(CV);break;case OPEN_SYSTEM:set_page(SYSTEM);break;
    case INPUT_RETRY:request_input();input_retried=1;break;
    case TEST_OUT:__atomic_store_n(&tone_request,1,__ATOMIC_RELEASE);break;
    case RAW_TOGGLE:{int on=vibe_param_get(P_RAW_MIDI)>0.5f;vibe_param_set(P_RAW_MIDI,!on);if(on)raw_held=0;break;}
    default:break;
    }
}
static void global_key(unsigned id){
    help=0;
    if(shift_down){switch(id){case VB_K2:open_menu(SAVE,pattern_id>=FACTORY_PATTERNS?pattern_id-FACTORY_PATTERNS:0);break;case VB_K3:open_menu(CLOCK,vibe_param_get(P_AUTO)>0.5f?1:0);break;case VB_K5:open_menu(SOUNDS,sound_slot[lane()]<11?sound_slot[lane()]:0);break;default:break;}return;}
    switch(id){case VB_K1:set_page(LIVE);break;case VB_K2:open_bank(workspace());break;case VB_K3:set_page(SETUP);break;case VB_K4:vibe_param_set(P_BYPASS,vibe_param_get(P_BYPASS)>0.5f?0:1);break;case VB_K5:set_page(EDIT);break;case VB_K6:set_page(GRID);break;}
}
void vibe_on_event(const vibe_event *e){
    sync_recall();
    if(e->type==VIBE_EV_BUTTON&&e->id==VB_SHIFT){shift_down=e->down;lights();return;}
    int gesture=((e->type==VIBE_EV_BUTTON||e->type==VIBE_EV_PAD||e->type==VIBE_EV_KEY)&&e->down)||(e->type==VIBE_EV_ENCODER&&e->value!=0)||(e->type==VIBE_EV_TOUCH&&e->id==VIBE_TOUCH_DOWN);
    unsigned input_state=__atomic_load_n(&input_word,__ATOMIC_ACQUIRE);if(input_state&8u)input_retried=0;
    if(gesture&&!input_retried&&!(input_state&8u)){input_retried=1;request_input();}
    if(e->type==VIBE_EV_TRANSPORT&&e->id==VIBE_TRANSPORT_PLAY){local_run=e->down!=0;host_inhibit=0;if(!local_run){cancel_recall();recording=0;raw_held=held=latched=audition=paint_mask=erase_mask=trigger_down=0;}enqueue(CMD_CANCEL_PREVIEW,0,0,0,0);publish();return;}
    if(e->type==VIBE_EV_BUTTON&&!e->down){if(e->id>=VB_F1&&e->id<=VB_F3)trigger_down&=~(1u<<(e->id-VB_F1));if(e->id==VB_F3)paint_mask=0;if(e->id==VB_F4)erase_mask=0;publish();lights();return;}
    if(e->type==VIBE_EV_BUTTON&&e->down){
        if(e->id==VB_STOP){transport(0);if(shift_down){__atomic_store_n(&panic_request,1,__ATOMIC_RELEASE);__atomic_store_n(&tone_request,0,__ATOMIC_RELEASE);}publish();lights();return;}
        if(e->id==VB_PLAY){if(shift_down&&!vibe_transport()->has){cancel_recall();__atomic_store_n(&phase_reset,1,__ATOMIC_RELEASE);}transport(1);publish();lights();return;}
        if(e->id==VB_REC){if(!shift_down)record_toggle();publish();lights();return;}
        if(e->id>=VB_K1&&e->id<=VB_K6){global_key(e->id);publish();lights();return;}
        if(e->id==VB_HOME){help=!help;return;}
        if(e->id==VB_RETURN){if(help)help=0;else go_back();publish();lights();return;}
    }
    if(e->type==VIBE_EV_PAD&&!e->down){pad_action(e->id,0,0);publish();return;}
    if(e->type==VIBE_EV_MIDI&&vibe_param_get(P_RAW_MIDI)>0.5f){
        unsigned status=e->midi[0],note=e->midi[1],vel=e->midi[2];
        if((status&15u)==9u&&((status&240u)==0x80u||(status&240u)==0x90u)&&note>=36&&note<=51){int down=(status&240u)==0x90u&&vel;if(!help||!down)pad_action(note-36,down,1);publish();lights();return;}
        if(status==0xb9&&(note==120||note==123)){raw_held=0;publish();return;}
    }
    if(e->type==VIBE_EV_PARAM){
        if(e->id==P_RAW_MIDI&&vibe_param_get(P_RAW_MIDI)<0.5f)raw_held=0;
        if(e->id==P_LANE)knob_bank=0;
        for(unsigned l=0;l<PFX_LANES;++l)for(unsigned k=0;k<9;++k)if(parameter_id[l][k]==e->id){unsigned v=knob_get(l,k);if(v!=observed[l][k]){if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)){knob_set(l,k,observed[l][k]);continue;}observed[l][k]=v;sound_slot[l]=11;pattern_dirty=1;if(k<2&&!__atomic_load_n(&pending,__ATOMIC_ACQUIRE))enqueue(CMD_ALL_KNOB,l,0,k,v);}}
        publish();lights();return;
    }
    if(help)return;
    unsigned l=lane();
    if(e->type==VIBE_EV_BUTTON&&e->down&&e->id>=VB_F1&&e->id<=VB_F6)perform_action(soft_action(e->id-VB_F1));
    else if(overlay(page)){
        if(e->type==VIBE_EV_ENCODER&&e->id==VE_DATA)move_menu(detent(&discrete_delta[2],e->value));
        if(e->type==VIBE_EV_BUTTON&&e->down&&(e->id==VB_DATA_PUSH||e->id==VB_ENTER))confirm_menu();
    }else if(e->type==VIBE_EV_ENCODER){
        if(e->id==VE_B)vibe_param_set(P_MIX,bound(vibe_param_get(P_MIX)+e->value,100));
        else if(page==LIVE||page==GRID||page==EDIT){
            if(e->id==VE_A){unsigned next=(unsigned)bound((float)((int)l+detent(&discrete_delta[0],e->value)),PFX_LANES-1);if(next!=l){knob_bank=0;vibe_param_set(P_LANE,next);}}
            else if(e->id==VE_DATA&&(page==GRID||(page==EDIT&&scope_step)))selected_step=(unsigned)bound((float)((int)selected_step+detent(&discrete_delta[2],e->value)),15);
            else if(e->id>=VE_1&&e->id<=VE_4){unsigned k=e->id-VE_1;
                if(page==EDIT)tweak(l,editor_knob(l,k),detent(&knob_delta[k],e->value));
                else if(k<2)tweak(l,k,detent(&knob_delta[k],e->value));
                else if(k==2)tweak(l,8,detent(&knob_delta[k],e->value));
                else if(e->value!=0&&!vibe_transport()->has)manual_tempo(vibe_param_get(P_TEMPO)+e->value*(shift_down?0.1f:1));}
        }
    }else if(e->type==VIBE_EV_PAD&&e->down)pad_action(e->id,1,0);
    else if(e->type==VIBE_EV_TOUCH&&e->id==VIBE_TOUCH_DOWN&&page==GRID){
        int x=VIBE_TOUCH_X(e),y=VIBE_TOUCH_Y(e);if(y>=58&&y<198&&x>=8&&x<470){unsigned first=l<10?0:l-9;unsigned next=first+(unsigned)(y-58)/14;vibe_param_set(P_LANE,next);if(x>=86){selected_step=(unsigned)(x-86)/24;toggle_cell();}}
    }else if(e->type==VIBE_EV_BUTTON&&e->down&&(page==GRID||page==EDIT)){
        if(e->id==VB_OCT_DOWN||e->id==VB_OCT_UP){int d=e->id==VB_OCT_UP?1:-1;if(shift_down)enqueue(d>0?CMD_ROTATE_RIGHT:CMD_ROTATE_LEFT,l,edit_bar,0,0);else edit_bar=(edit_bar+sequence_bars+d)%sequence_bars;}
        else if(page==GRID&&(e->id==VB_DATA_PUSH||e->id==VB_ENTER))toggle_cell();
    }
    publish();lights();
}

static unsigned step_at(double pos,unsigned count){if(!(pos>=0&&pos<2147483647.0))return 0;return (unsigned)pos&(count-1);}
static int audio_commit(unsigned expected,uint16_t values[PFX_LANES][9],unsigned *count){
    uint32_t state=expected;
    if(!__atomic_compare_exchange_n(&pending,&state,4,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return 0;
    if(expected==1)__atomic_store_n(&edit_read,recall_cutoff,__ATOMIC_RELEASE);
    preview_frames=preview_mask=0;audio_bars=staging.bars;*count=16*audio_bars;
    pfx_snapshot_apply(&sequence,&staging,audio_bars);
    for(unsigned i=0;i<PFX_LANES;++i)for(unsigned k=0;k<9;++k)values[i][k]=audio_values[i][k]=staging.values[i][k];
    __atomic_store_n(&pending,3,__ATOMIC_RELEASE);return 1;
}
void vibe_on_audio(const float *in,float *l,float *r,int frames){
    unsigned recall_state=__atomic_load_n(&pending,__ATOMIC_ACQUIRE);
    uint16_t values[PFX_LANES][9];
    for(unsigned i=0;i<PFX_LANES;++i)for(unsigned k=0;k<5;++k){uint32_t w=__atomic_load_n(&published[i][k],__ATOMIC_ACQUIRE);values[i][2*k]=w&65535u;if(k<4)values[i][2*k+1]=w>>16;}
    uint32_t words[PFX_LANES]={0};
    uint32_t g=__atomic_load_n(&global_word,__ATOMIC_ACQUIRE);
    unsigned live=__atomic_load_n(&live_word,__ATOMIC_ACQUIRE);
    unsigned muted_now=__atomic_load_n(&mute_word,__ATOMIC_ACQUIRE);
    unsigned mix=(g&(1u<<24))?0:g&255u;
    unsigned count=16u<<((g>>25)&7u);if(count>PFX_STEPS_MAX)count=PFX_STEPS_MAX;
    if(recall_state==3){count=16*audio_bars;for(unsigned i=0;i<PFX_LANES;++i)for(unsigned k=0;k<9;++k)values[i][k]=audio_values[i][k];live=__atomic_load_n(&momentary_word,__ATOMIC_ACQUIRE);muted_now=0;}
    else if(recall_state==1&&audio_commit(1,values,&count)){live=__atomic_load_n(&momentary_word,__ATOMIC_ACQUIRE);muted_now=0;recall_state=3;}
    unsigned painting=__atomic_load_n(&paint_word,__ATOMIC_ACQUIRE),erasing=__atomic_load_n(&erase_word,__ATOMIC_ACQUIRE);
    const vibe_transport_info *t=vibe_transport();
    int host=t->has&&t->bpm>0&&t->bpm<=999;
    unsigned running=host?(t->playing&&!(g&(1u<<22))):((g>>20)&1u);
    if(!running&&recall_state==2){cancel_recall();recall_state=0;}
    unsigned record=running&&((g>>21)&1u);
    unsigned resync=__atomic_exchange_n(&phase_reset,0,__ATOMIC_ACQ_REL);
    if(!running||(!previous_run&&!host)||(resync&&!host))local_step=0;
    if(!running||host)phase_follow=0;
    previous_run=running;
    double rate=(sr>0&&sr<400000)?sr:48000;
    if(__atomic_exchange_n(&panic_request,0,__ATOMIC_ACQ_REL)){reset_offset=0;__atomic_store_n(&panic_active,1,__ATOMIC_RELEASE);preview_frames=preview_mask=tone_left=0;live=painting=erasing=0;}
    unsigned resetting=__atomic_load_n(&panic_active,__ATOMIC_ACQUIRE);
    if(resetting){unsigned end=reset_offset+65536u;if(end>sizeof full)end=sizeof full;unsigned char *p=(unsigned char*)&full;for(unsigned j=reset_offset;j<end;++j)p[j]=0;reset_offset=end;if(end==sizeof full){full.rate=rate;full.master=1;rack_init(&extras_l,rate);rack_init(&extras_r,rate);__atomic_store_n(&panic_active,0,__ATOMIC_RELEASE);}}
    const float *in2=vibe_input(1);
    unsigned channels=(in?1u:0)|(in2?2u:0);
    if(!in)in=in2;
    float mixed[VIBE_MAX_BLOCK];
    if(in2&&in){for(int i=0;i<frames;++i)mixed[i]=0.5f*in[i]+0.5f*in2[i];}
    tempo_feed(&detector,in2&&in?mixed:in,(unsigned)frames);
    unsigned auto_on=(g>>23)&1u;
    float manual=(float)((g>>8)&4095u)/10;
    if(manual<40)manual=40;
    float target=host?t->bpm:manual;
    if(!host&&auto_on&&detector.source!=TEMPO_SEARCH&&detector.target>0)target=detector.target;
    if(host||!auto_on||!running)clock_bpm=target;
    else {float limit=3.0f*(float)frames/(float)rate,d=target-clock_bpm;clock_bpm+=d>limit?limit:d< -limit?-limit:d;}
    double bpm=clock_bpm;
    unsigned mode=host?5u:auto_on?1u+detector.source:0u;
    __atomic_store_n(&tempo_view,(unsigned)(bpm*10+0.5)|(mode<<16),__ATOMIC_RELEASE);
    double increment=4*bpm/(60*rate);
    double position=host?t->beat*4:local_step;
    float beat_phase=0;int phase_ok=auto_on&&!host&&tempo_phase(&detector,&beat_phase);
    if(phase_ok){beat_phase-=(float)(frames*detector.target/(60*rate));if(beat_phase<0)beat_phase+=1;}
    if(resync&&!host){phase_follow=phase_ok;if(phase_ok){
        /* Start on a future grid boundary, not a partial step. */
        clock_bpm=detector.target;bpm=clock_bpm;increment=4*bpm/(60*rate);
        float wait=1-beat_phase,bar;
        if(resync==2&&tempo_bar_phase(&detector,&bar)){
            bar-=(float)(frames*bpm/(60*rate));if(bar<0)bar+=4;wait=4-bar;
        }
        if(wait>0.985f&&resync==1)wait=0; /* within 7 ms of beat */
        position=-4*wait;
    }}
    if(!auto_on)phase_follow=0;
    if(running&&position>=0&&phase_follow&&phase_ok){
        float local=(float)(position/4);local-=(unsigned)local;
        float error=beat_phase-local;if(error>0.5f)error-=1;if(error< -0.5f)error+=1;
        if(error<0.2f&&error> -0.2f){float trim=error*0.15f;if(trim>0.025f)trim=0.025f;if(trim< -0.025f)trim=-0.025f;increment*=1+trim;}
    }
    unsigned step=step_at(position,count);
    uint32_t rd=__atomic_load_n(&edit_read,__ATOMIC_RELAXED), wr=__atomic_load_n(&edit_write,__ATOMIC_ACQUIRE);
    for(;rd!=wr;++rd){edit_command cmd=edits[rd%EDIT_QUEUE];unsigned l=cmd.lane;
        if(cmd.kind>=CMD_COPY_LANE&&cmd.kind<=CMD_CLEAR_BAR){unsigned start=cmd.step*16;
            if(cmd.kind==CMD_COPY_LANE){for(unsigned j=0;j<16;++j)clipboard[0][j]=pfx_cell(&sequence,l,start+j);__atomic_store_n(&clipboard_valid,1,__ATOMIC_RELEASE);}
            else if(cmd.kind==CMD_COPY_BAR){for(unsigned i=0;i<PFX_LANES;++i)for(unsigned j=0;j<16;++j)clipboard[i][j]=pfx_cell(&sequence,i,start+j);__atomic_store_n(&clipboard_valid,2,__ATOMIC_RELEASE);}
            else if(cmd.kind==CMD_PASTE_LANE||cmd.kind==CMD_CLEAR_LANE){for(unsigned j=0;j<16;++j)pfx_cell_set(&sequence,l,start+j,cmd.kind==CMD_PASTE_LANE?clipboard[0][j]:0);}
            else {for(unsigned i=0;i<PFX_LANES;++i)for(unsigned j=0;j<16;++j)pfx_cell_set(&sequence,i,start+j,cmd.kind==CMD_PASTE_BAR?clipboard[i][j]:0);}
            continue;}
        if(cmd.kind==CMD_RESIZE){pfx_sequence_resize(&sequence,cmd.step,cmd.value);continue;}
        if(cmd.kind==CMD_CANCEL_PREVIEW){preview_mask=preview_frames=0;continue;}
        if(cmd.kind==CMD_PREVIEW){preview_mask=1u<<l;preview_frames=(unsigned)(rate*1.5);continue;}
        if(cmd.kind==CMD_ROTATE_LEFT||cmd.kind==CMD_ROTATE_RIGHT){pfx_sequence_rotate(&sequence,l,cmd.step,cmd.kind==CMD_ROTATE_RIGHT);continue;}
        if(cmd.kind==CMD_ALL_PAIR||cmd.kind==CMD_ALL_KNOB){for(unsigned j=0;j<count;++j){uint32_t p=pfx_cell(&sequence,l,j);if(p&PFX_ON)pfx_cell_set(&sequence,l,j,cmd.kind==CMD_ALL_PAIR?PFX_ON|cmd.value:pfx_pair_edit(p,cmd.knob,cmd.value));}continue;}
        if(cmd.kind==CMD_TOGGLE){uint32_t p=pfx_cell(&sequence,l,cmd.step);pfx_cell_set(&sequence,l,cmd.step,p&PFX_ON?0:PFX_ON|cmd.value);}
        else if(cmd.kind==CMD_SET_CELL)pfx_cell_set(&sequence,l,cmd.step,PFX_ON|cmd.value);
        else if(cmd.kind==CMD_CLEAR_CELL)pfx_cell_set(&sequence,l,cmd.step,0);
        else if(cmd.kind==CMD_ONE_KNOB){uint32_t p=pfx_cell(&sequence,l,cmd.step);if(p&PFX_ON)pfx_cell_set(&sequence,l,cmd.step,pfx_pair_edit(p,cmd.knob,cmd.value));}
        else if(running&&position>=0){if(cmd.kind==CMD_TAP&&record)pfx_cell_set(&sequence,l,step,PFX_ON|cmd.value);
            else if(cmd.kind==CMD_PAINT&&!erasing)pfx_cell_set(&sequence,l,step,PFX_ON|cmd.value);
            else if(cmd.kind==CMD_ERASE&&!painting)pfx_cell_set(&sequence,l,step,0);}
    }
    __atomic_store_n(&edit_read,rd,__ATOMIC_RELEASE);
    float pin=0,pout=0;unsigned active_mask=0;
    if(__atomic_exchange_n(&tone_request,0,__ATOMIC_ACQ_REL)&&!resetting)tone_left=(unsigned)(rate*0.5);
    unsigned tone_total=(unsigned)(rate*0.5);
    for(int off=0;off<frames;){
        unsigned n=(unsigned)(frames-off);
        if(n>PD_BLOCK)n=PD_BLOCK;
        step=step_at(position,count);
        if(recall_state==2&&running&&position>=0&&(step&15u)==0&&step!=last_audio_step&&audio_commit(2,values,&count)){
            recall_state=3;live=__atomic_load_n(&momentary_word,__ATOMIC_ACQUIRE);muted_now=painting=erasing=0;step=step_at(position,count);
        }
        if(running){
            unsigned k=1;
            while(k<n&&((position<0)==(position+increment*k<0))&&step_at(position+increment*k,count)==step)++k;
            n=k;
        }
        if(preview_frames&&n>preview_frames)n=preview_frames;
        unsigned mask=live|(preview_frames?preview_mask:0);
        uint16_t step_values[PFX_LANES][9];
        for(unsigned i=0;i<PFX_LANES;++i){
            for(unsigned k=0;k<9;++k)step_values[i][k]=values[i][k];
            unsigned bit=1u<<i;
            if(running&&position>=0){
                if((record&&(live&bit))||((painting&bit)&&!erasing))pfx_cell_set(&sequence,i,step,PFX_ON|pfx_pair(values[i][0],values[i][1]));
                if((erasing&bit)&&!painting)pfx_cell_set(&sequence,i,step,0);
                uint32_t cell=pfx_cell(&sequence,i,step);
                if((cell&PFX_ON)&&!(muted_now&bit)){mask|=bit;if(!(live&bit)){step_values[i][0]=pfx_pair_get(cell,0);step_values[i][1]=pfx_pair_get(cell,1);}}
            }
            if(pfx_core[i]<0)words[i]=((step_values[i][0]*255u/100u)<<16)|((step_values[i][1]*255u/100u)<<24)|(step_values[i][8]*255u/100u);
        }
        active_mask=mask;
        if(preview_frames){preview_frames-=n;if(!preview_frames)preview_mask=0;}
        float scratch[PD_BLOCK],dry_l[PD_BLOCK],dry_r[PD_BLOCK];
        for(unsigned j=0;j<n;++j){float a=in?in[off+j]:0,b=in2?in2[off+j]:a;dry_l[j]=a;dry_r[j]=b;}
        if(resetting){for(unsigned j=0;j<n;++j){float a=dry_l[j],b=dry_r[j];l[off+j]=a>1?1:a< -1?-1:a;r[off+j]=b>1?1:b< -1?-1:b;}active_mask=0;}
        else{
        rack_process(&extras_l,words,mask&~PFX_CORE_MASK,255,(float)bpm,dry_l,l+off,scratch,n);
        rack_process(&extras_r,words,mask&~PFX_CORE_MASK,255,(float)bpm,dry_r,r+off,scratch,n);
        int wrap=running&&step==0&&last_audio_step!=0;last_audio_step=step;
        full_process(&full,step_values,mask,(float)bpm,dry_l,dry_r,l+off,r+off,n,mix/255.0f,wrap);
        }
        last_audio_step=step;
        for(unsigned j=0;j<n;++j){if(tone_left){unsigned age=tone_total-tone_left;float fade=bound((float)age/(float)(rate*0.015),1)*bound((float)tone_left/(float)(rate*0.015),1);float ph=440.0f*age/(float)rate;ph-=(unsigned)ph;l[off+j]=r[off+j]=0.04f*fade*vd_sin(ph);--tone_left;}float a=in?in[off+j]:0,b=l[off+j];a=a<0?-a:a;b=b<0?-b:b;if(in2){float v=in2[off+j];if(v<0)v=-v;if(v>a)a=v;}float rv=r[off+j];if(rv<0)rv=-rv;if(rv>b)b=rv;if(a>pin)pin=a;if(b>pout)pout=b;}
        if(running)position+=increment*n;
        off+=(int)n;
    }
    if(!host&&running){local_step=position;while(local_step>=count)local_step-=count;}
    __atomic_store_n(&activity_word,mix?active_mask:0,__ATOMIC_RELEASE);
    float decay=1.0f-(float)frames/(float)(rate*0.25);if(decay<0)decay=0;
    meter_in=pin>meter_in*decay?pin:meter_in*decay;meter_out=pout>meter_out*decay?pout:meter_out*decay;
    unsigned mi=(unsigned)(bound(meter_in,1)*255),mo=(unsigned)(bound(meter_out,1)*255);
    if(pin>0.00005f)signal_age=0;else if(signal_age<(unsigned)rate)signal_age+=(unsigned)frames;
    if(pin>0.00005f&&!mi)mi=1;
    __atomic_store_n(&input_word,4u|channels|((channels&&signal_age<(unsigned)(rate*0.5))?8u:0),__ATOMIC_RELEASE);
    __atomic_store_n(&tone_active,tone_left!=0,__ATOMIC_RELEASE);
    __atomic_store_n(&meters_word,mi|(mo<<8),__ATOMIC_RELEASE);
    __atomic_store_n(&visual_word,step|(running?1024u:0)|(host?2048u:0)|(phase_follow&&phase_ok?4096u:0)|(running&&position<0?8192u:0),__ATOMIC_RELEASE);
}

static const char *storage_message(void){return menu_confirm?(page==LENGTH?"SHORTEN? CLICK AGAIN":page==TOOLS?"REPLACE / CLEAR? CLICK AGAIN":"OVERWRITE? SAVE AGAIN"):storage_status==1?"SAVED TO HOST":storage_status==-1?"SAVED IN RAM ONLY":storage_status==-2?"BUSY / STOP FIRST":storage_status==-3?"INVALID STORED SLOT":storage_status==-4?"EMPTY USER SLOT":storage_status==-5?"HOST / UNAVAILABLE":storage_status==-6?"COPY MATCHING TYPE FIRST":storage_status==2?"APPLIED":"TURN DATA / CLICK";}
static const char *fmt_value(unsigned l,unsigned k,unsigned v,char *b){
    int f=pfx_core[l];
    static const char *const divs[]={"1/1","1/2","1/4","1/8","1/16","1/32","1/64","1/128","1/256"};
    static const char *const quality[]={"HQ","LOFI 8","LOFI 16","LOFI 32","LOFI 64"};
    static const char *const waves[]={"SINE","SQUARE","SAW UP","SAW DOWN"};
    static const char *const filters[]={"LP6","HP6","BP6","COMB","LP12","HP12","BR12","BP12","LP24","HP24","BR24","BP24","LADDER 1","LADDER 2","LADDER 3","LADDER 4"};
    static const char *const vowels[]={"U","O","A:","A","OE","UE","AE","E","I"};
    static const char *const level[]={"GATE 25","GATE 37","GATE 50","GATE 62","TREMOLO","AUTO PAN","GAIN"};
    static const char *const vinyl[]={"STOP","START","MSEC"};
    if(f<0||k==8)return vg_itoa(v,b);
    if((f==0||f==1||f==11)&&(k==0||(f==11&&k==2)))return divs[v];
    if((f==0||f==1||f==11)&&k==7)return quality[v];
    if(f==0&&k==1)return vg_itoa((int)v-200,b);if(f==0&&(k==2||k==5))return vg_itoa((int)v-25,b);
    if(f==1&&(k==1||k==2))return vg_itoa(v+25,b);if(f==1&&k==5)return vg_itoa((int)v-25,b);
    if((f==0&&k==3)||(f==5&&k==6)||(f==12&&k==4)||(f==13&&k==3))return vg_itoa((int)v-100,b);
    if(f==2&&k==0)return vg_itoa(256+v*16,b);if(f==2&&k==1)return vg_ftoa((v-48.0f)/2,1,b);if(f==2&&k==2)return vg_itoa(v+50,b);
    if(f==3&&k==5)return waves[v];if(f==3&&k==1)return vg_itoa(v*5,b);
    if((f==3&&k==2)||(f==4&&k==3)||(f==9&&k==4)||(f==10&&k==0)||(f==13&&k==1&&knob_get(l,0)!=6))return vg_ftoa((v+1)*0.25f,2,b);
    if(f==4&&k==0){if(!v)return "OFF";return knob_get(l,6)==2?vg_itoa(v*5,b):vg_ftoa(v*0.01f,2,b);}if(f==4&&k==6)return vinyl[v];
    if(f==5&&k==5)return vg_itoa(v+1,b);if(f==5&&k==7)return v==0?"NORMAL":v==1?"SYNC":"NARROW";
    if(f==6&&k==0){static const char *const note[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};const char *n=note[v%12];unsigned i=0;while(*n)b[i++]=*n++;b[i++]='2'+v/12;b[i]=0;return b;}
    if(f==7&&k==0)return vg_itoa(16-v,b);if(f==7&&k==1)return vg_itoa((int)(sr/(v+1)),b);
    if(f==8&&k==1)return filters[v];if(f==8&&(k==4||k==5))return vowels[v];
    if(f==9&&k==2)return vg_itoa((int)v-67,b);if(f==9&&k==3)return vg_itoa(v+1,b);
    if(f==10&&k==1)return vg_itoa(v*50,b);if(f==10&&k==2)return vg_itoa(v+1,b);if(f==10&&k==3)return vg_itoa((int)v-90,b);if(f==10&&k==7)return v==0?"LP":v==1?"BYPASS":"HP";
    if(f==11&&k==3)return vg_ftoa((v-24.0f)/2,1,b);if(f==12&&k==0)return vg_itoa(600+25*v,b);
    if(f==13&&k==0)return level[v];if(f==13&&k==5)return vg_ftoa((v-120.0f)/10,1,b);
    if((f==3&&k==4)||(f==7&&k==2)||(f==13&&k==4))return vg_itoa(v+100,b);
    int is_hz=(f==3&&k==0)||(f==8&&k==0)||(f==9&&k==0)||(f==10&&k==5)||(f==6&&k==5)||(f==11&&k==5)||(f==12&&(k==5||k==6));
    if(is_hz){int off=f==6||f==11||f==12;if(off&&!v)return "OFF";unsigned idx=v-(off?1:0);float freq=20;for(unsigned i=0;i<idx;++i)freq*=1.014545335f;if(f==3&&v==383)freq=5000;if(idx==479)freq=20000;return vg_itoa((int)(freq+0.5f),b);}
    return vg_itoa(v,b);
}
static const char *pattern_name(unsigned id,char *b){if(id<FACTORY_PATTERNS)return bank_records[id].name;b[0]='U';b[1]='S';b[2]='E';b[3]='R';b[4]=' ';unsigned n=id-FACTORY_PATTERNS+1;b[5]='0'+n/10;b[6]='0'+n%10;b[7]=0;return b;}
static void preset_strip(int y,uint32_t color){char b[12];vg_rect(8,y,464,18,0x414449);vg_text(bank_categories[bank_category_for(pattern_id)].name,12,y+3,VG_SMALL,color,0);vg_text(pattern_name(pattern_id,b),127,y+3,VG_SMALL,0xf2f2f2,0);if(pattern_dirty)vg_text("*",280,y+3,VG_SMALL,0xe6a45e,0);if(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)==2){char qn[12];vg_text("NEXT",298,y+3,VG_SMALL,0xe6a45e,0);vg_text(pattern_name(staging_id,qn),336,y+3,VG_SMALL,0xf2f2f2,0);}}
static void soft_draw(uint32_t color){for(unsigned i=0;i<6;++i){vg_rect(i*80+1,282,78,37,0x414449);vg_text(soft_name(i),i*80+6,293,VG_SMALL,color,0);}}
static void dial(int x,int y,int enc,const char *label,const char *value,float norm,uint32_t color){
    vg_rect(x,y,108,60,0x414449);vg_text(label,x+5,y+4,VG_SMALL,0xc0c9d1,0);vg_circle(x+22,y+40,15,0x55595e);
    float phase=0.375f+0.75f*norm;vg_line(x+22,y+40,x+22+10*vd_sin(phase+0.25f),y+40+10*vd_sin(phase),2,color);
    vg_text(value,x+43,y+30,VG_MED,0xf2f2f2,0);vibe_led_ring(enc,norm,0);vibe_link_encoder(enc,label,value);
}
static void draw_preset_overlay(uint32_t color){
    const bank_category *cat=&bank_categories[bank_category_for(menu_index)];
    unsigned lower=cat->first,upper=lower+cat->count;
    char a[12],b[12],name[12];
    vg_rect(42,57,396,140,0x242527);
    vg_rect(44,59,392,136,0x45484d);
    vg_rect(44,59,392,2,color);
    vg_text("PRESET",54,66,VG_SMALL,0xc0c9d1,0);
    vg_text(cat->name,129,66,VG_MED,color,0);
    vg_text(vg_itoa(menu_index-lower+1,a),349,66,VG_SMALL,0xf2f2f2,0);
    vg_text("/",375,66,VG_SMALL,0x9caab5,0);
    vg_text(vg_itoa(cat->count,b),388,66,VG_SMALL,0xf2f2f2,0);
    if(menu_index>lower)vg_text(pattern_name(menu_index-1,name),66,89,VG_SMALL,0x9caab5,0);
    vg_rect(52,106,376,29,0x60646a);
    vg_rect(52,106,3,29,color);
    vg_text(pattern_name(menu_index,name),62,112,VG_MED,0xf2f2f2,0);
    if(menu_index==pattern_id)vg_text("ON",397,115,VG_SMALL,color,0);
    if(menu_index>=FACTORY_PATTERNS&&!(saved_valid&(1u<<(menu_index-FACTORY_PATTERNS))))vg_text("EMPTY",367,115,VG_SMALL,0xe6a45e,0);
    if(menu_index+1<upper)vg_text(pattern_name(menu_index+1,name),66,140,VG_SMALL,0x9caab5,0);
    vg_text(storage_status<0?storage_message():"TURN DATA / CLICK TO LOAD",54,162,VG_SMALL,color,0);
    vg_text(__atomic_load_n(&pending,__ATOMIC_ACQUIRE)==2?"F5 UNQUEUE / RETURN BACK":recall_immediate?"IMMEDIATE / RETURN BACK":"NEXT BAR / RETURN BACK",54,179,VG_SMALL,0xc0c9d1,0);
    vibe_link_page("PRESET");
    vibe_link_encoder(VE_A,"","");
    vibe_link_encoder(VE_B,"","");
    vibe_link_encoder(VE_DATA,"Browse / click",pattern_name(menu_index,name));
    vibe_led_ring(VE_A,0,0);
    vibe_led_ring(VE_B,0,0);
    vibe_led_ring(VE_DATA,(float)menu_index/(FACTORY_PATTERNS+31),0);
}
static void draw_menu_overlay(uint32_t color){
    static const char *const clock_names[]={"MANUAL","AUTO AUDIO","ALIGN BEAT","ALIGN BAR","HALF BPM","DOUBLE BPM","HOST (AUTO)","LOAD NOW","LOAD NEXT BAR"};
    static const char *const slot_names[]={"TRIGGER 1","TRIGGER 2","TRIGGER 3"};
    const char *title=page==SOUNDS?"SOUNDS":page==LENGTH?"LENGTH":page==CLOCK?"CLOCK":page==SAVE?"SAVE":page==ASSIGN?"ASSIGN":"TOOLS";
    char b[16],c[16];const char *name="";
    if(page==SOUNDS)name=sound_name(lane(),menu_index);
    else if(page==LENGTH)name=vg_itoa(1u<<menu_index,b);
    else if(page==CLOCK)name=clock_names[menu_index];
    else if(page==SAVE)name=pattern_name(FACTORY_PATTERNS+menu_index,b);
    else if(page==ASSIGN)name=assign_stage?labels[menu_index]:slot_names[menu_index];
    else {static const char *const tools[]={"COPY LANE","PASTE LANE","CLEAR LANE","COPY BAR","PASTE BAR","CLEAR BAR"};name=tools[menu_index];}
    vg_rect(42,57,396,140,0x242527);vg_rect(44,59,392,136,0x45484d);vg_rect(44,59,392,2,color);
    vg_text(title,54,67,VG_MED,color,0);if(page==SOUNDS)vg_text(labels[lane()],210,67,VG_SMALL,color,0);vg_text(vg_itoa(menu_index+1,c),350,67,VG_SMALL,0xdce9e5,0);
    vg_rect(52,101,376,34,0x60646a);vg_text(name,62,109,VG_BIG,0xf2f2f2,0);
    vg_text(page==CLOCK&&storage_status>=0?recall_immediate?"RECALL: IMMEDIATE":"RECALL: NEXT BAR":page==SAVE&&storage_status==0&&!menu_confirm?"STOP FIRST / CLICK TO SAVE":storage_message(),54,151,VG_SMALL,color,0);
    vg_text(page==SOUNDS?"F2 SAVE USER SOUND / RETURN BACK":"TURN DATA / CLICK / RETURN BACK",54,179,VG_SMALL,0xc0c9d1,0);
    vibe_link_page(title);vibe_link_encoder(VE_A,"","");vibe_link_encoder(VE_B,"","");vibe_link_encoder(VE_DATA,"Browse / click",name);
}
void vibe_on_draw(uint16_t *fb){
    (void)fb;sync_recall();if(help){const char *rows[24];unsigned n=0;for(unsigned i=0;i<6;++i){static const char *const keys[]={"K1","K2","K3","K4","K5","K6"};rows[n++]=keys[i];rows[n++]=global_name(i);}for(unsigned i=0;i<6;++i){static const char *const keys[]={"F1","F2","F3","F4","F5","F6"};rows[n++]=keys[i];rows[n++]=soft_name(i);}vg_controls(shift_down?"SHIFT CONTROLS":"PAGE CONTROLS",rows,n/2);return;}
    unsigned l=lane(),v=__atomic_load_n(&visual_word,__ATOMIC_ACQUIRE),step=v&1023u,active=__atomic_load_n(&activity_word,__ATOMIC_ACQUIRE);
    uint32_t color=colors[l];vg_clear(0x303236);vg_rect(0,0,480,3,color);
    int view=workspace();
    const char *title=view==GRID?"PATTERN":view==LIVE?"LIVE":view==EDIT?"FX EDIT":"SETUP";
    vg_text("POCKET FX",10,8,VG_BIG,0xf2f2f2,0);vg_text(title,160,7,VG_MED,color,0);vibe_link_page(title);
    unsigned tv=__atomic_load_n(&tempo_view,__ATOMIC_ACQUIRE),tm=tv>>16;float effective=(tv&65535u)/10.0f;char bpmstr[16];
    vg_text(vg_ftoa(effective,1,bpmstr),150,25,VG_MED,0xf2f2f2,0);vg_text(tm==5?"HOST":tm==4?"HOLD":tm==3?"FALLBACK":tm==2?"PRIMARY":tm==1?"SEARCH":"MAN",210,25,VG_SMALL,tm==2||tm==3?0x68c8b7:0x9caab5,0);
    vg_text(__atomic_load_n(&panic_active,__ATOMIC_ACQUIRE)?"RESET":!ready?"DRY ONLY":(v&2048)?"HOST":(v&8192)?"ARM":(v&4096)?"SYNC":(v&1024)?"RUN":"STOP",395,12,VG_MED,0xb9c9d2,0);
    vg_text(__atomic_load_n(&tone_active,__ATOMIC_ACQUIRE)?"TEST OUT":input_caption(),395,28,VG_SMALL,(__atomic_load_n(&input_word,__ATOMIC_ACQUIRE)&8u)?0x68c8b7:0xe6a45e,0);vg_text(vibe_param_get(P_BYPASS)>0.5f?"BYPASS":active?"FX ON":"DRY",395,44,VG_SMALL,active?0x68c8b7:0x9caab5,0);
    unsigned meters=__atomic_load_n(&meters_word,__ATOMIC_ACQUIRE);vg_text("IN",276,7,VG_SMALL,0x9caab5,0);vg_text("OUT",276,22,VG_SMALL,0x9caab5,0);
    vg_rect(304,10,66,7,0x414449);vg_rect(304,25,66,7,0x414449);vg_rect(304,10,66*(meters&255u)/255,7,0x68c8b7);vg_rect(304,25,66*((meters>>8)&255u)/255,7,0xe6a45e);
    char master[16];vg_text("WET",10,26,VG_SMALL,0x9caab5,0);vg_text(vg_ftoa(vibe_param_get(P_MIX),0,master),48,25,VG_SMALL,0xf2f2f2,0);
    if(recording)vg_circle(150,16,4,0xf36b72);
    char bar[12],len[12];vg_text(vg_itoa(edit_bar+1,bar),10,44,VG_SMALL,0xf2f2f2,0);vg_text("/",28,44,VG_SMALL,0x9caab5,0);vg_text(vg_itoa(sequence_bars,len),38,44,VG_SMALL,0xf2f2f2,0);
    if(view==EDIT){
        vg_text(labels[l],10,66,VG_BIG,color,0);vg_text(sound_name(l,sound_slot[l]),10,95,VG_MED,0xe6edf2,0);
        char bk[8];vg_text("BANK",350,66,VG_SMALL,0xb9c9d2,0);vg_text(vg_itoa(knob_bank+1,bk),400,66,VG_MED,color,0);
        vg_text(shift_down?"FINE":"COARSE",350,95,VG_SMALL,0xb9c9d2,0);vg_text(scope_step?"STEP":"ALL",350,114,VG_SMALL,0xb9c9d2,0);
        preset_strip(198,color);
        for(unsigned j=0;j<4;++j){unsigned k=editor_knob(l,j);char b[16];if(k<9){unsigned val=edit_value(l,k);dial(9+j*117,218,VE_1+j,pfx_knobs[l][k].name,fmt_value(l,k,val,b),(float)val/pfx_knobs[l][k].max,color);}else{vibe_link_encoder(VE_1+j,"","");vibe_led_ring(VE_1+j,0,0);}}
    }else if(view==LIVE||view==PERFORM){
        for(unsigned j=0;j<3;++j){int x=10+j*155;unsigned a=assign[j];vg_rect(x,60,148,63,trigger_down&(1u<<j)?colors[a]:0x414449);vg_text(labels[a],x+8,78,VG_MED,trigger_down&(1u<<j)?0x303236:colors[a],0);char n[8];vg_text(vg_itoa(j+1,n),x+8,103,VG_SMALL,0xc0c9d1,0);}
        for(unsigned j=0;j<16;++j){int x=10+j*29;vg_rect(x,133,25,17,(step&15)==j&&(v&1024)?color:0x414449);}
        for(unsigned j=0;j<PFX_LANES;++j){int x=10+j*24;vg_rect(x,160,20,20,active&(1u<<j)?colors[j]:0x414449);}
        vg_text("ACTIVE FX",10,182,VG_SMALL,0xc0c9d1,0);vg_text("MASTER WET",310,182,VG_SMALL,0xc0c9d1,0);
        char w[16];vg_text(vg_ftoa(vibe_param_get(P_MIX),0,w),426,180,VG_MED,color,0);
        preset_strip(198,color);
        char a[16],b[16],c[16],d[16];unsigned av=knob_get(l,0),bv=knob_get(l,1),mv=knob_get(l,8);
        dial(9,218,VE_1,pfx_knobs[l][0].name,fmt_value(l,0,av,a),(float)av/pfx_knobs[l][0].max,color);
        dial(126,218,VE_2,pfx_knobs[l][1].name,fmt_value(l,1,bv,b),(float)bv/pfx_knobs[l][1].max,color);
        dial(243,218,VE_3,"FX mix",vg_itoa(mv,c),mv/100.0f,color);dial(360,218,VE_4,"BPM",vg_ftoa(effective,1,d),bound(effective-40,200)/200,color);
    }else if(view>=SETUP&&view<=SYSTEM){
        static const char *const heads[]={"CONNECTIONS","AUDIO INPUT","MIDI","CONTROLLERS","CV / PEDAL","SYSTEM"};
        vg_text(heads[view-SETUP],10,68,VG_BIG,color,0);
        const char *rows[4]={0};
        if(view==SETUP){rows[0]="Choose one of the six sections below.";rows[1]="Audio and clock use the native host.";rows[2]="Unsupported routing is not enabled.";}
        else if(view==AUDIO){rows[0]="Line input / linked stereo";rows[1]="INPUT requests host stream";rows[2]="TEST: quiet output-only tone";}
        else if(view==MIDI){rows[0]="Raw fallback: channel 10, notes 36-51";rows[1]=vibe_param_get(P_RAW_MIDI)>0.5f?"Raw MIDI enabled":"Raw MIDI disabled";rows[2]="Use host mapping OR raw fallback";}
        else if(view==CTRL){rows[0]="Host controller mapping / LEDs";rows[1]="Launchpad and configured SMC profile";rows[2]="Pair and select devices in host";}
        else if(view==CV){rows[0]="CV and pedal mapping not implemented";rows[1]="Host capabilities vary";}
        else{rows[0]="Pocket FX 0.8 development";rows[1]="32 pattern / 4 sound slots per FX";rows[2]="Host storage; hardware not qualified";}
        for(unsigned j=0;j<4;++j)if(rows[j])vg_text(rows[j],12,108+j*27,VG_MED,0xe6edf2,0);
        preset_strip(198,color);for(unsigned j=0;j<4;++j)vibe_link_encoder(VE_1+j,"","");
    }else{
        unsigned first=l<10?0:l-9;
        for(unsigned beat=0;beat<4;++beat){char b[8];vg_text(vg_itoa(beat+1,b),87+beat*96,44,VG_SMALL,0x9caab5,0);}
        for(unsigned row=0;row<10;++row){unsigned i=first+row;int y=58+row*14;uint16_t bits=pattern_at(i);
            vg_rect(8,y,464,13,i==l?0x50545a:0x3b3e42);vg_rect(8,y,3,13,muted&(1u<<i)?0x555555:colors[i]);vg_text(labels[i],16,y,VG_SMALL,i==l?0xf2f2f2:0xbac6ce,0);
            for(unsigned k=0;k<16;++k){int x=86+k*24;uint32_t fill=bits&(1u<<k)?(muted&(1u<<i)?0x56606a:colors[i]):k%4==0?0x55595e:0x414449;vg_rect(x,y+2,20,10,fill);
                if(i==l&&k==selected_step&&view==GRID){vg_rect(x,y,20,1,0xffffff);vg_rect(x,y+12,20,1,0xffffff);}
                if((v&1024)&&step/16==edit_bar&&k==(step&15))vg_rect(x+8,y+2,4,10,0xffffff);}
            if(active&(1u<<i))vg_rect(77,y+1,5,11,colors[i]);}
        preset_strip(198,color);
        char a[16],b[16],c[16],d[16];unsigned av=knob_get(l,0),bv=knob_get(l,1);float mix=knob_get(l,8);
        dial(9,218,VE_1,pfx_knobs[l][0].name,fmt_value(l,0,av,a),(float)av/pfx_knobs[l][0].max,color);
        dial(126,218,VE_2,pfx_knobs[l][1].name,fmt_value(l,1,bv,b),(float)bv/pfx_knobs[l][1].max,color);
        dial(243,218,VE_3,"FX mix",vg_ftoa(mix,0,c),mix/100,color);dial(360,218,VE_4,"BPM",vg_ftoa(effective,1,d),bound(effective-40,200)/200,color);
    }
    vibe_link_encoder(VE_A,"Lane",labels[l]);char mw[16];vibe_link_encoder(VE_B,"Master wet",vg_ftoa(vibe_param_get(P_MIX),0,mw));char stepstr[12];vibe_link_encoder(VE_DATA,"Step",vg_itoa(selected_step+1,stepstr));
    vibe_led_ring(VE_A,(float)l/(PFX_LANES-1),0);vibe_led_ring(VE_B,vibe_param_get(P_MIX)/100.0f,0);vibe_led_ring(VE_DATA,selected_step/15.0f,0);
    if(page==BANK)draw_preset_overlay(color);else if(overlay(page))draw_menu_overlay(color);
    soft_draw(0xf2f2f2);lights();
}
