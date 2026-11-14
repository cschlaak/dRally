#include "drally.h"
#include "sound_internal.h"
#include "drmemory.h"

#define VOLUME_MAX 			100
#define SAMPLELIB_NEW		0
#define SAMPLELIB_RESAMPLE	1

enum pingpong_e {
	PP_FORWARD,
	PP_BACKWARD
};

__BYTE__ SOUND = 0;
__BYTE__ SOUND_LOADED = 0;
__BYTE__ SOUND_PLANES = 0;
__DWORD__ MASTER_VOLUME = 0x10000;
__DWORD__ MSX_VOLUME = 0x10000;
__DWORD__ SFX_VOLUME = 0x10000;
int SampleRateMultiplier;
extern __BYTE__ (*audio_interp_table)[0x20];
extern int (*audio_vol_table)[0x100];




double s3m_TickSamples;
__DWORD__ SOUND_SAMPLES = SAMPLES;
void_cb AUDIO_DATA_CB = &DO_NOTHING;
samplelib_t SampleLib;
sound_t Sound;
music_t	Music;
__WORD__ SOUND_SAMPLERATE = SOUND_MIX_RATE;

__WORD__ ch_sample_id[32] = {
	0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
	0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
	0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
	0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff
};

__DWORD__ ch_global_vol[32] = {
	0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
	0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
	0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
	0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000
};

__DWORD__ ch_sample_offset[32] = {0};
__DWORD__ ch_note_freq[32] = {0};
__DWORD__ ch_volume[32] = {0};


void DO_NOTHING(void){

	// empty callback
};

// DO_NOTHING stops the mixer: when this returns, audio_stream_feed() isn't
// running any more (it runs under the stream's lock) and won't again until the
// next cb, so the caller may free what the mixer uses
void SET_AUDIO_DATA_CB(void_cb cb){ 

	if(audio_stream) SDL_LockAudioStream(audio_stream);

	AUDIO_DATA_CB = cb;
	audio_running = (cb != &DO_NOTHING);

	if(audio_stream){

		if(!audio_running) SDL_ClearAudioStream(audio_stream);
		SDL_UnlockAudioStream(audio_stream);

		// outside the stream lock: SDL's audio thread takes the device lock first
		if(audio_running) SDL_ResumeAudioStreamDevice(audio_stream);
		else SDL_PauseAudioStreamDevice(audio_stream);
	}
}

void sound_create_planes(void){

	int 	n, u, v, vol_scale;
	

	if(SOUND&&!SOUND_PLANES){

		vol_scale = (24*VOLUME_MAX)/25;		//? 100;
		
		n = -1;
		while(++n < 0x20){

			ch_sample_pos[n] = 0;
			ch_subsample_pos[n] = 0;
			ch_play_direction[n] = PP_FORWARD;
		}

		s3m_TickSamples = 0.0;

		audio_right_buf = (int *)dRMemory_alloc(SOUND_SAMPLES*sizeof(int));
		memset(audio_right_buf, 0, SOUND_SAMPLES*sizeof(int));

		audio_left_buf = (int *)dRMemory_alloc(SOUND_SAMPLES*sizeof(int));
		memset(audio_left_buf, 0, SOUND_SAMPLES*sizeof(int));

		audio_vol_table = (int (*)[256])dRMemory_alloc(0x8000*sizeof(int));

		// 4*128*256 = 4*32768 (0x20000)
		// [-128...127]x[1...128]
		v = -1;
		while(++v < 0x80){

			u = -1;
			while(++u < 0x100){

				audio_vol_table[v][u] = ((u-0x80)*(v+1)*vol_scale) >> 6;
			}
		}

		audio_interp_table = (__BYTE__ (*)[32])dRMemory_alloc(0x3fe0*sizeof(__BYTE__));

		// 1*511*32 = 16352 (0x3fe0)
		v = -1;
		while(++v < 0x1ff){		// (0, 510)	... 511

			u = -1;
			while(++u < 0x20){	// (0, 31) ... 32
				
				audio_interp_table[v][u] = (u*(v-0xff)+0x10)>>5;
			}
		}
		// min ... -247
		// max ... 247

		// the channels' note frequencies are steps per sample at 22050 Hz
		// (16.16): this scales them to SOUND_SAMPLERATE (0.5 at 44100)
		SampleRateMultiplier = 0x56220000 / SOUND_SAMPLERATE;
		SOUND_PLANES = 1;
	}
}

