#include "drally.h"
#include "drally_structs_free.h"

void race_fadeout_audio_palette(void){

	int 	m, n;

	DISPLAY_GET_PALETTE((__POINTER__)race_palette);

	m = 40;
	while(m >= 0){

		n = -1;
		while(++n < 0x100){

			__DISPLAY_SET_PALETTE_COLOR(
				(int)(((double)m/40.0)*(double)race_palette[n].b),
				(int)(((double)m/40.0)*(double)race_palette[n].g),
				(int)(((double)m/40.0)*(double)race_palette[n].r),
				n);
		}

		timing_wait_one_frame();
		dRally_Sound_setMasterVolume((int)(1638.4*(double)m));
		m--;
	}
}
