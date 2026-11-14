#include "drally.h"
#include "sound_internal.h"
#include "draudio.h"
#include "drmemory.h"



__BYTE__ * s3m_sample_buf;


static void sound_s3m_instrument_init(s3m_t * s3m, __DWORD__ ins_n){

	__POINTER__ 	isd_p, isd_end_p, isd_loop_p, isd_loopend_p;
    s3m_instrument_t * ins_p;

    ins_p           = S3M_getInstrument(s3m, ins_n);
	isd_p           = S3M_getInstrumentSampleData(s3m, ins_n);
	isd_end_p       = isd_p+ins_p->pcm.length-1;
    isd_loop_p      = isd_p+ins_p->pcm.loopStart-1;
	isd_loopend_p   = isd_p+ins_p->pcm.loopEnd-1;

	if(ins_p->pcm.flags&1) isd_end_p = isd_loopend_p = (isd_end_p < isd_loopend_p) ? isd_end_p : isd_loopend_p;

	Music.volume[ins_n+1] = ins_p->pcm.volume;
	Music.c2spd[ins_n+1] = ins_p->pcm.c2spd;
	SampleLib.samples_volume[ins_n+1] = 0;
	SampleLib.samples_frequency[ins_n+1] = 0;

	SampleLib_addSample(isd_p, isd_end_p, isd_loop_p, isd_loopend_p, ins_p->pcm.flags&1);
}

void sound_s3m_load_module(sound_mod_t * smod){

    __DWORD__   n;
    __POINTER__  hi_p;
    __POINTER__  tmp_p;
    __POINTER__  lo_p;
    s3m_t * s3m;

    s3m     = (s3m_t *)smod->data;
    hi_p = ((__POINTER__)s3m+smod->size)-1;
    lo_p = (__POINTER__)s3m;
    s3m_sample_buf = sound_memory_alloc(0x8000);
    Music.n_orders = (__BYTE__)s3m->orderCount;
    Music.n_patterns = s3m->patternPtrCount;
    Music.ch_settings = s3m->channelSettings;
    Music.panning = (s3m->defaultPan == 0xfc) ? S3M_getHeaderDefaultPanning(s3m) : (__POINTER__)0;
    Music.volume = sound_memory_realloc(sizeof(__BYTE__)*(s3m->instrumentCount+1));
    Music.c2spd = (__DWORD__ *)sound_memory_realloc(sizeof(__DWORD__)*(s3m->instrumentCount+1));
    Music.orders = S3M_getHeaderOrderList(s3m);
    Music.patterns = (__POINTER__*)sound_memory_realloc(sizeof(__POINTER__)*s3m->patternPtrCount);
    
    // patterns
    n = -1;
    while(++n < s3m->patternPtrCount){

        tmp_p = S3M_getPattern(s3m, n)->packed_data;
        Music.patterns[n] = tmp_p;
        if(lo_p < tmp_p) lo_p = tmp_p;
    }

    // instruments
    n = -1;
    while(++n < s3m->instrumentCount){

        tmp_p = S3M_getInstrumentSampleData(s3m, n);
        if((tmp_p < hi_p)&&(tmp_p > lo_p)) hi_p = tmp_p;
        sound_s3m_instrument_init(s3m, n);
    }

    dRMemory_resize((__POINTER__)s3m, hi_p-(__POINTER__)s3m);
    sound_memory_free_all();
}
