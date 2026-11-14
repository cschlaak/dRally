#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"


void menu_palette_fade_transition_show(void){

	__DWORD__ 	fade_scale;
	int 		step;


	player_palette_apply();
	fade_scale = 0x640000;

	// fade out: 51 steps, 100% down to 0%
	step = 0x33;
	while(--step >= 0){

		timing_wait_one_frame();
		if(step%2 != 0) menu_tire_icon_spin_update(1);	// SPINNING TIRE ICON

		palette_scaled_set(palette_active, 0, 0x60, fade_scale);

		palette_scaled_set(palette_active, 0x80, 0x100, fade_scale);

		fade_scale -= 0x20000;
	}

	input_poll_char();
	input_poll_key();
	pre_race_transition_sequence_run(2);
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
	menu_box_draw(0, 0);
	menu_box_draw(1, 1);
	panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		font_render_text(bpk_f_sma3b, &font_props_small, "press   to enter chat mode", MENU_XY(35, 365));
		font_render_text(bpk_f_sma3a, &font_props_small, "F1", MENU_XY(89, 365));
	}
#endif // DR_MULTIPLAYER
	chatbox_render_minimized();
	VESA101_PRESENTSCREEN();
	player_palette_apply();
	fade_scale = 0;

	// fade in: 50 steps, 0% up to 98%
	step = -1;
	while(++step < 0x32){

		timing_wait_one_frame();
		if(step%2 != 0) menu_tire_icon_spin_update(1);	// SPINNING TIRE ICON

		palette_scaled_set(palette_active, 0, 0x60, fade_scale);

		palette_scaled_set(palette_active, 0x80, 0x100, fade_scale);

		fade_scale += 0x20000;
	}

	input_poll_char();
	input_poll_key();
}
