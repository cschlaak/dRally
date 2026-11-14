#include "drally.h"
#include "sound_internal.h"
#include "draudio.h"
#include "drmemory.h"



__BYTE__ s3m_silence_sample[4] = {0};


static void sound_xm_sample_load(__POINTER__ smpl_d, xm_sample_t * smpl_h, __DWORD__ ins_idx, __DWORD__ ins_smpls){

	__DWORD__ 	n, smpl_bytes;
	void 	* isd_p, * isd_end_p, * isd_loop_p, * isd_loopend_p;
	__BYTE__ 	flags;
	int 	old;


	if(ins_smpls == 0){

		SampleLib_addSample(s3m_silence_sample, s3m_silence_sample+3, s3m_silence_sample, s3m_silence_sample+3, 0);
		SampleLib.samples_volume[ins_idx+1] = 0;
		SampleLib.samples_frequency[ins_idx+1] = 0;
	}
	else {

		flags = ((smpl_h->type&0x10)>>2)|(smpl_h->type&3);
		smpl_bytes = 1+!!(flags&4);
		isd_p = smpl_d;
		isd_end_p = smpl_d+smpl_h->size-smpl_bytes;
		isd_loop_p = smpl_d+smpl_h->loop_start-smpl_bytes;
		isd_loopend_p = smpl_d+smpl_h->loop_start+smpl_h->loop_length-smpl_bytes;
		if(smpl_h->loop_length == 0) flags &= 0xfc;

		old = 0;
		n = -1;
		if(flags&4){	// 16-bit samples

			while(++n < (smpl_h->size/2)){

				old += ((__WORD__ *)smpl_d)[n];
				((__WORD__ *)smpl_d)[n] = old;
			}
		}
		else {				//	8-bit samples

			while(++n < smpl_h->size){
				old += ((__BYTE__ *)smpl_d)[n];
				((__BYTE__ *)smpl_d)[n] = old^0x80;
			}
		}

		if(flags&3) isd_end_p = isd_loopend_p = (isd_end_p < isd_loopend_p) ? isd_end_p : isd_loopend_p;

		SampleLib.samples_volume[ins_idx+1] = smpl_h->volume<<0xa;
		SampleLib.samples_frequency[ins_idx+1] = sound_xm_period_to_frequency(XM_getPeriod(smpl_h->rel_note+0x31, smpl_h->finetune));
		SampleLib_addSample(isd_p, isd_end_p, isd_loop_p, isd_loopend_p, flags);
	}
}

void sound_xm_load_module(sound_mod_t * smod){

	__DWORD__ 				n;
	__POINTER__				hi_p;
	__POINTER__ 				xm_smpl_data_p;
	xm_instrument_t * 	xm_ins_p;
	xm_sample_t * 		xm_smpl_p;
	xm_t *				sfx_p;

	sfx_p = (xm_t *)smod->data;
	hi_p = (__POINTER__)sfx_p+smod->size-1;

	n = -1;
	while(++n < sfx_p->instrumentCount){
		
		xm_ins_p = XM_getInstrument(sfx_p, n);
		xm_smpl_p = XM_getInstrumentSamples(xm_ins_p);
		xm_smpl_data_p = XM_getInstrumentSamplesData(xm_ins_p);
		sound_xm_sample_load(xm_smpl_data_p, xm_smpl_p, n, xm_ins_p->n_samples);

		if(hi_p > xm_smpl_data_p) hi_p = xm_smpl_data_p;
	}

	dRMemory_resize((__POINTER__)sfx_p, hi_p-(__POINTER__)sfx_p);
}
