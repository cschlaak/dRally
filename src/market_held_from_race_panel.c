#include "drally.h"
#include "drally_fonts.h"


void market_held_from_race_panel_draw(void){

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);

	VESA101_16X16_FORMAT_PRINT("[HELD FROM THIS RACE", 170, 124);
	VESA101_16X16_FORMAT_PRINT("", 170, 140);
	VESA101_16X16_FORMAT_PRINT("This item is always available in the", 170, 156);
	VESA101_16X16_FORMAT_PRINT("full version. Register now to get all", 170, 172);
	VESA101_16X16_FORMAT_PRINT("the dirty stuff in every race.", 170, 188);
	VESA101_16X16_FORMAT_PRINT("", 170, 204);
}
