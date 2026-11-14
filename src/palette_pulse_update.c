#include "drally.h"
#include "drally_structs_free.h"

void palette_pulse_update(void){

	__DWORD__ 	r, g, b, n;

	n = -1;
	while(++n < 0x10){

		r = ((palette_original[0x10+n].r*palette_pulse_scale+0x8000)>>0x10)&0xff;
		g = ((palette_original[0x10+n].g*palette_pulse_scale+0x8000)>>0x10)&0xff;
		b = ((palette_original[0x10+n].b*palette_pulse_scale+0x8000)>>0x10)&0xff;

		__DISPLAY_SET_PALETTE_COLOR(b, g, r, 0x10+n);
	}

	if(palette_pulse_scale == 0x31) palette_pulse_dir = 1;
	if(palette_pulse_scale == 0x64) palette_pulse_dir = 0;

	palette_pulse_scale += 6*palette_pulse_dir-3;
}
