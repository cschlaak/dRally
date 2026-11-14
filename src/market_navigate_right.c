#include "drally.h"
#include "sfx.h"



enum {
	MARKET_TAB_LOAN_SHARK = 0,
	MARKET_TAB_MINES = 1,
	MARKET_TAB_SPIKED_BUMPERS = 2,
	MARKET_TAB_ROCKET_FUEL = 3,
	MARKET_TAB_SABOTAGE = 4,
	MARKET_TAB_CONTINUE = 5
};

static void present_market_tab_selection(int selectedX, int previousX){

	ui_copper_frame_clear(previousX, 0xf3, 0x6c, 0x72);
	ui_copper_frame_draw(selectedX, 0xf3, 0x6c, 0x72);
	VESA101_PRESENTSCREEN();
}

// MARKET CONTROL RIGHT
void market_navigate_right(void){
	int marketTab;

	marketTab = market_active_tab;

	if(marketTab < MARKET_TAB_CONTINUE){

		dRally_Sound_pushEffect(0x1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
	}

	switch(marketTab){
	case 1:
		market_active_tab = MARKET_TAB_SPIKED_BUMPERS;
		market_item_panel_draw(MARKET_SPIKED_BUMPERS);
		present_market_tab_selection(0x72, 0xa);
		return;
	case 2:
		market_active_tab = MARKET_TAB_ROCKET_FUEL;
		market_item_panel_draw(MARKET_ROCKET_FUEL);
		present_market_tab_selection(0xda, 0x72);
		return;
	case 3:
		market_active_tab = MARKET_TAB_SABOTAGE;
		market_sabotage_panel_draw();
		present_market_tab_selection(0x142, 0xda);
		return;
	case 4:
		market_active_tab = MARKET_TAB_CONTINUE;
		market_continue_panel_draw();
		present_market_tab_selection(0x1aa, 0x142);
		return;
	default:
		break;
	}
}
