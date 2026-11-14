/*
Error! E2028: dRally_Sound_load is an undefined reference
Error! E2028: dRally_Sound_setSampleRate is an undefined reference
Error! E2028: dRally_Sound_play is an undefined reference
Error! E2028: dRally_Sound_pushEffect is an undefined reference
Error! E2028: dRally_Sound_freeEffectChannel is an undefined reference
Error! E2028: dRally_Sound_release is an undefined reference
Error! E2028: dRally_Sound_setMasterVolume is an undefined reference
Error! E2028: dRally_Sound_setPosition is an undefined reference
Error! E2028: dRally_Sound_setMusicVolume is an undefined reference
Error! E2028: dRally_Sound_setEffectsVolume is an undefined reference
Error! E2028: dRally_Sound_stop is an undefined reference
Error! E2028: dRally_Sound_getPosition is an undefined reference
Error! E2028: dRally_Sound_init is an undefined reference
Error! E2028: dRally_Sound_quit is an undefined reference
Error! E2028: dRally_Sound_adjustEffect is an undefined reference
*/
#include "drally.h"
#include "mod_s3m.h"
#include "sound_internal.h"
#include "draudio.h"
#include "drmemory.h"
#include "drencryption.h"
#include "bpa.h"

#define __BOUNDS(v, l, h) 	((v)<(l)?(l):(v)>(h)?(h):(v))


__BYTE__ SOUND_PLAYING = 0;
__WORD__ ch_sfx_id[32];
extern __BYTE__ (*audio_interp_table)[0x20];
extern int (*audio_vol_table)[0x100];




SDL_AudioStream * audio_stream = NULL;
__BYTE__ audio_running = 0;		// 0: AUDIO_DATA_CB is DO_NOTHING, the device is paused


// SDL asks for more data: mix exactly what it asks for (whole sample frames),
// at most SOUND_SAMPLES at a time (the size of the mix buffers) -- nothing is
// left queued in the stream, so the latency is just the device's buffer.
// SDL holds the stream's lock while this runs (SET_AUDIO_DATA_CB()).
static void SDLCALL audio_stream_feed(void * userdata, SDL_AudioStream * stream, int additional_amount, int total_amount){

	static unsigned char 	chunk[SAMPLES*4];
	int 					frames, n;

	(void)userdata;
	(void)total_amount;

	frames = (additional_amount+3)/4;

	while(audio_running&&(frames > 0)){

		n = (frames < (int)SOUND_SAMPLES) ? frames : (int)SOUND_SAMPLES;
		if(n > SAMPLES) n = SAMPLES;

		audio_s16_stereo_cb(NULL, chunk, n*4);
		SDL_PutAudioStreamData(stream, chunk, n*4);
		frames -= n;
	}
}

// Prints the device the stream plays on, when it is not the one printed last:
// at the start, and on SDL's audio device events (IO_Loop()) -- the stream is on
// the default device, which SDL switches to a new default device by itself.
void dRally_Sound_deviceReport(void){

	static char 		last[0x100];
	char 				line[0x100];
	SDL_AudioDeviceID 	dev;
	SDL_AudioSpec 		spec;
	const char * 		name;
	int 				frames;

	if(!audio_stream) return;

	dev = SDL_GetAudioStreamDevice(audio_stream);
	if(!SDL_GetAudioDeviceFormat(dev, &spec, &frames)) return;
	if((name = SDL_GetAudioDeviceName(dev)) == NULL) name = "?";

	SDL_snprintf(line, sizeof(line), "%s: %d hz, %d channels, %d frames buffer", name, spec.freq, spec.channels, frames);

	if(strcmp(line, last) != 0){

		strcpy(last, line);
		printf("[dRally.SOUND] Audio device: %s\n", line);
	}
}

void dRally_Sound_init(__BYTE__ sound){

	SDL_AudioSpec 	spec, device;
	char 			frames[0x10];

	if((SOUND = !!sound)){

		if(!audio_stream){

			spec.format = SDL_AUDIO_S16;
			spec.channels = 2;
			spec.freq = SOUND_SAMPLERATE;

			if(!SDL_InitSubSystem(SDL_INIT_AUDIO)){

				SDL_Log("Failed to init audio subsystem: %s", SDL_GetError());
			}

			// the device buffer's duration SDL2 had (SDL_AudioSpec.samples at
			// the old 22050 Hz, ~12 ms), in frames at the rate the device runs at
			// (SDL converts our rate to it). Only a request: SDL may round it.
			if(SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &device, NULL)&&(device.freq > 0)){

				sprintf(frames, "%u", SAMPLES*(__DWORD__)device.freq/22050);
				SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, frames);
			}

			printf("[dRally.SOUND] Opening audio device.\n");
			// the default device: SDL moves the stream to a new default device by itself
			// (paused, as SDL2 opened it; SET_AUDIO_DATA_CB() resumes it)
			audio_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, audio_stream_feed, NULL);

			if(audio_stream == NULL){

				SOUND = 0;
				SDL_Log("Failed to open audio: %s", SDL_GetError());
			}
			else {
				printf("[dRally.SOUND] Audio opened: %d hz, %d channels, mixing %u samples at a time\n", spec.freq, spec.channels, SOUND_SAMPLES);
				dRally_Sound_deviceReport();
			}
		}
	}
}

