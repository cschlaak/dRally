#include "drally.h"
#include "drally_structs_free.h"

static __DWORD__ frame_counter = 0;

void frame_palette_cycle_and_hotkeys(void){

	__DWORD__ 	r, g, b, shade;
	const __DWORD__ palette_base = 0xc0;
	const __DWORD__ palette_span = 0x20;

	if(kmap[0x58] != 0) screenshot_save_pcx();

	frame_counter++;
	timing_wait_one_frame();
	palette_pulse_update();

	if((frame_counter%70) == 1){

		copper_palette_scroll--;
		copper_palette_scroll &= 0x1ff;

		/* Rebuild the animated 32-color gradient used by the frame effects. */
		shade = -1;
		while(++shade < palette_span){

			r = shade*((rgb24_t *)pal_bgcop)[copper_palette_scroll].r/64;
			g = shade*((rgb24_t *)pal_bgcop)[copper_palette_scroll].g/64;
			b = shade*((rgb24_t *)pal_bgcop)[copper_palette_scroll].b/64;

			__DISPLAY_SET_PALETTE_COLOR(b, g, r, palette_base+shade);
		}
	}
}
