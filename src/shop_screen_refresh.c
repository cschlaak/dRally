#include "drally.h"
#include "drally_structs_fixed.h"


void shop_screen_refresh(void){

	const int header_height_rows = 0x10;
	const int screen_width_bytes = MENU_W;
	const int header_screen_y = 0x5c;
	__BYTE__ 	pixel;
	__BYTE__ * 	header_image;
	racer_t * 	racer_list;
	racer_t * 	player_racer;

	racer_list = racers_table;
	player_racer = &racer_list[player_racer_idx];
	header_image = bpk_shoptxt1;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) header_image = bpk_shoptxt2;
#endif // DR_MULTIPLAYER

	for(int row_index = 0; row_index < header_height_rows; row_index++){

		for(int col_index = 0; col_index < screen_width_bytes; col_index++){

			pixel = header_image[MENU_XY(col_index, row_index)];
			if(pixel != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(col_index, row_index+header_screen_y)] = pixel;
		}
	}

	panel_player_status_draw();

	if((career_first_run == 0)
		&&(race_count_in_series != 3)
		&&(inconceivable_event_pending != 1)
		&&(reaper_event_pending != 1)
		&&(job_steroids_result == 0)
		&&(job_hitman_result == 0)
		&&(player_racer->loanshark_counter != 4)) ui_copper_frame_draw(426, 243, 108, 114);

	shop_car_market_panel_draw();
	shop_upgrade_panel_draw(UPGRADE_ENGINE, 0);
	shop_upgrade_panel_draw(UPGRADE_TIRE, 0);
	shop_upgrade_panel_draw(UPGRADE_ARMOR, 0);
	shop_repair_panel_draw();
	shop_continue_panel_draw();
}