void dRally_Sound_quit(void){

	if(audio_stream){

		printf("[dRally.SOUND] Closing audio device.\n");

		SDL_DestroyAudioStream(audio_stream);		// closes the device too
		audio_stream = NULL;
	}
}

// 00065710h
void dRally_Sound_setMasterVolume(__DWORD__ vol){

	if(SOUND&&SOUND_LOADED){
	
		MASTER_VOLUME = vol;
		sound_update_volume();
	}
}

// 0006572ch
void dRally_Sound_setMusicVolume(__DWORD__ vol){

	if(SOUND&&SOUND_LOADED){
	
		MSX_VOLUME = vol;
		sound_update_volume();
	}
}

// 00065770h
void dRally_Sound_setEffectsVolume(__DWORD__ vol){

	if(SOUND&&SOUND_LOADED){

		SFX_VOLUME = vol;
		sound_update_volume();
	}
}

// 000649a8h
void dRally_Sound_stop(void){

	if(SOUND&&SOUND_LOADED&&SOUND_PLAYING){

		SET_AUDIO_DATA_CB(&DO_NOTHING);

		if(SOUND_PLANES){

			dRMemory_free((__POINTER__)audio_vol_table);
			dRMemory_free((__POINTER__)audio_right_buf);
			dRMemory_free((__POINTER__)audio_left_buf);
			dRMemory_free((__POINTER__)audio_interp_table);
			SOUND_PLANES = 0;
		}

		SOUND_PLAYING = 0;
	}

	dRally_System_removeExitCallback(dRally_Sound_stop);
}

// 00064a28h
void dRally_Sound_release(void){

	dRally_Sound_stop();

	if(SOUND_LOADED){

		if(Sound.msx.data){

			if(Sound.msx.type) dRMemory_free(s3m_sample_buf);

			dRMemory_free(Sound.msx.data);
			Sound.msx.data = 0;
		}

		if(Sound.sfx.data) Sound.sfx.data = 0;

		if(SampleLib.data_alloc){
		
			dRMemory_free(SampleLib.data_alloc);
			SampleLib.data_alloc = 0;
		}
		
		dRMemory_free(SampleLib.header_alloc);
		SampleLib.header_alloc = 0;
		SOUND_LOADED = 0;
	}

	dRally_System_removeExitCallback(dRally_Sound_release);
}


