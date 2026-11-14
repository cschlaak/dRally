#include "drally.h"
#include "sound_internal.h"

#define __BOUNDS(v, l, h) 	((v)<(l)?(l):(v)>(h)?(h):(v))
#define COO32UV(u,v) 	(0x20*(v)+(u))

enum balance_e {
	BALANCE_RIGHT_ONLY,
	BALANCE_BALANCED,
	BALANCE_CUSTOM,
	BALANCE_LEFT_ONLY
};

enum pcm_data_e {
	NO_PCM_DATA,
	INIT_PCM_DATA,
	PROCESS_PCM_DATA
};

enum pingpong_e {
	PP_FORWARD,
	PP_BACKWARD
};

#pragma pack(1)
typedef struct sample_s16_stereo_s {
	__SIGNED_WORD__ 	left;
	__SIGNED_WORD__ 	right;
} sample_s16_stereo_t;


	extern void (*AUDIO_DATA_CB)(void);




double s3m_TickDuration_s;
__DWORD__ mix_samples_count;
__DWORD__ mix_freq_step;
__BYTE__ mix_vol_l;
__BYTE__ mix_vol_r;
__BYTE__ (*audio_interp_table)[0x20];
int (*audio_vol_table)[0x100];
int * audio_right_buf;
int * audio_left_buf;
__POINTER__ 	ch_sample_ptr[32];
__POINTER__ 	ch_sample_pos[32];
int 	ch_subsample_pos[32];
__BYTE__ 	ch_play_direction[32];
__DWORD__ ch_balance[32] = {0};


const __BYTE__ pan_attenuation_table[16] = { 0xff /*0*/, 0xf3, 0xe6, 0xd8, 0xc9, 0xb9, 0xa8, 0x96, 0x96 /*8*/, 0x84, 0x71, 0x5d, 0x48, 0x32, 0x1b, 0 };

static int PCM_getStatus(int channel_n){

	if(ch_sample_id[channel_n] == 0xffff)	return NO_PCM_DATA;
	if(ch_sample_id[channel_n] == 0) 		return PROCESS_PCM_DATA;

	return INIT_PCM_DATA;
}

static void PCM_resetData(int channel_n){

	ch_play_direction[channel_n] = PP_FORWARD;
	ch_sample_pos[channel_n] = (__POINTER__)0;
	ch_sample_ptr[channel_n] = (__POINTER__)0;
	ch_subsample_pos[channel_n] = 0;
	ch_sample_id[channel_n] = 0;
	ch_sample_offset[channel_n] = 0;
}

static void PCM_initData(int channel_n){

	__UNSIGNED__ 	past_loop_start, loop_pos, loops, looplen;
	sampledata_t * 	sample;

	ch_play_direction[channel_n] = PP_FORWARD;
	sample = SampleLib_getSample(ch_sample_id[channel_n]-1);
	ch_sample_ptr[channel_n] = (__POINTER__)sample;
	ch_sample_pos[channel_n] = sample->start_p+ch_sample_offset[channel_n];

	if(ch_sample_pos[channel_n] >= sample->end_p){

		switch(sample->flags&3){
		case 0:		// LOOP_OFF
			ch_sample_pos[channel_n] = (__POINTER__)0;
			ch_sample_ptr[channel_n] = (__POINTER__)0;
			break;
		case 1:		// LOOP_ON
			if(ch_sample_pos[channel_n] > sample->loopstart_p){

				past_loop_start = (__POINTER__)ch_sample_pos[channel_n]-sample->loopstart_p;
				looplen = sample->end_p-sample->loopstart_p;
				ch_sample_pos[channel_n] = sample->loopstart_p+(past_loop_start%looplen);
			}
			break;
		default:	// PING-PONG
			if(ch_sample_pos[channel_n] > sample->loopstart_p){

				past_loop_start = (__POINTER__)ch_sample_pos[channel_n]-sample->loopstart_p;
				looplen = sample->end_p-sample->loopstart_p;

				loop_pos = past_loop_start%looplen;
				loops = past_loop_start/looplen;

				if(loops&1){	// an odd number of passes: on the way back

					ch_sample_pos[channel_n] = sample->end_p-loop_pos;
					ch_play_direction[channel_n] = PP_BACKWARD;
				}
				else {
				
					ch_sample_pos[channel_n] = sample->loopstart_p+loop_pos;
					ch_play_direction[channel_n] = PP_FORWARD;
				}
			}
			break;
		}
	}

	ch_subsample_pos[channel_n] = 0;
	ch_sample_id[channel_n] = 0;
	ch_sample_offset[channel_n] = 0;
}

