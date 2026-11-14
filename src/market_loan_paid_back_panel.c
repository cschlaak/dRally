#include "drally.h"
#include "drally_fonts.h"


void market_loan_paid_back_panel_draw(void){

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);

	VESA101_16X16_FORMAT_PRINT("[Loan paid back.", 170, 124);
	VESA101_16X16_FORMAT_PRINT("", 170, 140);
	VESA101_16X16_FORMAT_PRINT("It's all here. I knew right from", 170, 156);
	VESA101_16X16_FORMAT_PRINT("the start that I could trust you.", 170, 172);
	VESA101_16X16_FORMAT_PRINT("Let's do this again anytime.", 170, 188);
	VESA101_16X16_FORMAT_PRINT("", 170, 204);
}
