#include "drally.h"
#include "watcom106.h"
#include "sound_internal.h"





const __WORD__ s3m_period_table[16] = {
    0x1ed7, 0x1f05, 0x1f31, 0x1f6e, 0x1fab, 0x1fe9, 0x2028, 0x2058,
    0x20ab, 0x20dd, 0x210f, 0x2151, 0x2185, 0x21cb, 0x2213, 0x2235
};

const short vibrato_period_table[64] = {
    0x00, 0x18, 0x31, 0x4a, 0x61, 0x78, 0x8d, 0xa1,
    0xb4, 0xc5, 0xd4, 0xe0, 0xeb, 0xf4, 0xfa, 0xfd,
    0xff, 0xfd, 0xfa, 0xf4, 0xeb, 0xe0, 0xd4, 0xc5,
    0xb4, 0xa1, 0x8d, 0x78, 0x61, 0x4a, 0x31, 0x18,
    0x0000, 0xffe8, 0xffcf, 0xffb6, 0xff9f, 0xff88, 0xff73, 0xff5f,
    0xff4c, 0xff3b, 0xff2c, 0xff20, 0xff15, 0xff0c, 0xff06, 0xff03,
    0xff01, 0xff03, 0xff06, 0xff0c, 0xff15, 0xff20, 0xff2c, 0xff3b,
    0xff4c, 0xff5f, 0xff73, 0xff88, 0xff9f, 0xffb6, 0xffcf, 0xffe8
};


int     tmp_vol;
int     tmp_chn;
#define PACKED_WHAT	pack_what.val
what_t    pack_what;

static void misc_effects(__BYTE__ effect_id){

    switch(effect_id){
    case 2: /* S2x

        Set finetune.
    */
        s3m_porta_target = s3m_period_table[Unpacked.cmd_info&0xf];
        Unpacked.cmd = 0;
        break;
    case 3: /* S3x

        Set vibrato waveform.
    */
        s3m_ch_effect_arg[tmp_chn] = (s3m_ch_effect_arg[tmp_chn]&0xfc)|(Unpacked.cmd_info&3);
        Unpacked.cmd = 0;
        break;
    case 4: /* S4x

        Set tremolo waveform.
    */
        s3m_ch_effect_arg[tmp_chn] = (s3m_ch_effect_arg[tmp_chn]&0xf3)|(4*Unpacked.cmd_info&3);
        Unpacked.cmd = 0;
        break;
    case 8: /* S8x

        Set panning position. Scream Tracker 3 supports this only on the Gravis Ultrasound.
    */
        ch_balance[tmp_chn] = (Unpacked.cmd_info&0xf)<<0xc;
        Unpacked.cmd = 0;
        break;
    case 0xb:   /* SBx

        Loop pattern.
        Unlike other trackers, the loopback info (i.e. the loopback point and counter) is global and not per channel.
    */
        if((Unpacked.cmd_info&0xf) == 0){
            if(s3m_break_row){
                if(!--s3m_jump_order){
                    s3m_break_row = 0;
                }
                else {
                    s3m_row = s3m_jump_row;
                    s3m_do_tick = 1;
                    s3m_pattern_break = 1;
                }
            }
            else {
                s3m_jump_row = S3M_Position.Row;
            }
        }
        Unpacked.cmd = 0;
        break;
    case 0xc:   /* SCx

        Note cut after x ticks.
    */
        s3m_ch_retrig[tmp_chn] = Unpacked.cmd_info&0xf;
        break;
    case 0xd:   /* SDx
        
        Note delay for x ticks.
    */
        break;
    case 0xe:   /* SEx

        Pattern delay for x rows.
    */
        s3m_speed_mult = (Unpacked.cmd_info&0xf)+1;
        break;
    default:
        Unpacked.cmd = 0;
        break;
    }
}

#define GETSIGN_W(v) (!!((v)&0x8000))

// Hxy/Uxy vibrato: the period offset of this tick (tmp_vol), for the waveform.
static void s3m_vibrato_delta(__BYTE__ waveform){
    

    tmp_vol = 4*(s3m_ch_effect_mem[tmp_chn]&0xf);

    switch(waveform){
    case 0:
        tmp_vol *= vibrato_period_table[s3m_ch_flags[tmp_chn]];
        tmp_vol++;
        tmp_vol >>= 9;
        break;
    case 1:
        tmp_vol *= (int)(0x20-s3m_ch_flags[tmp_chn]);
        tmp_vol >>= 4;
        break;
    case 2:
		tmp_vol *= GETSIGN_W(vibrato_period_table[s3m_ch_flags[tmp_chn]]);
        break;
    case 3:
        tmp_vol *= rand_watcom106()-0x4000;
        tmp_vol >>= 0xe;
        break;
    default:
        break;
    }
}