static void PCM_processData(int channel_n, int samples_done, int samples_todo){

	__DWORD__ 			volume, pan, out_pos, samples_left;
	sampledata_t *	sample;
	int 			balance_id, n;
	__QWORD__ 			togo_fixed;		// pp_togo in 16.16, as mix_freq_step
	__BYTE__ * 			sample_pos_ptr;
	__BYTE__ 			value;			// the interpolated sample byte
	__UNSIGNED__ 	looplen;
	int 			pp_togo;


	sample = (sampledata_t *)ch_sample_ptr[channel_n];

	if(sample){

		volume = MULSHIFT(ch_volume[channel_n], ch_global_vol[channel_n]) >> 9;

		if(volume--){
			
			mix_vol_r = volume;
			mix_freq_step = MULSHIFT(ch_note_freq[channel_n], SampleRateMultiplier);

			switch(pan = (ch_balance[channel_n]>>0xc)&0xf){
			case 0x0:			// RIGHT ONLY
				balance_id = BALANCE_RIGHT_ONLY;
				break;
			case 0x7: case 0x8:	// BALANCED
				mix_vol_r = (mix_vol_r*0x96)>>0x8;
				balance_id = BALANCE_BALANCED;
				break;
			case 0x1: case 0x2: case 0x3: case 0x4: case 0x5: case 0x6:
			case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe:
				mix_vol_l = (mix_vol_r*pan_attenuation_table[0x10-pan])>>0x8;
				mix_vol_r = (mix_vol_r*pan_attenuation_table[pan])>>0x8;
				balance_id = BALANCE_CUSTOM;
				break;
			case 0xf:			// LEFT ONLY
				balance_id = BALANCE_LEFT_ONLY;
				break;
			default:
				break;
			}

			out_pos = samples_done;
			samples_left = samples_todo;

			do {

				if(ch_play_direction[channel_n] == PP_FORWARD){

					pp_togo = (int)(sample->end_p-ch_sample_pos[channel_n]);
				}
				else {	// PP_BACKWARD

					pp_togo = (int)(ch_sample_pos[channel_n]-sample->loopstart_p);
				} 

				if(pp_togo < 0) pp_togo = 0;

				if(mix_freq_step == 0){

					mix_samples_count = samples_left;
				}
				else {

					togo_fixed = pp_togo;
					togo_fixed <<= 0x10;

					mix_samples_count = (__DWORD__)(1+togo_fixed/mix_freq_step);
					if(mix_samples_count > samples_left) mix_samples_count = samples_left;
				}

				n = -1;
				while(++n < (int)mix_samples_count){

					sample_pos_ptr = ch_sample_pos[channel_n];
					value = sample_pos_ptr[0]+audio_interp_table[0xff+sample_pos_ptr[1]-sample_pos_ptr[0]][ch_subsample_pos[channel_n]>>0xb];

					switch(balance_id){
					case BALANCE_RIGHT_ONLY:
						audio_right_buf[out_pos+n] += audio_vol_table[mix_vol_r][value];
						break;
					case BALANCE_BALANCED: 
						audio_left_buf[out_pos+n] += audio_vol_table[mix_vol_r][value];
						audio_right_buf[out_pos+n] += audio_vol_table[mix_vol_r][value];
						break;
					case BALANCE_CUSTOM:
						audio_left_buf[out_pos+n] += audio_vol_table[mix_vol_l][value];
						audio_right_buf[out_pos+n] += audio_vol_table[mix_vol_r][value];
						break;
					case BALANCE_LEFT_ONLY:
						audio_left_buf[out_pos+n] += audio_vol_table[mix_vol_r][value];
						break;
					default:
						break;
					}

					if(ch_play_direction[channel_n] == PP_FORWARD){
					
						ch_subsample_pos[channel_n] += mix_freq_step;
					}
					else {	// PP_BACKWARD

						ch_subsample_pos[channel_n] -= mix_freq_step;
					}
					
					ch_sample_pos[channel_n] += ch_subsample_pos[channel_n]>>0x10;
					ch_subsample_pos[channel_n] &= 0xffff;
				}

				out_pos += mix_samples_count;
				samples_left -= mix_samples_count;

				if(samples_left != 0){

					switch(sample->flags&3){
					case 0:		// LOOP_OFF
						ch_sample_pos[channel_n] = 0;
						ch_subsample_pos[channel_n] = 0;
						ch_sample_ptr[channel_n] = 0;
						samples_left = 0;
						break;
					case 1:		// LOOP_ON
						looplen = sample->loopend_p-sample->loopstart_p;
						ch_sample_pos[channel_n] -= looplen;
						break;
					default:	// PING-PONG
						if(ch_play_direction[channel_n] == PP_FORWARD){

							ch_sample_pos[channel_n] = sample->loopend_p+(sample->loopend_p-ch_sample_pos[channel_n]);
							ch_play_direction[channel_n] = PP_BACKWARD;
						}
						else {	// PP_BACKWARD
							ch_sample_pos[channel_n] = sample->loopstart_p+(sample->loopstart_p-ch_sample_pos[channel_n]);
							ch_play_direction[channel_n] = PP_FORWARD;
						}

						ch_sample_pos[channel_n] += !ch_subsample_pos[channel_n]; 	// ???
						ch_subsample_pos[channel_n] *= -1;
						ch_subsample_pos[channel_n] &= 0xffff;
						break;
					}
				}

			} while(samples_left != 0);
		}
	}
}

