#include "drally.h"
#include "drally_fonts.h"



// LAPPED
void race_result_lapped_show(void){

	const int portrait_width = 104;
	const int portrait_height = 128;
	const int screen_row_stride = MENU_W;
	__BYTE__ 	pixel;

	ui_dialog_frame_draw(33, 131, 482, 230, 1);

	for (int row_index = 0; row_index < portrait_height; row_index++) {
		for (int col_index = 0; col_index < portrait_width; col_index++) {
			if((pixel = bpk_spons1b[portrait_width*row_index+col_index]) != 0) {
				VESA101_ACTIVESCREEN_PTR[screen_row_stride*(168+row_index)+(45+col_index)] = pixel;
			}
		}
	}

	VESA101_16X16_FORMAT_PRINT("",                                      161, 136);
	VESA101_16X16_FORMAT_PRINT("",                                      161, 152);
	VESA101_16X16_FORMAT_PRINT("[You were lapped, you loser!",          161, 168);
	VESA101_16X16_FORMAT_PRINT("",                                      161, 184);
	VESA101_16X16_FORMAT_PRINT("The pain, the humiliation! Your stunt", 161, 200);
	VESA101_16X16_FORMAT_PRINT("made me the laughing stock of the",     161, 216);
	VESA101_16X16_FORMAT_PRINT("races. What were you trying to do,",    161, 232);
	VESA101_16X16_FORMAT_PRINT("mimic slow-motion? No one is going",    161, 248);
	VESA101_16X16_FORMAT_PRINT("to take me seriously after this.",      161, 264);
	VESA101_16X16_FORMAT_PRINT("[No money or points awarded.",          161, 280);
	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);
}