// Rxy tremolo: the volume offset of this tick (tmp_vol), for the waveform.
static void s3m_tremolo_delta(__BYTE__ waveform){

    tmp_vol = s3m_ch_effect_mem[tmp_chn]&0xf;

    switch(waveform){
    case 0:
        tmp_vol *= vibrato_period_table[s3m_ch_flags[tmp_chn]];
        tmp_vol >>= 8;
        break;
    case 1:
        tmp_vol *= (int)(0x20-s3m_ch_flags[tmp_chn]);
        tmp_vol >>= 6;
        break;
    case 2:
        tmp_vol *= GETSIGN_W(vibrato_period_table[s3m_ch_flags[tmp_chn]]);
        break;
    case 3:
        tmp_vol *= rand_watcom106()-0x4000;
        tmp_vol >>= 0xd;
        break;
    default:
        break;
    }
}

// Qxy retrig (+volume slide): the volume change x on each retrigger.
static void s3m_retrig_volume(__BYTE__ mode){

    switch(mode){
    case 0:
        if(s3m_ch_volume[tmp_chn] < 1){
            s3m_ch_volume[tmp_chn] = 0;
        }
        else {
            s3m_ch_volume[tmp_chn]--;
        }
        break;
    case 1:
        if(s3m_ch_volume[tmp_chn] < 2){
            s3m_ch_volume[tmp_chn] = 0;
        }
        else {
            s3m_ch_volume[tmp_chn] -= 2;
        }
        break;
    case 2:
        if(s3m_ch_volume[tmp_chn] < 4){
            s3m_ch_volume[tmp_chn] = 0;
        }
        else {
            s3m_ch_volume[tmp_chn] -= 4;
        }
        break;
    case 3:
        if(s3m_ch_volume[tmp_chn] < 8){
            s3m_ch_volume[tmp_chn] = 0;
        }
        else {
            s3m_ch_volume[tmp_chn] -= 8;
        }
        break;
    case 4:
        if(s3m_ch_volume[tmp_chn] < 0x10){
            s3m_ch_volume[tmp_chn] = 0;
        }
        else {
            s3m_ch_volume[tmp_chn] -= 0x10;
        }
        break;
    case 5:
        s3m_ch_volume[tmp_chn] = 2*s3m_ch_volume[tmp_chn]/3;
        break;
    case 6:
        s3m_ch_volume[tmp_chn] = s3m_ch_volume[tmp_chn]/2;
        break;
    case 7: break;
    case 8:
        s3m_ch_volume[tmp_chn]++;
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    case 9:
        s3m_ch_volume[tmp_chn] += 2;
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    case 0xa:
        s3m_ch_volume[tmp_chn] += 4;
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    case 0xb:
        s3m_ch_volume[tmp_chn] += 8;
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    case 0xc:
        s3m_ch_volume[tmp_chn] += 0x10;
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    case 0xd:
        s3m_ch_volume[tmp_chn] = 3*s3m_ch_volume[tmp_chn]/2;
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    case 0xe:
        s3m_ch_volume[tmp_chn] = 2*s3m_ch_volume[tmp_chn];
        if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        break;
    default:
        break;
    }
}