void audio_s16_stereo_cb(__POINTER__ udata, unsigned char * stream, unsigned int size){

	int		n, channel_n, samples, samples_done, samples_todo;


	samples = size / sizeof(sample_s16_stereo_t);
	samples_done = 0;

	while(samples_done < samples){

		samples_todo = samples-samples_done;

		if((int)s3m_TickSamples == 0){

			AUDIO_DATA_CB();
			s3m_TickSamples += (double)SOUND_SAMPLERATE*s3m_TickDuration_s;
		}

		if((int)s3m_TickSamples < samples_todo) samples_todo = (int)s3m_TickSamples;
			
		s3m_TickSamples -= (double)samples_todo;

		channel_n = -1;
		while(++channel_n < Sound.channels){

			switch(PCM_getStatus(channel_n)){
			case NO_PCM_DATA:
				PCM_resetData(channel_n);
				break;
			case INIT_PCM_DATA:
				PCM_initData(channel_n);
				PCM_processData(channel_n, samples_done, samples_todo);
				break;
			case PROCESS_PCM_DATA:
				PCM_processData(channel_n, samples_done, samples_todo);
				break;
			default:
				break;
			}
		}

		samples_done += samples_todo;
	}

	n = -1;
	while(++n < samples){

		((sample_s16_stereo_t *)stream)[n].left = __BOUNDS(audio_left_buf[n], -32768, 32767);
		((sample_s16_stereo_t *)stream)[n].right = __BOUNDS(audio_right_buf[n], -32768, 32767);
		audio_left_buf[n] = audio_right_buf[n] = 0;
	}
}
