#ifndef __SOUND_INTERNAL_H
#define __SOUND_INTERNAL_H

/*
	The sound player's own types and globals (sound*.c, draudio.c): sample
	library, the S3M/XM music state, the mixer's channels. Packed as they always
	were (each file used to define these under "#pragma pack(1)").
*/

#include "drally.h"

typedef enum {
	NO_TRACKER, SCREAM_TRACKER_3, FAST_TRACKER_2
} TrackerType;

#pragma pack(push,1)
typedef struct s3m_position_s {
    __BYTE__    Order;
    __BYTE__    Row;
} s3m_position_t;

typedef struct sampledata_s {
	__POINTER__	start_p;
	__POINTER__ 	end_p;
	__POINTER__ 	loopstart_p;
	__POINTER__ 	loopend_p;
	__BYTE__ 	flags;
} sampledata_t;

typedef struct samplelib_s {
	int 			n_samples;
	int 			n_msx_samples;
	int 			n_sfx_samples;
	__POINTER__ 			header_alloc;
	__POINTER__			data_alloc;
	__POINTER__ 			write_p;
	sampledata_t * 	samples;
	int *			samples_volume;
	int * 			samples_frequency;
} samplelib_t;

typedef struct sound_mod_s {
	int 	type;
	int 	channels;
	int 	samples;
	__POINTER__ 	data;
	__DWORD__ 	size;
} sound_mod_t;

typedef struct sound_s {
	int 			channels;
	sound_mod_t		msx;
	sound_mod_t 	sfx;
} sound_t;

typedef struct music_s {
    __BYTE__        ch_map[32];
    __DWORD__ *     c2spd;
    __POINTER__*     patterns;
    __BYTE__ *      ch_settings;
    __BYTE__ *	    orders;
    __BYTE__ *      panning;
    __BYTE__ *      volume;
    __POINTER__      s3m_p;
    __WORD__        n_patterns;
    __BYTE__        n_orders;
    __BYTE__        tempo;
    __BYTE__        global_volume;
    __BYTE__        speed;
} music_t;

typedef union what_u {
    struct {
        __BYTE__    channel:5;
        __BYTE__    note_inst:1;
        __BYTE__    volume:1;
        __BYTE__    cmd:1;
    };
    __BYTE__    val;
} what_t;

typedef struct unpacked_s {
	union {
		struct {
			__BYTE__ 	note_note:4;
			__BYTE__ 	note_octave:4;
		};
		__BYTE__ note;
	};
	__BYTE__ 	instrument;
	__BYTE__ 	volume;
    union {
        __WORD__    cmd;
        struct {
	        __BYTE__ 	cmd_cmd;
	        __BYTE__ 	cmd_info;
        };
    };
} unpacked_t;
#pragma pack(pop)

void sound_s3m_load_module(sound_mod_t * smod);
void sound_xm_load_module(sound_mod_t * smod);
sampledata_t *SampleLib_getSample(int smpl_id);

// sound.c
extern __DWORD__ ch_global_vol[32];
extern __DWORD__ ch_note_freq[32];
extern __WORD__ ch_sample_id[32];
extern __DWORD__ ch_sample_offset[32];
extern __DWORD__ ch_volume[32];
extern __DWORD__ MASTER_VOLUME;
extern __DWORD__ MSX_VOLUME;
extern music_t Music;
extern double s3m_TickSamples;
extern samplelib_t SampleLib;
extern int SampleRateMultiplier;
extern __DWORD__ SFX_VOLUME;
extern sound_t Sound;
extern __BYTE__ SOUND;
extern __BYTE__ SOUND_LOADED;
extern __BYTE__ SOUND_PLANES;
extern __WORD__ SOUND_SAMPLERATE;
#define SAMPLES 256				// SOUND_SAMPLES: the mix buffers' size, one feed of the audio stream
extern __DWORD__ SOUND_SAMPLES;
// sound3.c
extern __BYTE__ *s3m_sample_buf;
// sound_api.c
extern SDL_AudioStream *audio_stream;
extern __BYTE__ audio_running;
// sound_cb.c
extern int *audio_left_buf;
extern int *audio_right_buf;
extern __DWORD__ ch_balance[32];
extern __BYTE__ ch_play_direction[32];
extern __POINTER__ ch_sample_pos[32];
extern __POINTER__ ch_sample_ptr[32];
extern int ch_subsample_pos[32];
extern double s3m_TickDuration_s;
// sound_s3m.c
extern s3m_position_t S3M_NewPosition;
extern s3m_position_t S3M_Position;
extern int S3M_UpdatePosition;
// sound_thread.c
extern __BYTE__ cmd_cmd_mem[16];
extern __BYTE__ cmd_info_mem[16];
extern __BYTE__ s3m_break_row;
extern __BYTE__ s3m_ch_effect_arg[16];
extern __BYTE__ s3m_ch_effect_mem[16];
extern __BYTE__ s3m_ch_flags[16];
extern __WORD__ s3m_ch_instrument[16];
extern __WORD__ s3m_ch_packed_note[16];
extern __WORD__ s3m_ch_packed_vol[16];
extern __WORD__ s3m_ch_period[16];
extern __WORD__ s3m_ch_porta_mem[16];
extern __WORD__ s3m_ch_porta_period[16];
extern __BYTE__ s3m_ch_retrig[16];
extern __BYTE__ s3m_ch_trem_pos[16];
extern __BYTE__ s3m_ch_tremor[16];
extern __BYTE__ s3m_ch_vib_pos[16];
extern __BYTE__ s3m_ch_volume[16];
extern __BYTE__ s3m_do_tick;
extern __BYTE__ s3m_jump_order;
extern __BYTE__ s3m_jump_row;
extern __BYTE__ s3m_pattern_break;
extern __WORD__ s3m_porta_target;
extern __BYTE__ s3m_row;
extern __BYTE__ s3m_speed_mult;
extern __BYTE__ s3m_tick;
extern const __WORD__ st3_periods[12];
extern unpacked_t Unpacked;
// sound_thread_switches.c
extern what_t pack_what;
extern int tmp_chn;

#endif // __SOUND_INTERNAL_H