void sound_update_volume(void){

	__DWORD__ 	n, msx_v, sfx_v;

	msx_v = MULSHIFT(MASTER_VOLUME, MSX_VOLUME);
	sfx_v = MULSHIFT(MASTER_VOLUME, SFX_VOLUME);

	n = -1;
	if(Sound.sfx.data){

		while(++n < (__DWORD__)Sound.msx.channels) ch_global_vol[n] = msx_v;
		--n; while(++n < 0x20) ch_global_vol[n] = sfx_v;
	}
	else {

		while(++n < 0x20) ch_global_vol[n] = msx_v;
	}
}

sampledata_t * SampleLib_getSample(int smpl_id){

	return &SampleLib.samples[smpl_id];
}

// ___677cch
void SampleLib_init(__DWORD__ size, __DWORD__ instruments, __BYTE__ flags){

	__DWORD__ 	n;


	SampleLib.data_alloc = dRMemory_alloc(6*instruments+size+2);
	memset(SampleLib.data_alloc, 0, 2);
	SampleLib.write_p = SampleLib.data_alloc+2;
	SampleLib.n_samples = 0;

	if(flags == SAMPLELIB_NEW){

		if(SampleLib.header_alloc){
			
			printf("SampleLib already created!\n");
			return;
		}

		SampleLib.header_alloc		= dRMemory_alloc(2*sizeof(int)*(instruments+1)+sizeof(sampledata_t)*instruments);
		SampleLib.samples_frequency	= (int *)SampleLib.header_alloc;
		SampleLib.samples_volume	= (int *)(SampleLib.header_alloc+sizeof(int)*(instruments+1));
		SampleLib.samples			= (sampledata_t *)(SampleLib.header_alloc+2*sizeof(int)*(instruments+1));

		n = -1;
		while(++n < instruments){

			SampleLib.samples[n].start_p = SampleLib.data_alloc;
			SampleLib.samples[n].end_p = SampleLib.data_alloc;
			SampleLib.samples[n].loopstart_p = SampleLib.data_alloc;
			SampleLib.samples[n].loopend_p = SampleLib.data_alloc;
			SampleLib.samples[n].flags = 0;
		}
	}
}

// ___67994h
void SampleLib_addSample(__POINTER__ isd_p, __POINTER__ isd_end_p, __POINTER__ isd_loop_p, __POINTER__ isd_loopend_p, __DWORD__ flags){

	__DWORD__ 	n_cpy, smpl_id;

	smpl_id = SampleLib.n_samples;
	n_cpy = 1+!!(flags&4);
	memcpy(SampleLib.write_p, isd_p, isd_end_p-isd_p+n_cpy);

	SampleLib.samples[smpl_id].start_p = SampleLib.write_p;
	SampleLib.samples[smpl_id].end_p = SampleLib.write_p+(isd_end_p-isd_p);
	SampleLib.samples[smpl_id].loopstart_p = SampleLib.write_p+(isd_loop_p-isd_p);
	SampleLib.samples[smpl_id].loopend_p = SampleLib.write_p+(isd_loopend_p-isd_p);
	SampleLib.samples[smpl_id].flags = flags;
	SampleLib.write_p += isd_end_p-isd_p+n_cpy;


	switch(flags&3){
	case 0:
		memcpy(SampleLib.write_p, SampleLib.samples[smpl_id].end_p, n_cpy);
		break;
	case 1:
		memcpy(SampleLib.write_p, SampleLib.samples[smpl_id].loopstart_p, n_cpy);
		break;
	default:
		memcpy(SampleLib.write_p, SampleLib.samples[smpl_id].loopend_p-n_cpy, n_cpy);
		break;
	}

	SampleLib.write_p += n_cpy;

	SampleLib.n_samples++;
}

void sound_tick(void){

	__DWORD__ 	n;

	n = -1;
	while(++n < 0x20){

		ch_sample_id[n] = 0xffff;
		ch_sample_offset[n] = 0;
		ch_note_freq[n] = 0;
		ch_volume[n] = 0;
		ch_sample_ptr[n] = 0;
	}
}
