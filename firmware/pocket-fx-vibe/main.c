/* SPDX-License-Identifier: GPL-3.0-only */
#include "vibe.h"
#include "vibe_gfx.h"
#include "vibe_dsp.h"
#include "rack.h"
#include "tempo.h"
VIBE_PARALLEL_AUDIO

enum { P_LANE, P_MIX, P_FIRST, P_TEMPO=18, P_RAW_MIDI, P_AUTO, P_GATE_A, P_GATE_B, P_REPEAT_A, P_REPEAT_B, P_BYPASS, P_COUNT };
enum { GRID, LIVE, EDIT };
static const char *const names[RACK_LANES]={"Crush","Tremolo","Filter","Drive","Phaser","Auto-wah","Fuzz","Noise","Gate","Repeat"};
static const char *const labels[RACK_LANES]={"CRUSH","TREM","FILTER","DRIVE","PHASER","WAH","FUZZ","NOISE","GATE","REPEAT"};
static const uint32_t colors[RACK_LANES]={0xe6a45e,0x68c8b7,0x8cacf2,0xdf97c6,0xb6a1e8,0x87c9e8,0xe68c7e,0xb6c882,0x70c7a2,0xe5ca72};
static const vibe_param params[P_COUNT]={
    {"effect","Edit lane",0,9,0,"",10,names},
    {"mix","Master wet",0,100,100,"%",0,0},
    {"crush_bits","Bit reduction",0,100,50,"%",0,0},
    {"crush_hold","Sample hold",0,100,18,"%",0,0},
    {"trem_rate","Tremolo rate",0,100,58,"%",0,0},
    {"trem_depth","Tremolo depth",0,100,61,"%",0,0},
    {"filter_cutoff","Filter cutoff",0,100,61,"%",0,0},
    {"filter_resonance","Resonance",0,100,18,"%",0,0},
    {"drive_amount","Drive amount",0,100,37,"%",0,0},
    {"drive_tone","Drive tone",0,100,61,"%",0,0},
    {"phaser_rate","Phaser rate",0,100,35,"%",0,0},
    {"phaser_depth","Phaser depth",0,100,65,"%",0,0},
    {"wah_sens","Wah sensitivity",0,100,45,"%",0,0},
    {"wah_reso","Wah resonance",0,100,45,"%",0,0},
    {"fuzz_amount","Fuzz amount",0,100,40,"%",0,0},
    {"fuzz_bias","Fuzz bias",0,100,25,"%",0,0},
    {"noise_hiss","Hiss",0,100,20,"%",0,0},
    {"noise_crackle","Crackle",0,100,15,"%",0,0},
    {"tempo","Internal tempo",40,240,120,"BPM",0,0},
    {"raw_midi","Raw MIDI ch 10",0,1,0,"",2,0},
    {"auto_tempo","Audio BPM detection",0,1,1,"",2,0},
    {"gate_rate","Gate division",0,100,35,"%",0,0},
    {"gate_duty","Gate duty",0,100,50,"%",0,0},
    {"repeat_length","Repeat division",0,100,25,"%",0,0},
    {"repeat_mix","Repeat depth",0,100,100,"%",0,0},
    {"bypass","Master bypass",0,1,0,"",2,0},
};
static const char *const groups[P_COUNT]={"PERFORM","PERFORM","CRUSH","CRUSH","TREMOLO","TREMOLO","FILTER","FILTER","DRIVE","DRIVE","PHASER","PHASER","WAH","WAH","FUZZ","FUZZ","NOISE","NOISE","PERFORM","PERFORM","PERFORM","GATE","GATE","REPEAT","REPEAT","PERFORM"};
/* Independently authored two-control variations, not imported factory sounds.
   BASE uses the existing parameter defaults; USER remembers manual edits in RAM. */