void dRally_Sound_load(__DWORD__ msx_t, const char * msx_f, __DWORD__ sfx_t, const char * sfx_f, __DWORD__ num_ch){

    int		size_s3m, size_xm;
	s3m_t *	musics_s3m;
	xm_t *	effects_xm;
	BPA * 	bpa;
	char 	err[0x50];

	printf("[dRally.SOUND] MSX: %s, SFX: %s\n", msx_f, sfx_f);

	dRally_Sound_release();

	bpa = bpa_open("MUSICS.BPA");

	bpa_search(bpa, msx_f);
	if((size_s3m = (int)bpa_entry_size(bpa)) == 0){
        
        strcpy(err, "Problems with [");
        strcat(err, "MUSICS.BPA");
        strcat(err, "] ");
        strcat(err, msx_f);
        strcat(err, " file!");
		bpa_close(bpa);
        asset_fatal_error(err);
    }
	else if((musics_s3m = (s3m_t *)dRMemory_alloc(size_s3m)) != (s3m_t *)0){
	
		bpa_read(bpa, (__POINTER__)musics_s3m);
		dREncryption_decodeCMF((__POINTER__)musics_s3m, size_s3m);
		musics_s3m->orderCount = SDL_Swap16LE(musics_s3m->orderCount);
		musics_s3m->instrumentCount = SDL_Swap16LE(musics_s3m->instrumentCount);
		musics_s3m->patternPtrCount = SDL_Swap16LE(musics_s3m->patternPtrCount);
		musics_s3m->flags = SDL_Swap16LE(musics_s3m->flags);
		musics_s3m->trackerVersion = SDL_Swap16LE(musics_s3m->trackerVersion);
		musics_s3m->sampleType = SDL_Swap16LE(musics_s3m->sampleType);
		musics_s3m->ptrSpecial = SDL_Swap16LE(musics_s3m->ptrSpecial);
		if(strncmp(musics_s3m->sig2, "SCRM", 4)) esp_fatal_error(0x28, msx_f);
    	if(S3M_getHeaderOrderList(musics_s3m)[0] == 0xff) esp_fatal_error(0x29, msx_f);
		__WORD__ *patterns = S3M_getHeaderPtrPatterns(musics_s3m);
		for (int i = 0; i < musics_s3m->patternPtrCount; i++) {
			patterns[i] = SDL_Swap16LE(patterns[i]);
			s3m_pattern_t* pattern = S3M_getPattern(musics_s3m, i);
			pattern->packed_len = SDL_Swap16LE(pattern->packed_len);
		}
		__WORD__* instruments = S3M_getHeaderPtrInstruments(musics_s3m);
		for (int i = 0; i < musics_s3m->instrumentCount; i++) {
			instruments[i] = SDL_Swap16LE(instruments[i]);
			s3m_pcm_t* pcm = &S3M_getInstrument(musics_s3m, i)->pcm;
			pcm->ptrDataL = SDL_Swap16LE(pcm->ptrDataL);
			pcm->length = SDL_Swap32LE(pcm->length);
			pcm->loopStart = SDL_Swap32LE(pcm->loopStart);
			pcm->loopEnd = SDL_Swap32LE(pcm->loopEnd);
			pcm->c2spd = SDL_Swap32LE(pcm->c2spd);
		}
	}

	bpa_search(bpa, sfx_f);
	if((size_xm = (int)bpa_entry_size(bpa)) == 0){
        
        strcpy(err, "Problems with [");
        strcat(err, "MUSICS.BPA");
        strcat(err, "] ");
        strcat(err, sfx_f);
        strcat(err, " file!");
		bpa_close(bpa);
        asset_fatal_error(err);
    }
	else if((effects_xm = (xm_t *)dRMemory_alloc(size_xm)) != (xm_t *)0){

		bpa_read(bpa, (__POINTER__)effects_xm);
		dREncryption_decodeCMF((__POINTER__)effects_xm, size_xm);
		effects_xm->version = SDL_Swap16LE(effects_xm->version);
		effects_xm->headerSize = SDL_Swap32LE(effects_xm->headerSize);
		effects_xm->songLength = SDL_Swap16LE(effects_xm->songLength);
		effects_xm->restartPosition = SDL_Swap16LE(effects_xm->restartPosition);
		effects_xm->channels = SDL_Swap16LE(effects_xm->channels);
		effects_xm->patterns = SDL_Swap16LE(effects_xm->patterns);
		effects_xm->instrumentCount = SDL_Swap16LE(effects_xm->instrumentCount);
		effects_xm->flags = SDL_Swap16LE(effects_xm->flags);
		effects_xm->defaultTempo = SDL_Swap16LE(effects_xm->defaultTempo);
		effects_xm->defaultBPM = SDL_Swap16LE(effects_xm->defaultBPM);
		if(strncmp(effects_xm->id, "Extended Module: ", 0x11)) esp_fatal_error(0x28, sfx_f);
		if(effects_xm->sig1 != 0x1a) esp_fatal_error(0x28, sfx_f);
		if(effects_xm->version < 0x104) esp_fatal_error(0x28, sfx_f);
		for (int i = 0; i < effects_xm->patterns; i++) {
			xm_pattern_t* pattern = XM_getPattern(effects_xm, i);
			pattern->header_size = SDL_Swap32LE(pattern->header_size);
			pattern->rows = SDL_Swap16LE(pattern->rows);
			pattern->packed_size = SDL_Swap16LE(pattern->packed_size);
		}
		for (int i = 0; i < effects_xm->instrumentCount; i++) {
			xm_instrument_t* inst = XM_getInstrument(effects_xm, i);
			inst->size = SDL_Swap32LE(inst->size);
			inst->n_samples = SDL_Swap16LE(inst->n_samples);
			inst->sample_header_size = SDL_Swap32LE(inst->sample_header_size);
			if (inst->n_samples > 0)
			{
				xm_sample_t* samp = XM_getInstrumentSamples(inst);
				samp->size = SDL_Swap32LE(samp->size);
				samp->loop_start = SDL_Swap32LE(samp->loop_start);
				samp->loop_length = SDL_Swap32LE(samp->loop_length);
				if (samp->type & 0x10) {
					__WORD__* data = (__WORD__*)XM_getInstrumentSamplesData(inst);
					for (__DWORD__ j = 0; j < samp->size / 2; j++) {
						data[j] = SDL_Swap16LE(data[j]);
					}
				}
			}
		}
	}

	bpa_close(bpa);

	dRAudio_load(musics_s3m, size_s3m, effects_xm, size_xm, num_ch);

	MASTER_VOLUME = MSX_VOLUME = SFX_VOLUME = 0x10000;
	sound_update_volume();
	dRally_System_addExitCallback(dRally_Sound_release);
}

