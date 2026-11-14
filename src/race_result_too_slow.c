#include "drally.h"
#include "drally_fonts.h"



// TOO SLOW
void race_result_too_slow_show(void){

	const int portrait_width = 0x68;
	const int portrait_height = 0x80;
	const int screen_row_stride = MENU_W;
	__BYTE__ 	pixel;

	ui_dialog_frame_draw(0x21, 0x83, 0x1f1, 0xe6, 1);

	for (int row_index = 0; row_index < portrait_height; row_index++) {
		for (int col_index = 0; col_index < portrait_width; col_index++) {
			if((pixel = bpk_spons1b[portrait_width*row_index+col_index]) != 0) {
				VESA101_ACTIVESCREEN_PTR[MENU_XY(45, 168)+screen_row_stride*row_index+col_index] = pixel;
			}
		}
	}

	VESA101_16X16_FORMAT_PRINT("", 161, 136);
	VESA101_16X16_FORMAT_PRINT("", 161, 152);
	VESA101_16X16_FORMAT_PRINT("[Too slow, no dough!", 161, 168);
	VESA101_16X16_FORMAT_PRINT("", 161, 184);
	VESA101_16X16_FORMAT_PRINT("Death Rally is for winners. You", 161, 200);
	VESA101_16X16_FORMAT_PRINT("totally lost this race. [All the", 161, 216);
	VESA101_16X16_FORMAT_PRINT("[bonus $$ you collected on the way", 161, 232);
	VESA101_16X16_FORMAT_PRINT("[are null and void.{ You get nothing,", 161, 248);
	VESA101_16X16_FORMAT_PRINT("get it? Zero, none, naught, nix,", 161, 264);
	VESA101_16X16_FORMAT_PRINT("nada, zilch. Next time, be better.", 161, 280);
	font_render_text(bpk_f_big3a, &font_props_big, "CONTINUE", MENU_XY(192, 316));
	kmap[0x1c] = 0;
	VESA101_PRESENTSCREEN();
	input_wait_for_continue();
}