static const char *const sound_names[]={"BASE","SOFT","HARD","USER"};
static const uint8_t variations[RACK_LANES][2][2]={
    {{25,5},{85,60}},{{30,25},{80,95}},{{80,10},{25,72}},
    {{15,65},{85,45}},{{18,30},{75,90}},{{25,25},{80,70}},
    {{20,20},{90,65}},{{8,5},{65,65}},{{15,75},{80,25}},{{10,40},{75,100}}
};
static const char *const short_a[RACK_LANES]={"Bits","Rate","Cutoff","Drive","Rate","Sense","Fuzz","Hiss","Division","Division"};
static const char *const short_b[RACK_LANES]={"Hold","Depth","Reso","Tone","Depth","Reso","Bias","Crackle","Duty","Depth"};
static const char *const help_rows[]={
    "A / B","Effect lane / sound preset preview",
    "1 / 2","Selected effect parameters",
    "3 / 4","Master wet / manual BPM",
    "DATA","Step select (push toggles)",
    "F1 / F2","Grid / Live",
    "F3","Step / latch / audition",
    "F4","Mute selected pattern lane",
    "F5 / K5","Edit and audition",
    "F6","Enable or retry audio input",
    "- / +","Rotate selected pattern lane",
    "REC STOP PLAY","Live overdub and transport",
    "SHIFT + PLAY","Align bar 1 to nearest detected beat",
    "K1 / K2 / K3","Tap / Auto BPM / Raw MIDI",
    "K4 / K6","Master bypass / Grid",
    "HOME / RETURN","Help / return to Live",
    "PADS / TOUCH","Optional steps or live FX"
};
static performance_rack rack,rack_right;
static pfx_tempo detector;
static uint32_t tempo_view;
static float clock_bpm;
static uint64_t tap_frame;
static int lane_param(unsigned i){return i<8?P_FIRST+(int)i*2:P_GATE_A+(int)(i-8)*2;}
static uint16_t pattern[RACK_LANES]; /* audio-owned */
static uint32_t pattern_view[RACK_LANES]; /* audio -> control */
enum { CMD_TOGGLE, CMD_TAP, CMD_ROTATE_LEFT, CMD_ROTATE_RIGHT, CMD_PREVIEW, CMD_CANCEL_PREVIEW };
typedef struct { uint8_t kind,lane,step; } edit_command;
#define EDIT_QUEUE 128u
static edit_command edits[EDIT_QUEUE];
static uint32_t edit_write,edit_read;
static uint32_t meters_word, input_word, mute_word;
static unsigned muted, input_retried;
static unsigned sound_slot[RACK_LANES];
static float user_values[RACK_LANES][2], observed_values[RACK_LANES][2];
static float discrete_delta[3];
static unsigned preview_mask,preview_frames,phase_follow;
static uint32_t activity_word;
static float meter_in,meter_out;
/* Single writer per word. Audio flow takes snapshots; no waits or shared DSP state. */
static uint32_t lane_words[RACK_LANES], global_word, live_word, visual_word;
static int page, help, local_run, cursor, ready, recording, host_inhibit;
static unsigned raw_held;
static unsigned latched, held;
static double local_step;
static float sr;
static unsigned previous_run, shift_down;
static uint32_t phase_reset;
static uint16_t pattern_at(unsigned i){return (uint16_t)__atomic_load_n(&pattern_view[i],__ATOMIC_ACQUIRE);}
static void enqueue(unsigned kind,unsigned lane_id,unsigned step){
    uint32_t w=__atomic_load_n(&edit_write,__ATOMIC_RELAXED);
    uint32_t rd=__atomic_load_n(&edit_read,__ATOMIC_ACQUIRE);
    if(w-rd>=EDIT_QUEUE)return;
    edits[w%EDIT_QUEUE]=(edit_command){(uint8_t)kind,(uint8_t)lane_id,(uint8_t)step};
    __atomic_store_n(&edit_write,w+1,__ATOMIC_RELEASE);
}
static float bound(float v,float max){
    union{float f;uint32_t u;} b={.f=v};
    if((b.u&0x7f800000u)==0x7f800000u)return 0;
    return v<0?0:v>max?max:v;
}
static unsigned lane(void){return (unsigned)(bound(vibe_param_get(P_LANE),RACK_LANES-1)+0.5f);}
static unsigned q(float v){return (unsigned)(bound(v,100)*2.55f+0.5f);}
static int detent(unsigned id,float v){
    float a=discrete_delta[id]+v;if(a>32)a=32;if(a< -32)a=-32;
    int n=(int)a;discrete_delta[id]=a-n;return n;
}
static void remember_sound(unsigned fx){
    int p=lane_param(fx);
    user_values[fx][0]=observed_values[fx][0]=vibe_param_get(p);user_values[fx][1]=observed_values[fx][1]=vibe_param_get(p+1);
    sound_slot[fx]=3;
}
static void choose_sound(unsigned fx,int direction){
    if(!direction)return;
    unsigned slot=(unsigned)((int)sound_slot[fx]+direction)&3u;
    int p=lane_param(fx);
    for(int j=0;j<2;++j){
        float v=slot==0?params[p+j].def:slot==3?user_values[fx][j]:variations[fx][slot-1][j];
        vibe_param_set(p+j,v);observed_values[fx][j]=vibe_param_get(p+j);
    }
    sound_slot[fx]=slot;
    if(page!=GRID&&!recording&&!local_run&&!vibe_transport()->playing)enqueue(CMD_PREVIEW,fx,0);
}
static void request_input(void){vibe_input_link(1);vibe_request(VIBE_REQ_AUDIO_INPUT);}
static const char *input_caption(void){
    unsigned w=__atomic_load_n(&input_word,__ATOMIC_ACQUIRE);
    return !(w&4u)?"WAIT":(w&3u)==3u?"STEREO":(w&1u)?"IN 1":(w&2u)?"IN 2":"NO IN";
}
static const char *action_caption(void){return page==LIVE?"LATCH":page==EDIT?"AUDIT":"STEP";}
static void publish(void){
    for(unsigned i=0;i<RACK_LANES;++i){
        uint32_t w=(q(vibe_param_get(lane_param(i)))<<16)|(q(vibe_param_get(lane_param(i)+1))<<24);
        __atomic_store_n(&lane_words[i],w,__ATOMIC_RELEASE);
    }
    unsigned bpm=(unsigned)(bound(vibe_param_get(P_TEMPO),240)*10+0.5f);
    __atomic_store_n(&global_word,q(vibe_param_get(P_MIX))|(bpm<<8)|((unsigned)local_run<<20)|((unsigned)recording<<21)|((unsigned)host_inhibit<<22)|((unsigned)(vibe_param_get(P_AUTO)>0.5f)<<23)|((unsigned)(vibe_param_get(P_BYPASS)>0.5f)<<24),__ATOMIC_RELEASE);
    __atomic_store_n(&live_word,held|latched|raw_held,__ATOMIC_RELEASE);
    __atomic_store_n(&mute_word,muted,__ATOMIC_RELEASE);
}
static void set_page(int p){if(p!=page){held=latched=raw_held=0;enqueue(CMD_CANCEL_PREVIEW,0,0);} page=p;
    if(p==EDIT&&!recording&&!local_run&&!vibe_transport()->playing)enqueue(CMD_PREVIEW,lane(),0);}
