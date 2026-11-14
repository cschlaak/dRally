#include "drally.h"
#include "drmemory.h"
#include "bpk.h"
#include "drally_keyboard.h"



// LOAD SLIDE PALETTE
int slide_show_with_palette(const char * pal_name, const char * bpa_entry, int duration_frames){

	__BYTE__ 	scan;
	int 		n;
	__POINTER__ encoded;
	size_t encoded_size;


palette_load_by_name(pal_name);
	encoded = bpa_read_entry_alloc("MENU.BPA", bpa_entry, &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
        VESA101_PRESENTSCREEN();
        palette_fade_in();
        n = 0x3c*duration_frames;

	scan = 0;
	while(1){

		if(n <= 0) break;
		__VRETRACE_WAIT_FOR_START();
		scan = input_poll_key();
		n--;
		if(scan != 0) break;
	}

	palette_fade_out();

	if((scan == DR_SCAN_ENTER)||(scan == DR_SCAN_SPACE)||(scan == DR_SCAN_KP_ENTER)) return 0;
	if(scan != DR_SCAN_ERROR) return 1;

	return 0;
}
