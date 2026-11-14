#include "drally.h"
#include "drally_fonts.h"


// SHOP WELCOME
void shop_welcome_panel_draw(void){

	ui_dialog_frame_draw(0x2d, 0x83, 0x1ca, 0xe6, 1);
	VESA101_16X16_FORMAT_PRINT("",                                              60, 141);
	VESA101_16X16_FORMAT_PRINT("[Welcome to The Shop",                          60, 157);
	VESA101_16X16_FORMAT_PRINT("",                                              60, 173);
	VESA101_16X16_FORMAT_PRINT("Zillions more miles to go. That junk of yours", 60, 189);
	VESA101_16X16_FORMAT_PRINT("is no juggernaut, she won't take you all",      60, 205);
	VESA101_16X16_FORMAT_PRINT("the way. [You need to gear up{, to upgrade,",   60, 221);
	VESA101_16X16_FORMAT_PRINT("make headlong headway, strive to stride,",      60, 237);
	VESA101_16X16_FORMAT_PRINT("stride to strive, evolve, improve, better,",    60, 253);
	VESA101_16X16_FORMAT_PRINT("best. [Buy & be one shining perfection.{",      60, 269);
	VESA101_16X16_FORMAT_PRINT("",                                              60, 285);
	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);
}