static void toggle_cell(void){enqueue(CMD_TOGGLE,lane(),(unsigned)cursor);}
static void transport(int play){
    local_run=play;host_inhibit=!play;enqueue(CMD_CANCEL_PREVIEW,0,0);
    if(!play){recording=0;held=latched=raw_held=0;}
    if(vibe_transport()->has) vibe_transport_ask_play(play);
}
static void record_toggle(void){
    recording=!recording;
    if(recording){set_page(LIVE);if(!local_run){transport(1);}}
}
static void pad_action(unsigned id,int down,int raw){
    if(!down){if(id<RACK_LANES){if(raw)raw_held&=~(1u<<id);else held&=~(1u<<id);}return;}
    if(page==LIVE&&id<RACK_LANES){
        if(raw)raw_held|=1u<<id;else held|=1u<<id;
        if(recording)enqueue(CMD_TAP,id,0);
    }else if(page!=LIVE&&id<RACK_STEPS){cursor=(int)id;toggle_cell();}
}
static void lights(void){
    unsigned fx=lane();
    unsigned v=__atomic_load_n(&visual_word,__ATOMIC_ACQUIRE);
    int running=(v&16)!=0;
    unsigned step=v&15;
    for(int i=0;i<16;++i){
        if(page==LIVE){
            if(i<RACK_LANES) vibe_led_pad(i,colors[i],((held|latched|raw_held)&(1u<<i))?1.0f:0.15f);
            else vibe_led_pad(i,0,0);
        }else{
            float level=(pattern_at(fx)&(1u<<i))?0.65f:0.04f;
            if(running&&step==(unsigned)i) level=1;
            vibe_led_pad(i,colors[fx],level);
        }
    }
    vibe_label(VB_F1,"GRID");vibe_label(VB_F2,"LIVE");
    vibe_label(VB_F3,action_caption());vibe_label(VB_F4,(muted&(1u<<fx))?"UNMUTE":"MUTE");
    vibe_label(VB_F5,"EDIT");vibe_label(VB_F6,"INPUT");
    vibe_label(VB_K1,"TAP");vibe_label(VB_K2,"AUTO");vibe_led_button(VB_K2,0x68c8b7,vibe_param_get(P_AUTO)>0.5f?1:0.1f);
    vibe_label(VB_K3,"MIDI");vibe_label(VB_K4,"BYPASS");
    vibe_led_button(VB_K3,0x88aaff,vibe_param_get(P_RAW_MIDI)>0.5f?1:0.1f);vibe_label(VB_K5,"FX");vibe_label(VB_K6,"SEQ");
    vibe_led_button(VB_REC,0xf36b72,recording?1:0.1f);
    vibe_led_button(VB_K4,0xe6a45e,vibe_param_get(P_BYPASS)>0.5f?1:0.1f);
    vibe_led_button(VB_PLAY,0x68c8b7,running?1:0.1f);
    vibe_led_button(VB_STOP,0xf2f2f2,running?0.1f:0.8f);
    vibe_led_button(VB_F1,0x90b5c5,page==GRID?1:0.15f);
    vibe_led_button(VB_F2,0x90b5c5,page==LIVE?1:0.15f);
    vibe_led_button(VB_F3,colors[fx],page!=GRID?((latched&(1u<<fx))?1:0.1f):((pattern_at(fx)&(1u<<cursor))?1:0.1f));
    vibe_led_button(VB_F4,0xf36b72,(muted&(1u<<fx))?1:0.1f);
    vibe_led_button(VB_F6,0x68c8b7,(__atomic_load_n(&input_word,__ATOMIC_ACQUIRE)&3u)?0.2f:1.0f);
    vibe_led_button(VB_F5,colors[fx],page==EDIT?1:0.15f);
}
void vibe_on_init(float rate){
    sr=rate;int left_ok=rack_init(&rack,rate),right_ok=rack_init(&rack_right,rate);ready=left_ok&&right_ok;
    tempo_init(&detector,rate);tempo_view=1200;clock_bpm=120;tap_frame=0;
    page=LIVE;help=local_run=cursor=recording=host_inhibit=0;latched=held=raw_held=0;local_step=0;previous_run=0;
    muted=input_retried=shift_down=0;phase_reset=0;input_word=mute_word=activity_word=0;
    preview_mask=preview_frames=phase_follow=0;for(int i=0;i<3;++i)discrete_delta[i]=0;
    edit_write=edit_read=meters_word=0;meter_in=meter_out=0;
    for(unsigned i=0;i<RACK_LANES;++i){pattern[i]=0;pattern_view[i]=0;}
    __atomic_store_n(&visual_word,0,__ATOMIC_RELAXED);
    vibe_params(params,P_COUNT);vibe_param_groups(groups);
    for(unsigned i=0;i<RACK_LANES;++i){sound_slot[i]=0;user_values[i][0]=observed_values[i][0]=params[lane_param(i)].def;user_values[i][1]=observed_values[i][1]=params[lane_param(i)+1].def;}
    vf_mode(VF_ON_HOLD);vf_shift_walk(1);vf_clicks(1);
    publish();request_input();lights();
}
void vibe_on_event(const vibe_event *e){
    /* Init requests may precede the browser's user gesture. Retry once from
       a real control action if no input buffers have arrived. F6 always retries.
       Never request host services from the audio flow or draw loop. */
    if(e->type==VIBE_EV_BUTTON&&e->id==VB_SHIFT)shift_down=e->down;
    int explicit_input=e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_F6;
    int gesture=((e->type==VIBE_EV_BUTTON||e->type==VIBE_EV_PAD||e->type==VIBE_EV_KEY)&&e->down)||(e->type==VIBE_EV_ENCODER&&e->value!=0)||(e->type==VIBE_EV_TOUCH&&e->id==VIBE_TOUCH_DOWN);
    if(!explicit_input&&gesture&&!input_retried&&(!(__atomic_load_n(&input_word,__ATOMIC_ACQUIRE)&3u)||!(__atomic_load_n(&meters_word,__ATOMIC_ACQUIRE)&255u))){
        input_retried=1;request_input();
    }
    if(e->type==VIBE_EV_TRANSPORT && e->id==VIBE_TRANSPORT_PLAY){
        local_run=e->down!=0;host_inhibit=0;
        if(!local_run){recording=0;held=latched=raw_held=0;}
        enqueue(CMD_CANCEL_PREVIEW,0,0);publish();return;
    }
    /* Dedicated safety/recovery controls must not be hidden by Help or focus. */
    if(explicit_input){input_retried=1;request_input();lights();return;}
    if(e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_STOP){transport(0);publish();lights();return;}
    if(e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_PLAY){if(shift_down&&!vibe_transport()->has)__atomic_store_n(&phase_reset,1,__ATOMIC_RELEASE);transport(1);publish();lights();return;}
    if(e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_REC){record_toggle();publish();lights();return;}
    if(e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_K4){
        vibe_param_set(P_BYPASS,vibe_param_get(P_BYPASS)>0.5f?0:1);publish();lights();return;
    }
    if(e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_HOME){help=!help;return;}
    if(help&&e->type==VIBE_EV_BUTTON&&e->down&&e->id==VB_RETURN){help=0;return;}
    /* Pad release must always reach the live-mask writer, even with help open. */
    if(e->type==VIBE_EV_PAD&&!e->down){pad_action(e->id,0,0);publish();return;}
    if(e->type==VIBE_EV_MIDI && vibe_param_get(P_RAW_MIDI)>0.5f){
        unsigned status=e->midi[0], note=e->midi[1], vel=e->midi[2];
        if((status&15u)==9u && ((status&240u)==0x80u||(status&240u)==0x90u) && note>=36&&note<=51){
            int down=(status&240u)==0x90u&&vel!=0;
            if(!help||!down)pad_action(note-36,down,1);
            publish();lights();return;
        }
        if(status==0xb9u&&(note==120||note==123)){raw_held=0;publish();return;}
    }
    if(e->type==VIBE_EV_PARAM){
        if(e->id==P_RAW_MIDI&&vibe_param_get(P_RAW_MIDI)<0.5f)raw_held=0;
        if(e->id==P_LANE&&page==EDIT)latched=0;
        for(unsigned i=0;i<RACK_LANES;++i){int p=lane_param(i);if(e->id==p||e->id==p+1){
            unsigned j=e->id-p;float v=vibe_param_get(e->id);
            if(v!=observed_values[i][j])remember_sound(i); /* ignore equal-value host echo */
        }}
    }
    if(help&&e->type!=VIBE_EV_PARAM)return;
    int id;
    if(!help&&vf_event(e,&id)!=VF_NO)return;
    unsigned fx=lane();
    if(e->type==VIBE_EV_ENCODER){
        if(e->id==VE_A){
            unsigned next=(unsigned)bound((float)fx+detent(0,e->value),RACK_LANES-1);
            if(next!=fx){if(page==EDIT)latched=0;enqueue(CMD_CANCEL_PREVIEW,0,0);discrete_delta[1]=0;vibe_param_set(P_LANE,(float)next);}
        }else if(e->id==VE_B)choose_sound(fx,detent(1,e->value));
        else if(e->id==VE_DATA)cursor=(int)bound((float)cursor+detent(2,e->value),15);
        else if(e->id==VE_1||e->id==VE_2){
            int p=lane_param(fx)+(e->id==VE_2);
            vibe_param_set(p,bound(vibe_param_get(p)+e->value,100));remember_sound(fx);
        }else if(e->id==VE_3)vibe_param_set(P_MIX,bound(vibe_param_get(P_MIX)+e->value,100));
        else if(e->id==VE_4&&e->value!=0){
            float bpm=40+bound(vibe_param_get(P_TEMPO)+e->value-40,200);
            vibe_param_set(P_AUTO,0);vibe_param_set(P_TEMPO,bpm);
            if(vibe_transport()->has)vibe_transport_ask_tempo(bpm);
        }
    }else if(e->type==VIBE_EV_PAD&&e->down){
        pad_action(e->id,1,0);
    }else if(e->type==VIBE_EV_TOUCH&&e->id==VIBE_TOUCH_DOWN){
        int x=VIBE_TOUCH_X(e),y=VIBE_TOUCH_Y(e);
        if(y>=58&&y<58+14*RACK_LANES&&x>=8&&x<470){
            unsigned next=(unsigned)(y-58)/14;
            if(next!=fx){if(page==EDIT)latched=0;enqueue(CMD_CANCEL_PREVIEW,0,0);discrete_delta[1]=0;}
            vibe_param_set(P_LANE,(float)next);
            if(x>=86&&page==GRID){cursor=(x-86)/24;toggle_cell();}
        }
    }else if(e->type==VIBE_EV_BUTTON&&e->down){
        switch(e->id){
        case VB_F1:case VB_K6:set_page(GRID);break;
        case VB_RETURN:set_page(LIVE);break;
        case VB_F2:set_page(LIVE);break;
        case VB_F3:case VB_DATA_PUSH:case VB_ENTER:
            enqueue(CMD_CANCEL_PREVIEW,0,0);
            if(page==LIVE){latched^=1u<<fx;if(recording&&(latched&(1u<<fx)))enqueue(CMD_TAP,fx,0);}
            else if(page==EDIT)latched=(latched&(1u<<fx))?0:1u<<fx;
            else toggle_cell();break;
        case VB_F4:muted^=1u<<fx;break;
        
        case VB_K1:{uint64_t now=vibe_frames();if(tap_frame&&now>tap_frame){float bpm=60*sr/(float)(now-tap_frame);if(bpm>=40&&bpm<=240){vibe_param_set(P_AUTO,0);vibe_param_set(P_TEMPO,bpm);}}tap_frame=now;break;}
        case VB_K2:vibe_param_set(P_AUTO,vibe_param_get(P_AUTO)>0.5f?0:1);break;
        case VB_K3: {int on=vibe_param_get(P_RAW_MIDI)>0.5f;vibe_param_set(P_RAW_MIDI,on?0:1);if(on)raw_held=0;break;}
        case VB_F5:case VB_K5:set_page(EDIT);break;
        case VB_OCT_DOWN:enqueue(CMD_ROTATE_LEFT,fx,0);break;
        case VB_OCT_UP:enqueue(CMD_ROTATE_RIGHT,fx,0);break;
        
        case VB_LEFT:if(cursor>0)--cursor;break;
        case VB_RIGHT:if(cursor<15)++cursor;break;
        default:break;
        }
    }else if(e->type!=VIBE_EV_PARAM)return;
    publish();lights();
}
static unsigned step_at(double pos){
    if(!(pos>=0.0&&pos<2147483647.0))return 0;
    return (unsigned)pos&15u;
}
void vibe_on_audio(const float *in,float *l,float *r,int frames){
    uint32_t words[RACK_LANES];
    for(unsigned i=0;i<RACK_LANES;++i)words[i]=__atomic_load_n(&lane_words[i],__ATOMIC_ACQUIRE);
    uint32_t g=__atomic_load_n(&global_word,__ATOMIC_ACQUIRE);
    unsigned live=__atomic_load_n(&live_word,__ATOMIC_ACQUIRE);
    unsigned muted_now=__atomic_load_n(&mute_word,__ATOMIC_ACQUIRE);
    unsigned mix=(g&(1u<<24))?0:g&255u;
    const vibe_transport_info *t=vibe_transport();
    int host=t->has&&t->bpm>0&&t->bpm<=999;
    unsigned running=host?(t->playing&&!(g&(1u<<22))):((g>>20)&1u);
    unsigned record=running&&((g>>21)&1u);
    unsigned resync=__atomic_exchange_n(&phase_reset,0,__ATOMIC_ACQ_REL);
    if(!running||(!previous_run&&!host)||(resync&&!host))local_step=0;
    if(!running||host)phase_follow=0;
    previous_run=running;
    double rate=(sr>0&&sr<400000)?sr:48000;
    const float *in2=vibe_input(1);
    __atomic_store_n(&input_word,4u|(in?1u:0)|(in2?2u:0),__ATOMIC_RELEASE);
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
    if(resync&&!host){phase_follow=phase_ok;if(phase_ok)position=beat_phase<0.5f?4*beat_phase:12+4*beat_phase;}
    if(!auto_on)phase_follow=0;
    if(running&&phase_follow&&phase_ok){
        float local=(float)(position/4);local-=(unsigned)local;
        float error=beat_phase-local;if(error>0.5f)error-=1;if(error< -0.5f)error+=1;
        if(error<0.2f&&error> -0.2f){float trim=error*0.15f;if(trim>0.025f)trim=0.025f;if(trim< -0.025f)trim=-0.025f;increment*=1+trim;}
    }
    unsigned step=step_at(position);
    uint32_t rd=__atomic_load_n(&edit_read,__ATOMIC_RELAXED), wr=__atomic_load_n(&edit_write,__ATOMIC_ACQUIRE);
    for(;rd!=wr;++rd){edit_command cmd=edits[rd%EDIT_QUEUE];
        if(cmd.kind==CMD_TOGGLE)pattern[cmd.lane]^=(uint16_t)(1u<<cmd.step);
        else if(cmd.kind==CMD_TAP&&record)pattern[cmd.lane]|=(uint16_t)(1u<<step);
        else if(cmd.kind==CMD_ROTATE_LEFT){uint16_t bits=pattern[cmd.lane];pattern[cmd.lane]=(uint16_t)((bits>>1)|(bits<<15));}
        else if(cmd.kind==CMD_ROTATE_RIGHT){uint16_t bits=pattern[cmd.lane];pattern[cmd.lane]=(uint16_t)((bits<<1)|(bits>>15));}
        else if(cmd.kind==CMD_PREVIEW){preview_mask=1u<<cmd.lane;preview_frames=(unsigned)(rate*1.5);}
        else if(cmd.kind==CMD_CANCEL_PREVIEW){preview_mask=preview_frames=0;}
    }
    __atomic_store_n(&edit_read,rd,__ATOMIC_RELEASE);
    float pin=0,pout=0;unsigned active_mask=0;
    for(int off=0;off<frames;){
        unsigned n=(unsigned)(frames-off);
        if(n>PD_BLOCK)n=PD_BLOCK;
        step=step_at(position);
        if(running){
            unsigned k=1;
            while(k<n&&step_at(position+increment*k)==step)++k;
            n=k;
        }
        if(preview_frames&&n>preview_frames)n=preview_frames;
        unsigned mask=live|(preview_frames?preview_mask:0);
        if(record)for(unsigned i=0;i<RACK_LANES;++i)if(live&(1u<<i))pattern[i]|=(uint16_t)(1u<<step);
        if(running)for(unsigned i=0;i<RACK_LANES;++i)if(!(muted_now&(1u<<i))&&(pattern[i]&(1u<<step)))mask|=1u<<i;
        active_mask=mask;
        if(preview_frames){preview_frames-=n;if(!preview_frames)preview_mask=0;}
        float scratch[PD_BLOCK];
        rack_process(&rack,words,mask,mix,(float)bpm,in?in+off:0,l+off,scratch,n);
        rack_process(&rack_right,words,mask,mix,(float)bpm,in2?in2+off:in?in+off:0,r+off,scratch,n);
        if(!in2)for(unsigned j=0;j<n;++j)r[off+j]=l[off+j];
        for(unsigned j=0;j<n;++j){float a=in?in[off+j]:0,b=l[off+j];a=a<0?-a:a;b=b<0?-b:b;if(in2){float v=in2[off+j];if(v<0)v=-v;if(v>a)a=v;}float rv=r[off+j];if(rv<0)rv=-rv;if(rv>b)b=rv;if(a>pin)pin=a;if(b>pout)pout=b;}
        if(running)position+=increment*n;
        off+=(int)n;
    }
    if(!host&&running){local_step=position;while(local_step>=16)local_step-=16;}
    __atomic_store_n(&activity_word,mix?active_mask:0,__ATOMIC_RELEASE);
    for(unsigned i=0;i<RACK_LANES;++i)__atomic_store_n(&pattern_view[i],pattern[i],__ATOMIC_RELEASE);
    float decay=1.0f-(float)frames/(float)(rate*0.25);if(decay<0)decay=0;
    meter_in=pin>meter_in*decay?pin:meter_in*decay;meter_out=pout>meter_out*decay?pout:meter_out*decay;
    unsigned mi=(unsigned)(bound(meter_in,1)*255),mo=(unsigned)(bound(meter_out,1)*255);
    __atomic_store_n(&meters_word,mi|(mo<<8),__ATOMIC_RELEASE);
    __atomic_store_n(&visual_word,step|(running?16u:0)|(host?32u:0)|(phase_follow&&phase_ok?64u:0),__ATOMIC_RELEASE);
}
static void dial(int x,int y,int enc,const char *label,const char *value,float norm,uint32_t color){
    vg_rect(x,y,108,66,0x202830);
    vg_text(label,x+5,y+4,VG_SMALL,0xc0c9d1,0);
    vg_circle(x+22,y+40,15,0x39464e);
    float phase=0.375f+0.75f*norm;
    vg_line(x+22,y+40,x+22+10*vd_sin(phase+0.25f),y+40+10*vd_sin(phase),2,color);
    vg_text(value,x+43,y+30,VG_MED,0xf2f2f2,0);
    vibe_led_ring(enc,norm,0);vibe_link_encoder(enc,label,value);vf_encoder(enc,x,y,108,66);
}
void vibe_on_draw(uint16_t *fb){
    (void)fb;
    if(help){vg_controls("POCKET FX",help_rows,sizeof help_rows/sizeof help_rows[0]/2);return;}
    unsigned fx=lane(),v=__atomic_load_n(&visual_word,__ATOMIC_ACQUIRE),playhead=v&15;
    uint32_t color=colors[fx];unsigned active=__atomic_load_n(&activity_word,__ATOMIC_ACQUIRE);
    vg_clear(0x14191e);vg_rect(0,0,480,3,color);
    vg_text("POCKET FX",10,8,VG_BIG,0xf2f2f2,0);
    vg_text(page==GRID?"PATTERN":page==LIVE?"LIVE":"FX EDIT",160,7,VG_MED,color,0);
    vibe_link_page(page==GRID?"PATTERN":page==LIVE?"LIVE":"FX EDIT");
    unsigned tv=__atomic_load_n(&tempo_view,__ATOMIC_ACQUIRE),tm=tv>>16;
    float effective=(float)(tv&65535u)/10;
    char bpmstr[16];vg_ftoa(effective,1,bpmstr);
    vg_text(bpmstr,150,25,VG_MED,0xf2f2f2,0);
    vg_text(tm==5?"HOST":tm==4?"HOLD":tm==3?"FALLBACK":tm==2?"PRIMARY":tm==1?"SEARCH":"MAN",210,25,VG_SMALL,tm==2||tm==3?0x68c8b7:0x9caab5,0);
    vg_text(!ready?"DRY ONLY":(v&32)?"HOST":(v&64)?"SYNC":(v&16)?"RUN":"STOP",395,12,VG_MED,0xb9c9d2,0);
    vg_text(sound_names[sound_slot[fx]],10,34,VG_SMALL,color,0);
    vg_text(labels[fx],55,34,VG_SMALL,color,0);
    vg_text(vibe_param_get(P_BYPASS)>0.5f?"BYPASS":active?"FX ON":"DRY",395,44,VG_SMALL,active?0x68c8b7:0x9caab5,0);
    vg_text(input_caption(),395,28,VG_SMALL,(__atomic_load_n(&input_word,__ATOMIC_ACQUIRE)&3u)?0x68c8b7:0xe6a45e,0);
    unsigned meters=__atomic_load_n(&meters_word,__ATOMIC_ACQUIRE);
    vg_text("IN",276,7,VG_SMALL,0x9caab5,0);vg_text("OUT",276,22,VG_SMALL,0x9caab5,0);
    vg_rect(304,10,66,7,0x29343e);vg_rect(304,25,66,7,0x29343e);
    vg_rect(304,10,(int)(66*(meters&255u)/255),7,0x68c8b7);vg_rect(304,25,(int)(66*((meters>>8)&255u)/255),7,0xe6a45e);
    if(recording){vg_circle(150,16,4,0xf36b72);}
    if(vibe_param_get(P_RAW_MIDI)>0.5f)vg_text("MIDI",10,44,VG_SMALL,0x88aaff,0);
    for(unsigned beat=0;beat<4;++beat){
        char b[8];vg_text(vg_itoa((int)beat+1,b),87+(int)beat*96,44,VG_SMALL,0x9caab5,0);
    }
    for(unsigned i=0;i<RACK_LANES;++i){
        int y=58+(int)i*14;
        vg_rect(8,y,464,13,i==fx?0x28343d:0x1b242c);
        vg_rect(8,y,3,13,(muted&(1u<<i))?0x555555:colors[i]);
        vg_text(labels[i],16,y,VG_SMALL,i==fx?0xf2f2f2:0xbac6ce,0);
        for(unsigned s=0;s<16;++s){
            int x=86+(int)s*24;
            uint32_t fill=(pattern_at(i)&(1u<<s))?((muted&(1u<<i))?0x56606a:colors[i]):(s%4==0?0x35434d:0x29343e);
            vg_rect(x,y+2,20,10,fill);
            if(i==fx&&s==(unsigned)cursor&&page!=LIVE){
                vg_rect(x,y,20,1,0xffffff);vg_rect(x,y+12,20,1,0xffffff);
            }
            if((v&16)&&s==playhead)vg_rect(x+8,y+2,4,10,0xffffff);
        }
        if(active&(1u<<i))vg_rect(77,y+1,5,11,colors[i]);
    }
    vf_begin();
    char a[16],b[16],c[16],d[16];
    float mix=vibe_param_get(P_MIX);
    int p=lane_param(fx);
    float av=vibe_param_get(p),bv=vibe_param_get(p+1);
    dial(9,210,VE_1,short_a[fx],vg_ftoa(av,0,a),bound(av,100)/100,color);
    dial(126,210,VE_2,short_b[fx],vg_ftoa(bv,0,b),bound(bv,100)/100,color);
    dial(243,210,VE_3,vibe_param_get(P_BYPASS)>0.5f?"BYPASSED":"Master wet",vg_ftoa(mix,0,c),bound(mix,100)/100,color);
    dial(360,210,VE_4,"BPM",vg_ftoa(effective,1,d),bound(effective-40,200)/200,color);
    vibe_led_ring(VE_A,(float)fx/(RACK_LANES-1),0);
    vibe_led_ring(VE_B,(float)sound_slot[fx]/3,0);
    vibe_led_ring(VE_DATA,(float)cursor/15,0);
    vibe_link_encoder(VE_A,"Lane",labels[fx]);vibe_link_encoder(VE_B,"Sound",sound_names[sound_slot[fx]]);
    char stepstr[12];vibe_link_encoder(VE_DATA,"Step",vg_itoa(cursor+1,stepstr));
    const char *soft[6]={"GRID","LIVE",action_caption(),(muted&(1u<<fx))?"UNMUTE":"MUTE","EDIT","INPUT"};
    for(int i=0;i<6;++i){
        int x=i*80;int active=(i==0&&page==GRID)||(i==1&&page==LIVE)||(i==4&&page==EDIT)||(i==3&&(muted&(1u<<fx)));
        vg_rect(x+1,282,78,37,active?color:0x29343e);
        vg_text(soft[i],x+8,293,VG_SMALL,active?0x14191e:0xf2f2f2,0);
        vf_key(VB_F1+i,x+1,282,78,37);
    }
    vf_end(color);lights();
}
