#include "drally.h"
#include "drmemory.h"
#include "bpk.h"
#include "drally_structs_free.h"





void menu_credits_sequence_run(void){

	int 	frame;
	__POINTER__ encoded;
	size_t encoded_size;


	memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	player_palette_apply();

	// Fade out to black before showing static credit screens.
	frame = -1;
	while(++frame <= 0x32){

		timing_wait_one_frame();
		if((0x32-frame)%2) menu_tire_icon_spin_update(0);	// SPINNING TIRE ICON

		palette_scaled_set(palette_active, 0, 0x100, 0x20000*(0x32-frame));
	}

	palette_load_by_name("credit1.pal");
	encoded = bpa_read_entry_alloc("MENU.BPA", "credit1.bpk", &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
	VESA101_PRESENTSCREEN();
	palette_fade_in();
	while(!input_poll_key());
	palette_fade_out();
	palette_load_by_name("credit2.pal");
	encoded = bpa_read_entry_alloc("MENU.BPA", "credit2.bpk", &encoded_size);
	bpk_decode2_safe(VESA101_ACTIVESCREEN_PTR, 0x4b000, encoded, encoded_size);
	dRMemory_free(encoded);
	VESA101_PRESENTSCREEN();
	palette_fade_in();
	while(!input_poll_key());
	palette_fade_out();
	player_palette_apply();
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_ScreenBufferA, MENU_W*MENU_H);
	VESA101_PRESENTSCREEN();

	frame = -1;
	while(++frame <= 0x32){

		timing_wait_one_frame();
		if(frame%2) menu_tire_icon_spin_update(0);	// SPINNING TIRE ICON

		palette_scaled_set(palette_active, 0, 0x100, 0x20000*frame);
	}
}
