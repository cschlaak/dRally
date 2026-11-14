#include "drally.h"
#include "watcom106.h"

// One item's picture (0x60 x 0x60) from MARKET1E.BPK onto its place in the market.
static void blit_market_panel(int item, __DWORD__ source_offset){

	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(16, 253)+0x68*item, bpk_market1e+source_offset, 0x60, 0x60);
}
/*
	The underground market's panel of one item (MARKET_MINES,
	MARKET_SPIKED_BUMPERS, MARKET_ROCKET_FUEL): its picture and price while
	it can be bought (market_item_available[] 1), sold out (0) or held back
	from this race (-1). MARKET1E.BPK has the three pictures of each state
	side by side, 0x2400 bytes apiece.
*/
void market_item_panel_draw(int item){

	static const __DWORD__ * const prices[3] = { &PriceMines, &PriceSpikedBumpers, &PriceRocketFuel };
	__DWORD__ 	panel_state;
	char 		price_digits[0x28];
	char * 		formatted_price;

	panel_state = market_item_available[item];
	formatted_price = price_digits+0x14;

	if(panel_state == 1){

		blit_market_panel(item, 0x2400*item);

		market_item_info_box_draw(item);
		itoa_watcom106(*prices[item], price_digits, 0xa);
		strcpy(formatted_price, "$");
		strcat(formatted_price, price_digits);
		font_render_solid(formatted_price, MENU_XY(font_text_width_solid(formatted_price)+0x68*item+16, 335));
	}
	else if(panel_state == 0){

		blit_market_panel(item, 0x12000+0x2400*item);

		market_out_of_stock_panel_draw();
	}
	else if(panel_state == 0xffffffff){

		blit_market_panel(item, 0x9000+0x2400*item);

		market_held_from_race_panel_draw();
	}
}