// The effects that act on their row (tick 0): effect = command-1 (A..).
void s3m_effect_row(__BYTE__ effect){

    /*
        Effects marked with a % use the latest nonzero effect parameter to show up.
        Effects with a * have their own memory.
    */

    switch(effect){
    case 0: /* Axx

        Set speed. If the parameter is 0, the effect is ignored.
    */
        Music.speed = Unpacked.cmd_info;
        s3m_TickDuration_s = 2.5/Music.tempo;
        Unpacked.cmd = 0;
        break;
    case 1: /* Bxx
        
        Order jump.
    */
        S3M_Position.Order = Unpacked.cmd_info;
        s3m_do_tick = 1;
        Unpacked.cmd = 0;
        break;
    case 2: /* Cxy

        Jump to row x*10 + y. The value provided is in decimal.
        If the row number specified is 64 or higher, the effect is ignored.
    */
        s3m_do_tick = 1;
        //if((Unpacked.cmd_info&0xf) > 9) Unpacked.cmd_info += 6;
        s3m_row = 10*(Unpacked.cmd_info>>4)+(Unpacked.cmd_info&0xf);
        if(s3m_row > 0x3f) s3m_row = 0x3f;
        Unpacked.cmd = 0;
        break;
    case 3: /* Dxy (%)

        Volume slide.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        if((Unpacked.cmd_info&0xf) == 0xf){
            s3m_ch_volume[tmp_chn] = s3m_ch_volume[tmp_chn]+(Unpacked.cmd_info>>4);
            if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
        }
        if((Unpacked.cmd_info&0xf0) == 0xf0){
            s3m_ch_volume[tmp_chn] = s3m_ch_volume[tmp_chn]-(Unpacked.cmd_info&0xf);
            if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0;
        }
        break;
    case 4: /* Exx (%)

        Slide down.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        if(Unpacked.cmd_info >= 0xe0){
            if(s3m_ch_period[tmp_chn] > (0x7dff-4*(Unpacked.cmd_info&0xf))){
                ch_sample_id[tmp_chn] = 0xffff;
            }
            else {
                if((Unpacked.cmd_info&0xf0) == 0xf0){
                    s3m_ch_period[tmp_chn] += 4*(Unpacked.cmd_info&0xf);
                    ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
                }
                if((Unpacked.cmd_info&0xf0) == 0xe0){
                    s3m_ch_period[tmp_chn] += (Unpacked.cmd_info&0xf);
                    ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
                }
            }
            Unpacked.cmd_cmd = 0;
        }
        break;
    case 5: /* Fxx (%)

        Slide up.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        if(Unpacked.cmd_info >= 0xe0){
            if(s3m_ch_period[tmp_chn] < (4*(Unpacked.cmd_info&0xf)+0x200)){
                ch_sample_id[tmp_chn] = 0xffff;
            }
            else {
                if((Unpacked.cmd_info&0xf0) == 0xf0){
                    s3m_ch_period[tmp_chn] -= 4*(Unpacked.cmd_info&0xf);
                    ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
                }
                if((Unpacked.cmd_info&0xf0) == 0xe0){
                    s3m_ch_period[tmp_chn] -= Unpacked.cmd_info&0xf;
                    ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
                }
            }
            Unpacked.cmd_cmd = 0;
        }
        break;
    case 6: /* Gxx (*)

        Slide to note.
    */
        break;
    case 7: /* Hxy (*)

        Vibrato. This effect shares memory with Uxy.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        s3m_ch_effect_mem[tmp_chn] = Unpacked.cmd_info;
        break;
    case 8: /* Ixy (%)

        Tremor.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        break;
    case 9: /* Jxy (%)

        Arpeggio. TODO: this effect is weird.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        if((Unpacked.note == 0xff)||(Unpacked.note == 0)) Unpacked.note = s3m_ch_tremor[tmp_chn];
        s3m_ch_retrig[tmp_chn] = 0;
        s3m_ch_tremor[tmp_chn] = Unpacked.note;
        Unpacked.note = (Unpacked.cmd_info>>4)+Unpacked.note_note;
        if(Unpacked.note >= 0xc) Unpacked.note += 4;
        s3m_ch_packed_vol[tmp_chn] = 0x100*(Unpacked.note+(s3m_ch_tremor[tmp_chn]&0xf0));
        Unpacked.note = (s3m_ch_tremor[tmp_chn]&0xf)+(Unpacked.cmd_info&0xf);
        if(Unpacked.note >= 0xc) Unpacked.note += 4;
        Unpacked.note += s3m_ch_tremor[tmp_chn]&0xf0;
        s3m_ch_packed_vol[tmp_chn] += Unpacked.note;
        break;
    case 0xa:   /* Kxy (%)

        H00 + Dxy.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        break;
    case 0xb:   /* Lxy (%)

        G00 + Dxy.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        break;
    case 0xe:   /* Oxx (*)

        Set sample offset.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        ch_sample_offset[tmp_chn] = 0x100*Unpacked.cmd_info;
        ch_sample_id[tmp_chn] = s3m_ch_instrument[tmp_chn];
        Unpacked.cmd = 0;
        break;
    case 0x10:  /* Qxy (%)

        Retrigger note every y ticks with volume modifier x.
        If the retrig value 'y' is 0, the effect is ignored.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        break;
    case 0x11:  /* Rxy (%)

        Tremolo. x*4 is speed, y*4 is depth. This effect is screwy, but not as screwy as previously documented.
    */
        if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];
        s3m_ch_effect_mem[tmp_chn] = Unpacked.cmd_info;
        break;
    case 0x12:  /* Sxy (%)

        Miscellaneous effects.
    */
        misc_effects(Unpacked.cmd_info>>4);
        break;
    case 0x13:  /* Txx

        Set tempo. If the parameter is less than 33, the effect is ignored.
    */
        if(Unpacked.cmd_info != 0){
            Music.tempo = Unpacked.cmd_info;
            s3m_TickDuration_s = 2.5/Music.tempo;
        }
        Unpacked.cmd = 0;
        break;
    case 0x14:  /* Uxy (*)

        Fine vibrato. This effect shares memory with Hxy.
    */
        Unpacked.cmd = 0;
        break;
    case 0x15:  /* Vxx
        
        Set global volume.
    */
        Music.global_volume = Unpacked.cmd_info;
        Unpacked.cmd = 0;
        break;
    default:
        Unpacked.cmd = 0;
        break;
    }
}