// 000648d8h
void dRally_Sound_play(void){

	__DWORD__ 	i, n;

	if(SOUND&&SOUND_LOADED){
		
		sound_create_planes();

		if(Sound.msx.data){

			if(Sound.msx.type&&!SOUND_PLAYING){

				Music.global_volume = ((s3m_t *)Sound.msx.data)->globalVolume;
				Music.tempo = ((s3m_t *)Sound.msx.data)->initialTempo;
				Music.speed = ((s3m_t *)Sound.msx.data)->initialSpeed;
				s3m_TickDuration_s = 2.5/Music.tempo;

				n = -1;
				i = -1;
				while(++i < 0x20){

					if(Music.ch_settings[i] > 0xf){

						Music.ch_map[i] = 0xff;
					}
					else {
						
						n++;
						ch_balance[n] = (Music.ch_settings[i] > 7) ? 0xc000 : 0x3000;
						if(Music.panning&&(Music.panning[i]&0x20)) ch_balance[n] = (Music.panning[i]&0xf)<<0xc;
						Music.ch_map[i] = n;
					}
				}

				while(++n < 0x20) ch_balance[n] = 0x8000;

				memset(ch_sfx_id, 0xffffffff, 0x40);
				sound_thread_init();
				SET_AUDIO_DATA_CB(&sound_thread_tick);
			}
		}
		else {

			sound_tick();
			s3m_TickDuration_s = 0.06;

			n = -1;
			while(++n < 0x20) ch_balance[n] = 0x8000;
		}

		SOUND_PLAYING = 1;
		dRally_System_addExitCallback(dRally_Sound_stop);
	}
}

// 000655b0h
void dRally_Sound_adjustEffect(__BYTE__ channel, __DWORD__ vol, __DWORD__ freq, __DWORD__ balance){

	if(SOUND&&SOUND_LOADED&&Sound.sfx.data&&channel){

		channel += Sound.msx.channels-1;

		if((channel < Sound.channels)&&(ch_sfx_id[channel] != 0xffff)){

			ch_note_freq[channel] = MULSHIFT(SampleLib.samples_frequency[ch_sfx_id[channel]], freq);
			ch_volume[channel] = MULSHIFT(SampleLib.samples_volume[ch_sfx_id[channel]], vol);
			ch_balance[channel] = balance;
		}
	}
}

// 000654d4h
void dRally_Sound_pushEffect(__BYTE__ sfx_channel, __BYTE__ n, __DWORD__ offset, __DWORD__ vol, __DWORD__ freq, __DWORD__ balance){

	__BYTE__ 	l_channel;

	if(SOUND&&SOUND_LOADED&&Sound.sfx.data&&sfx_channel){
		
		l_channel = sfx_channel+Sound.msx.channels-1;

		if((l_channel < Sound.channels)&&(n <= SampleLib.n_sfx_samples)){

			ch_sample_offset[l_channel] = offset;
			ch_sample_id[l_channel] = SampleLib.n_msx_samples+n;
			ch_sfx_id[l_channel] = n;
			dRally_Sound_adjustEffect(sfx_channel, vol, freq, balance);
		}
	}
}

// 00065990h
void dRally_Sound_setSampleRate(__DWORD__ freq){

	SOUND_SAMPLERATE = __BOUNDS(freq, 0x1f40, 0xac44);
}

// 0006563ch
void dRally_Sound_freeEffectChannel(__BYTE__ ch_num){

	if(SOUND&&SOUND_LOADED&&Sound.sfx.data&&ch_num){

		ch_num += Sound.msx.channels-1;

		if(ch_num < Sound.channels) ch_sample_id[ch_num] = 0xffff;
	}

	ch_sfx_id[ch_num] = 0xffff;
}

// 000658b0h
__DWORD__ dRally_Sound_getPosition(void){

	return (SOUND&&SOUND_LOADED&&Sound.msx.type) ? sound_s3m_get_position() : 0xffffffff;
}

// 000658b8h
__BYTE__ dRally_Sound_setPosition(__DWORD__ pos_n){

	return (SOUND&&SOUND_LOADED&&Sound.msx.type) ? sound_s3m_set_position(pos_n) : 0;
}
