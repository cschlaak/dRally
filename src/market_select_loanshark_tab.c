#include "drally.h"
#include "sfx.h"



enum {
	MARKET_TAB_LOAN_SHARK = 0,
	MARKET_TAB_MINES = 1
};

// Select Loan Shark tab from Mines row.
void market_select_loanshark_tab(void){

	if(market_active_tab == MARKET_TAB_MINES){

		// Move cursor from Mines back to Loan Shark tab.
		dRally_Sound_pushEffect(0x1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
		market_active_tab = MARKET_TAB_LOAN_SHARK;
		market_loanshark_panel_draw();
		ui_copper_frame_clear(0xa, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0xa, 0x73, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
	}
}
