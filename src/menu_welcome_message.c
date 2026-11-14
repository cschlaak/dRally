#include "drally.h"
#include "drally_fonts.h"


void menu_welcome_message_show(void){

	ui_dialog_frame_draw(0x2d, 0x83, 0x1ca, 0xe6, 1);

	VESA101_16X16_FORMAT_PRINT("", 60, 141);
	VESA101_16X16_FORMAT_PRINT("[Welcome to Death Rally.", 60, 157);
	VESA101_16X16_FORMAT_PRINT("", 60, 173);
	VESA101_16X16_FORMAT_PRINT("The race is on, in [Death Rally{, where life is", 60, 189);
	VESA101_16X16_FORMAT_PRINT("short & hot, fast & deadly. Watch the road,", 60, 205);
	VESA101_16X16_FORMAT_PRINT("hear the rumble. [Start out easy{, get the", 60, 221);
	VESA101_16X16_FORMAT_PRINT("feel of it. But remember: by the rules or", 60, 237);
	VESA101_16X16_FORMAT_PRINT("fry the rules, [play to win{. 'nuff said. Now", 60, 253);
	VESA101_16X16_FORMAT_PRINT("[ride your machine{, your motor-war-chariot.", 60, 269);
	VESA101_16X16_FORMAT_PRINT("", 60, 285);
	font_print_at_xy(FONT_BIG3A, "CONTINUE", 0xc0, 0x13c);
}
