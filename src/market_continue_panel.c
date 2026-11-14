#include "drally.h"
#include "drally_fonts.h"



// MARKET CONTINUE INFO BOX MESSAGE
void market_continue_panel_draw(void){

	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(432, 253), bpk_bases4+0x9000, 0x60, 0x60);

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);

	VESA101_16X16_FORMAT_PRINT("[CONTINUE", 170, 124);
	VESA101_16X16_FORMAT_PRINT("", 170, 140);
	VESA101_16X16_FORMAT_PRINT("Exit the Underground Market and", 170, 156);
	VESA101_16X16_FORMAT_PRINT("enter the Race Sign-Up.", 170, 172);
	VESA101_16X16_FORMAT_PRINT("", 170, 188);
	VESA101_16X16_FORMAT_PRINT("Press [Esc{ for previous menu", 170, 204);

	frame96_blit(0x1b0, 0x10d, shop_car_anim_frame, bpk_contani);
}
