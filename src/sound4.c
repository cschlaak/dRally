#include "drally.h"
#include "sound_internal.h"
#include "drmemory.h"

#define SAMPLELIB_NEW		0
#define SAMPLELIB_RESAMPLE		1





// Samples 16-bit > 8-bit 
void sound_samples_convert_16to8(void){

	__DWORD__ 	size, m, n;
    __POINTER__ isd_p, isd_end_p, isd_loop_p, isd_loopend_p;
    __BYTE__    flags;
    __POINTER__  bp;
    int     isd_length, old_n_samples, new_offset;

	size = (__DWORD__)(SampleLib.write_p-SampleLib.data_alloc);
	bp = dRMemory_alloc(size);
	memcpy(bp, SampleLib.data_alloc, size);
	new_offset = (int)(bp-SampleLib.data_alloc);
	old_n_samples = SampleLib.n_samples;

	if(SampleLib.data_alloc != 0){
			
		dRMemory_free(SampleLib.data_alloc);
		SampleLib.data_alloc = 0;
	}

	SampleLib_init(size, old_n_samples, SAMPLELIB_RESAMPLE);

	n = -1;
    while(++n < (__DWORD__)old_n_samples){

        isd_p           = SampleLib.samples[n].start_p+new_offset;
        isd_end_p       = SampleLib.samples[n].end_p+new_offset;
        isd_loop_p      = SampleLib.samples[n].loopstart_p+new_offset;
        isd_loopend_p   = SampleLib.samples[n].loopend_p+new_offset;
        flags           = SampleLib.samples[n].flags;

        if(flags&4){
                
            isd_length = (int)((isd_end_p-isd_p+2)/2);

            m = -1;
            while(++m < (__DWORD__)isd_length) ((__BYTE__ *)isd_p)[m] = (((__WORD__ *)isd_p)[m]>>8)^0x80;

            isd_end_p = isd_p+(isd_end_p-isd_p)/2;
            isd_loop_p = isd_p+(isd_loop_p-isd_p)/2;
            isd_loopend_p = isd_p+(isd_loopend_p-isd_p)/2;
            flags &= 0xfb;
        }

        SampleLib_addSample(isd_p, isd_end_p, isd_loop_p, isd_loopend_p, flags);
	}

	dRMemory_free(bp);
	SampleLib.data_alloc = dRMemory_resize(SampleLib.data_alloc, SampleLib.write_p-SampleLib.data_alloc); 
}
