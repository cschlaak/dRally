#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "watcom106.h"


static void blit_sabotage_panel(__DWORD__ sourceOffset){

	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(328, 253), bpk_market1e+sourceOffset, 0x60, 0x60);
}

// MARKET SABOTAGE
void market_sabotage_panel_draw(void){

	char 		sabotagePriceText[0x28];
	int 		n;
	racer_t *	racers;
	racer_t *	player_racer;
	int 		player_idx;
	int 		leaderPoints;
	__DWORD__ 	marketState;


	racers = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racers[player_idx];
	leaderPoints = 0;

	n = -1;
	while(++n < 20){

		if((leaderPoints < (int)racers[n].points)&&(n != player_idx)) leaderPoints = racers[n].points;
	}

	marketState = market_item_available[3];

	if(marketState == 1){

		blit_sabotage_panel(0x6c00);

		market_item_info_box_draw(3);
		itoa_watcom106(PriceSabotage, sabotagePriceText+0x14, 10);
		strcat(strcpy(sabotagePriceText, "$"), sabotagePriceText+0x14);
		font_render_solid(sabotagePriceText, MENU_XY(font_text_width_solid(sabotagePriceText)+328, 335));
	}

	if(marketState == 0){

		blit_sabotage_panel(0x18c00);

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE != 0){

			market_out_of_stock_panel_draw();
		}
		else {
#endif // DR_MULTIPLAYER
			if(leaderPoints >= (int)player_racer->points){

				market_out_of_stock_panel_draw();
			}
			else {

				ui_dialog_frame_draw(144, 114, 384, 119, 1);
				VESA101_16X16_FORMAT_PRINT("[No sabotage. No way.",         170, 124);
				VESA101_16X16_FORMAT_PRINT("",                              170, 140);
				VESA101_16X16_FORMAT_PRINT("What? You crazy, man? Nobody",  170, 156);
				VESA101_16X16_FORMAT_PRINT("touches the Adversary's auto-", 170, 172);
				VESA101_16X16_FORMAT_PRINT("mobile and lives, nobody.",     170, 188);
				VESA101_16X16_FORMAT_PRINT("",                              170, 204);
			}
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}

	if(marketState == -1){

		blit_sabotage_panel(0xfc00);

		market_held_from_race_panel_draw();
	}
}
