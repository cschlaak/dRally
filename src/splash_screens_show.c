#include "drally.h"
#include "drmemory.h"
#include "bpk.h"



void splash_screens_show(void){

	__DWORD__ 	n;
	__POINTER__ encoded;
	size_t encoded_size;

	n = -1;
	while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);

	palette_load_by_name("apogee.pal");
	encoded = bpa_read_entry_alloc("MENU.BPA", "apogee.bpk", &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
	VESA101_PRESENTSCREEN();
	palette_fade_in();
	n = -1;
	while((++n < 0xb4)&&!(n&&input_poll_key())) timing_wait_one_frame();
	palette_fade_out();

	palette_load_by_name("gtlogo4.pal");
	encoded = bpa_read_entry_alloc("MENU.BPA", "gtlogo4.bpk", &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
	VESA101_PRESENTSCREEN();
	palette_fade_in();
	n = -1;
	while((++n < 0xb4)&&!(n&&input_poll_key())) timing_wait_one_frame();
	palette_fade_out();

	palette_load_by_name("remedy.pal");
	encoded = bpa_read_entry_alloc("MENU.BPA", "remedy.bpk", &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
	VESA101_PRESENTSCREEN();
	palette_fade_in();
	n = -1;
	while((++n < 0xb4)&&!(n&&input_poll_key())) timing_wait_one_frame();
	palette_fade_out();  
}
