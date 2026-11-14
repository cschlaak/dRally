#include "drally.h"
#include "drally_fonts.h"


// NO MONEY TO REPAIR
void race_result_no_repair_money_show(void){

	const int portrait_width = 0x68;
	const int portrait_height = 0x80;
	const int screen_row_stride = MENU_W;
	__BYTE__ 	pixel;


	ui_dialog_frame_draw(0x21, 0x83, 0x1e2, 0xe6, 1);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		for (int row_index = 0; row_index < portrait_height; row_index++) {

			for (int col_index = 0; col_index < portrait_width; col_index++) {

				if((pixel = bpk_event_2[portrait_width*row_index+col_index]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(45, 168)+screen_row_stride*row_index+col_index] = pixel;
			}
		}

		VESA101_16X16_FORMAT_PRINT("",                                    161, 136);
		VESA101_16X16_FORMAT_PRINT("",                                    161, 152);
		VESA101_16X16_FORMAT_PRINT("[It ain't over till I say so!",       161, 168);
		VESA101_16X16_FORMAT_PRINT("",                                    161, 184);
		VESA101_16X16_FORMAT_PRINT("So they think they got you beaten,",  161, 200);
		VESA101_16X16_FORMAT_PRINT("eh? I think that this car-wreck has", 161, 216);
		VESA101_16X16_FORMAT_PRINT("only made you stronger, iron",        161, 232);
		VESA101_16X16_FORMAT_PRINT("tempered, wicked. So [get back out",  161, 248);
		VESA101_16X16_FORMAT_PRINT("[there{ and let them find out to",    161, 264);
		VESA101_16X16_FORMAT_PRINT("their cost. [This one's on me.",      161, 280);
	}
	else {
#endif // DR_MULTIPLAYER
		VESA101_16X16_FORMAT_PRINT("",                                                  60, 141);
		VESA101_16X16_FORMAT_PRINT("[End of the road, driver.",                         60, 157);
		VESA101_16X16_FORMAT_PRINT("",                                                  60, 173);
		VESA101_16X16_FORMAT_PRINT("[This then is how it ends{, not with a bang, but",  60, 189);
		VESA101_16X16_FORMAT_PRINT("with a whimper. You had your shot at glory",        60, 205);
		VESA101_16X16_FORMAT_PRINT("road, but [you blew it{. Life is hard and all",     60, 221);
		VESA101_16X16_FORMAT_PRINT("that. In [Death Rally{, you get only one go, only", 60, 237);
		VESA101_16X16_FORMAT_PRINT("the best can make it. But look at the bright",      60, 253);
		VESA101_16X16_FORMAT_PRINT("side, at least you lived to tell the tale.",        60, 269);
		VESA101_16X16_FORMAT_PRINT("",                                                  60, 285);
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);
	kmap[0x1c] = 0;
}
