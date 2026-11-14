#include "drally.h"
#include "drally_fonts.h"
#include "sfx.h"



static const char car_warning_text[2][5][60] = {
	[0] = {
		[0] = "",
		[1] = "      [Hold on to your reins{, you mad, motorized",
		[2] = "   berserker! They would mow you dead out there.",
		[3] = "     [Sign up here only when you have a Sentinel",
		[4] = "      [or something even wilder under your tail."
	},
	[1] = {
		[0] = "",
		[1] = "      [Hold on to your reins{, you mad, motorized",
		[2] = "   berserker! They would mow you dead out there.",
		[3] = "     [Sign up here only when you have a Wraith",
		[4] = "      [or something even wilder under your tail."
	}
};

// GET BETTER CAR WARNING 
void signup_better_car_warning(__DWORD__ car_tier){


	memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 170), MENU_W*200);
	ui_dialog_frame_draw(0x21, 0xb6, 0x244, 0x91, 1);

VESA101_16X16_FORMAT_PRINT(car_warning_text[car_tier][0], 60, 196);
        VESA101_16X16_FORMAT_PRINT(car_warning_text[car_tier][1], 60, 212);
        VESA101_16X16_FORMAT_PRINT(car_warning_text[car_tier][2], 60, 228);
        VESA101_16X16_FORMAT_PRINT(car_warning_text[car_tier][3], 60, 244);
        VESA101_16X16_FORMAT_PRINT(car_warning_text[car_tier][4], 60, 260);

	font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue.", MENU_XY(208, 295));
	VESA101_PRESENTSCREEN();
	dRally_Sound_pushEffect(0x1, SFX_LAUGHTER, 0, sfx_volume, 0x25500-0x1000, 0x8000);

	while(1){

		frame_tasks_and_multiplayer_poll();
	
		if(input_poll_key() != 0) break;
	}

	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 170), VESA101_ScreenBufferA, MENU_W*200);
	VESA101_PRESENTSCREEN();
}
