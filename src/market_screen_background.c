#include "drally.h"


// MARKET BACKGROUND
void market_screen_background_draw(void){

	__BYTE__ * active_screen;
	__BYTE__ * market_header_source;


	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 92), VESA101_BACKGROUND+MENU_XY(0, 92), MENU_W*271);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		market_header_source = bpk_blacktx2;
	}
	else {
#endif // DR_MULTIPLAYER
		market_header_source = bpk_blacktx1;
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	active_screen = VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 92);
	menu_blit_transparent(active_screen, market_header_source, MENU_W, 0x10);

	panel_player_status_draw();
	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(16, 125), bpk_dealer2b, 0x60, 0x60);
	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(432, 253), bpk_bases4+0x9000, 0x60, 0x60);

	market_item_panel_draw(MARKET_MINES);
	market_item_panel_draw(MARKET_SPIKED_BUMPERS);
	market_item_panel_draw(MARKET_ROCKET_FUEL);
	market_sabotage_panel_draw();
	market_continue_panel_draw();
}
