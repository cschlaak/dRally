#include "draudio.h"
#include "sound_internal.h"
#include "drmemory.h"

#define SAMPLELIB_NEW		0

void dRAudio_load(s3m_t * musics_s3m, __DWORD__ size_s3m, xm_t * effects_xm, __DWORD__ size_xm, int sfx_channels){

    int     n, msx_t, sfx_t;

    msx_t = SCREAM_TRACKER_3;
    sfx_t = FAST_TRACKER_2;

    if(musics_s3m == (s3m_t *)0) msx_t = NO_TRACKER;
	if(effects_xm == (xm_t *)0){
		
		sfx_t = NO_TRACKER;
		sfx_channels = 0;
	}
	else if(sfx_channels < 1) sfx_channels = 1;

	if((musics_s3m == (s3m_t *)0)&&(effects_xm == (xm_t *)0)) return;

	Sound.msx.channels = 0;
	if((Sound.msx.type = msx_t) == SCREAM_TRACKER_3){
        
        Music.s3m_p         = (__POINTER__)musics_s3m;
        Sound.msx.size      = size_s3m;
        Sound.msx.samples 	= musics_s3m->instrumentCount;
        Sound.msx.data 		= (__POINTER__)musics_s3m;
        Sound.msx.channels 	= 0;

        n = -1;
        while(++n < 0x20){
            
            if(musics_s3m->channelSettings[n] <= 0xf) Sound.msx.channels++;
        }
    }

	if((Sound.sfx.type = sfx_t) == FAST_TRACKER_2){
        
        Sound.sfx.size      = size_xm;
        Sound.sfx.samples   = effects_xm->instrumentCount;
        Sound.sfx.data      = (__POINTER__)effects_xm;
        Sound.sfx.channels  = effects_xm->channels;
    }

	SampleLib_init(Sound.msx.size+Sound.sfx.size, Sound.msx.samples+Sound.sfx.samples, SAMPLELIB_NEW);

	if(Sound.msx.type == SCREAM_TRACKER_3) sound_s3m_load_module(&Sound.msx);
	SampleLib.n_msx_samples = SampleLib.n_samples;

	Sound.sfx.channels = sfx_channels;
	if(Sound.sfx.type == FAST_TRACKER_2) sound_xm_load_module(&Sound.sfx);
	SampleLib.n_sfx_samples = SampleLib.n_samples - SampleLib.n_msx_samples;

	Sound.channels = Sound.msx.channels+Sound.sfx.channels;
	dRMemory_resize(SampleLib.data_alloc, SampleLib.write_p - SampleLib.data_alloc);
	
	if(Sound.sfx.data) dRMemory_free(Sound.sfx.data);

	sound_samples_convert_16to8();
	SOUND_LOADED = 1;
}