// The effects that act on every tick: effect = command-4 (D..).
void s3m_effect_tick(__BYTE__ effect){

    switch(effect){
    case 0:
        if((Unpacked.cmd_info&0xf) == 0){
            if(Music.speed != s3m_tick){
                s3m_ch_volume[tmp_chn] = (Unpacked.cmd_info>>4)+s3m_ch_volume[tmp_chn];
                if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
            }
        }
        if((Unpacked.cmd_info&0xf0) == 0){
            if(Music.speed != s3m_tick){
                if(s3m_ch_volume[tmp_chn] < (Unpacked.cmd_info&0xf)){
                    s3m_ch_volume[tmp_chn] = 0;
                }
                else {
                    s3m_ch_volume[tmp_chn] -= Unpacked.cmd_info&0xf;
                }
            }
        }
        ch_volume[tmp_chn] = 0x10*Music.global_volume*s3m_ch_volume[tmp_chn];
        break;
    case 1:
        if(Unpacked.cmd_info < 0xe0){
            if(s3m_ch_period[tmp_chn] > (0x7dff-4*Unpacked.cmd_info)){
                ch_sample_id[tmp_chn] = 0xffff;
            }
            else {
                s3m_ch_period[tmp_chn] += 4*Unpacked.cmd_info;
                ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
            }
        }
        break;
    case 2:
        if(Unpacked.cmd_info < 0xe0){
            if(s3m_ch_period[tmp_chn] < (4* Unpacked.cmd_info+0x200)){
                ch_sample_id[tmp_chn] = 0xffff;
            }
            else {
                s3m_ch_period[tmp_chn] -= 4* Unpacked.cmd_info;
                ch_note_freq[tmp_chn] = s3m_note_frequency( s3m_ch_period[tmp_chn]);
            }
        }
        break;
    case 3:
        if(s3m_ch_porta_period[tmp_chn] != s3m_ch_period[tmp_chn]){
            s3m_ch_porta_mem[tmp_chn] = Unpacked.cmd_info;
            if(s3m_ch_porta_period[tmp_chn] <= s3m_ch_period[tmp_chn]){
                if(4*Unpacked.cmd_info > s3m_ch_period[tmp_chn]){
                    s3m_ch_period[tmp_chn] = 0;
                }
                else {
                    s3m_ch_period[tmp_chn] -= 4*Unpacked.cmd_info;
                }
                if(s3m_ch_period[tmp_chn] < s3m_ch_porta_period[tmp_chn]) s3m_ch_period[tmp_chn] = s3m_ch_porta_period[tmp_chn];
            }
            else {
                s3m_ch_period[tmp_chn] += 4*Unpacked.cmd_info;
                if(s3m_ch_period[tmp_chn] > s3m_ch_porta_period[tmp_chn]) s3m_ch_period[tmp_chn] = s3m_ch_porta_period[tmp_chn];
            }
            ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
        }
        break;
    case 4:
        s3m_vibrato_delta(s3m_ch_effect_arg[tmp_chn]&3);
        if(s3m_tick != Music.speed){
            s3m_ch_flags[tmp_chn] += (s3m_ch_effect_mem[tmp_chn]>>4);
            if(s3m_ch_flags[tmp_chn] >= 0x40) s3m_ch_flags[tmp_chn] -= 0x40;
        }
        ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]+tmp_vol);
        break;
    case 5:
        if(s3m_ch_vib_pos[tmp_chn] >= ((Unpacked.cmd_info>>4)+1)){
            if(s3m_ch_trem_pos[tmp_chn] < ((Unpacked.cmd_info>>4)+1)){
                ch_volume[tmp_chn] = 0;
                s3m_ch_trem_pos[tmp_chn]++;
                if(s3m_ch_trem_pos[tmp_chn] >= ((Unpacked.cmd_info>>4)+1)){
                    s3m_ch_vib_pos[tmp_chn] = 0;
                    s3m_ch_trem_pos[tmp_chn] = 0;
                }
            }
        }
        else {
            s3m_ch_vib_pos[tmp_chn]++;
            ch_volume[tmp_chn] = 0x10*Music.global_volume*s3m_ch_volume[tmp_chn];
        }
        break;
    case 6:
        if(s3m_ch_retrig[tmp_chn] == 0){
            Unpacked.note = s3m_ch_tremor[tmp_chn];
            s3m_ch_retrig[tmp_chn] = 1;
        }
        else if(s3m_ch_retrig[tmp_chn] == 1){
            Unpacked.note = s3m_ch_packed_vol[tmp_chn]>>8;
            s3m_ch_retrig[tmp_chn] = 2;
        }
        else if(s3m_ch_retrig[tmp_chn] == 2){
            Unpacked.note = s3m_ch_packed_vol[tmp_chn]&0xff;
            s3m_ch_retrig[tmp_chn] = 0;
        }
        ch_note_freq[tmp_chn] = s3m_note_frequency((0x10*st3_periods[Unpacked.note_note])>>Unpacked.note_octave);
        break;
    case 7:
        s3m_vibrato_delta(s3m_ch_effect_arg[tmp_chn]&3);
        if(Music.speed != s3m_tick){
            s3m_ch_flags[tmp_chn] += s3m_ch_effect_mem[tmp_chn]>>4;
            if(s3m_ch_flags[tmp_chn] >= 0x40) s3m_ch_flags[tmp_chn] -= 0x40;
        }
        ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]+tmp_vol);
        if(Unpacked.cmd_info != 0){
            if((Unpacked.cmd_info&0xf) == 0){
                if(s3m_tick != Music.speed){
                    s3m_ch_volume[tmp_chn] += (Unpacked.cmd_info>>4);
                    if(s3m_tick > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
                }
            }
            if((Unpacked.cmd_info&0xf0) == 0){
                if(Music.speed != s3m_tick){
                    s3m_ch_volume[tmp_chn] -= Unpacked.cmd_info&0xf;
                    if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0;
                }
            }
        }
        ch_volume[tmp_chn] = 0x10*Music.global_volume*s3m_ch_volume[tmp_chn];
        break;
    case 8:
        if(s3m_ch_porta_period[tmp_chn] != s3m_ch_period[tmp_chn]){
            if(s3m_ch_porta_period[tmp_chn] <= s3m_ch_period[tmp_chn]){
                if((4*s3m_ch_porta_mem[tmp_chn]) > s3m_ch_period[tmp_chn]){
                    s3m_ch_period[tmp_chn] = 0;
                }
                else {
                    s3m_ch_period[tmp_chn] -= 4*s3m_ch_porta_mem[tmp_chn];
                }
                if(s3m_ch_period[tmp_chn] < s3m_ch_porta_period[tmp_chn]) s3m_ch_period[tmp_chn] = s3m_ch_porta_period[tmp_chn];
            }
            else {
                s3m_ch_period[tmp_chn] += 4*s3m_ch_porta_mem[tmp_chn];
                if(s3m_ch_period[tmp_chn] > s3m_ch_porta_period[tmp_chn]){
                    s3m_ch_period[tmp_chn] = s3m_ch_porta_period[tmp_chn];
                }
            }
           ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
        }
        if(Unpacked.cmd_info != 0){
            if((Unpacked.cmd_info&0xf) == 0){
                if(s3m_tick != Music.speed){
                    s3m_ch_volume[tmp_chn] += Unpacked.cmd_info>>4;
                    if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0x40;
                }
            }
            if((Unpacked.cmd_info&0xf0) == 0){
                if(Music.speed != s3m_tick){
                    s3m_ch_volume[tmp_chn] -= Unpacked.cmd_info&0xf;
                    if(s3m_ch_volume[tmp_chn] > 0x40) s3m_ch_volume[tmp_chn] = 0;
                }
            }
        }
        ch_volume[tmp_chn] = 0x10*Music.global_volume*s3m_ch_volume[tmp_chn];
        break;
    case 9:
    case 0xa:
    case 0xb:
    case 0xc: break;
    case 0xd:
        if(((Music.speed*s3m_speed_mult-s3m_tick)%(Unpacked.cmd_info&0xf)) == 0){
            if((Music.speed*s3m_speed_mult) != s3m_tick){
                ch_sample_id[tmp_chn] = s3m_ch_instrument[tmp_chn];
                s3m_retrig_volume((Unpacked.cmd_info>>4)-1);
                ch_volume[tmp_chn] = 0x10* Music.global_volume*s3m_ch_volume[tmp_chn];
            }
        }
        break;
    case 0xe:
        s3m_tremolo_delta((s3m_ch_effect_arg[tmp_chn]&0xc)>>2);
        if(Music.speed != s3m_tick){
            s3m_ch_flags[tmp_chn] = (s3m_ch_effect_mem[tmp_chn]>>4)+s3m_ch_flags[tmp_chn];
            s3m_ch_flags[tmp_chn] = ((s3m_ch_effect_mem[tmp_chn]>>4)+s3m_ch_flags[tmp_chn])&0x3f;
        }
        tmp_vol += s3m_ch_volume[tmp_chn];
        if(tmp_vol < 0) tmp_vol = 0;
        if(tmp_vol > 0x40) tmp_vol = 0x40;
        ch_volume[tmp_chn] = 0x10*Music.global_volume*tmp_vol;
        break;
    case 0xf:
        if((Unpacked.cmd_info>>4) == 0xc){
            if(s3m_ch_retrig[tmp_chn] == 0){
                cmd_cmd_mem[tmp_chn] = 0;
                cmd_info_mem[tmp_chn] = 0;
                ch_sample_id[tmp_chn] = 0xffff;
            }
            else {
                s3m_ch_retrig[tmp_chn]--;
            }
        }
        else if((Unpacked.cmd_info>>4) == 0xd){
            if(s3m_ch_retrig[tmp_chn] == 0){
                PACKED_WHAT = s3m_ch_packed_vol[tmp_chn]>>8;
                Unpacked.volume = s3m_ch_packed_vol[tmp_chn]&0xff;
                Unpacked.note = s3m_ch_packed_note[tmp_chn]>>8;
                Unpacked.instrument = s3m_ch_packed_note[tmp_chn]&0xff;
                if((PACKED_WHAT&0x20) != 0){
                    if(Unpacked.instrument){
                        s3m_ch_instrument[tmp_chn] = Unpacked.instrument;
                        s3m_ch_volume[tmp_chn] = Music.volume[Unpacked.instrument];
                    }
                    else {
                        Unpacked.instrument = (__BYTE__)s3m_ch_instrument[tmp_chn];
                        if(Unpacked.instrument){
                            if(Unpacked.note == 0xff){
                                s3m_ch_volume[tmp_chn] = Music.volume[Unpacked.instrument];
                            }
                            else {
                                if(Unpacked.note == 0){
                                    s3m_ch_instrument[tmp_chn] = Unpacked.instrument;
                                    s3m_ch_volume[tmp_chn] = Music.volume[Unpacked.instrument];
                                }
                            }
                        }
                        else {
                            Unpacked.note = 0;
                        }
                    }
                    ch_sample_id[tmp_chn] = Unpacked.instrument;
                    if((Unpacked.note != 0xff)&&(Unpacked.note != 0)){

                        s3m_ch_period[tmp_chn] = (0x10*st3_periods[Unpacked.note_note])>>Unpacked.note_octave;
                    }
                }
                if((PACKED_WHAT&0x40) != 0) s3m_ch_volume[tmp_chn] = Unpacked.volume;
                ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
                ch_volume[tmp_chn] = 0x10*Music.global_volume*s3m_ch_volume[tmp_chn];
                cmd_cmd_mem[tmp_chn] = 0;
                cmd_info_mem[tmp_chn] = 0;
            }
            else {
                s3m_ch_retrig[tmp_chn]--;
            }
        }
        break;
    case 0x10: break;
    case 0x11:
        s3m_vibrato_delta(s3m_ch_effect_arg[tmp_chn]&3);
        if(Music.speed != s3m_tick){

            s3m_ch_flags[tmp_chn] += s3m_ch_effect_mem[tmp_chn]>>4;
            if(s3m_ch_flags[tmp_chn] >= 0x40) s3m_ch_flags[tmp_chn] -= 0x40;
            
        }
        ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]+tmp_vol);
        break;
    default:
        break;
    }
}