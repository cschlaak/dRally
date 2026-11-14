#include "drally.h"
#include "drmemory.h"
#include "bpk.h"



// Title Screen
void title_screen_show(void){

	__DWORD__ 	n;
	__POINTER__ encoded;
	size_t encoded_size;

	n = -1;
	while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);

	palette_load_by_name("startscr.pal");
	encoded = bpa_read_entry_alloc("MENU.BPA", "startscr.bpk", &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
	VESA101_PRESENTSCREEN();
	palette_fade_in();
	__WAIT_5();
}
