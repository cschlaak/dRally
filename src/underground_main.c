#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"


static void continue_prompt_anim_update(void){

	frame96_blit(0x1b0, 0x10d, shop_car_anim_frame, bpk_contani);
	VESA101_PRESENTRECTANGLE(MENU_XY(432, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(432, 269), 0x60, 0x40);
	shop_car_anim_frame++;
	
	if((int)shop_car_anim_frame > 0x16) shop_car_anim_frame = 0;
}

// ___2ee78h
void underground_main(void){

	__DWORD__ 	quick_io_result;
	int 		should_exit_market;
	int 		leader_points, n;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		leader_points = 0;
		n = -1;
		while(++n < 0x14){

			if((leader_points < (int)racer_list[n].points)&&(n != player_idx)) leader_points = racer_list[n].points;
		}

		if(leader_points < (int)player_racer->points) market_item_available[3] = 0;
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	player_palette_apply();

	n = -1;
	while(++n < 0x33){

		timing_wait_one_frame();
		dRally_Sound_setMasterVolume(0x51e*(50-n));

		if(n%2) continue_prompt_anim_update();

		palette_scaled_set(palette_active, 0, 0x60, 0x20000*(50-n));
		palette_scaled_set(palette_active, 0x80, 0x100, 0x20000*(50-n));
	}

	sound_pos_cache = dRally_Sound_getPosition()&0xff00;
	dRally_Sound_setPosition(0x3100);
	market_active_tab = 5;
	market_screen_background_draw();

	if(underground_market_open == 0){
		
		ui_copper_frame_draw(426, 243, 108, 114);
	}
	else {
	
		underground_market_intro_panel();
	}

	VESA101_PRESENTSCREEN();
	player_palette_apply();

	n = -1;
	while(++n < 0x33){

		timing_wait_one_frame();
		dRally_Sound_setMasterVolume(0x51e*n);

		if(n%2){

			if(underground_market_open == 0){
				
				continue_prompt_anim_update();
			}
			else {
			
				cursor_animate_present(164, 321);
			}
		}

		palette_scaled_set(palette_active, 0, 0x60, 0x20000*n);
		palette_scaled_set(palette_active, 0x80, 0x100, 0x20000*n);
	}

	if(underground_market_open != 0){

		input_wait_for_continue();
		underground_market_open = 0;
		market_screen_background_draw();
		ui_copper_frame_draw(426, 243, 108, 114);
		VESA101_PRESENTSCREEN();
	}

	should_exit_market = 0;
	while((should_exit_market == 0)&&(exit_to_next_screen == 0)){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		
		if((int)shop_anim_delay > 0) shop_anim_delay--;

		switch(market_active_tab){
		case 0:
			if(shop_anim_delay == 1){
			
				market_loanshark_panel_draw();
				VESA101_PRESENTSCREEN();
			}
			break;
		case 1:
			if(shop_anim_delay == 1){
			
				market_item_panel_draw(MARKET_MINES);
				VESA101_PRESENTSCREEN();
			}
			break;
		case 2:
			if(shop_anim_delay == 1){
			
				market_item_panel_draw(MARKET_SPIKED_BUMPERS);
				VESA101_PRESENTSCREEN();
			}
			break;
		case 3:
			if(shop_anim_delay == 1){
			
				market_item_panel_draw(MARKET_ROCKET_FUEL);
				VESA101_PRESENTSCREEN();
			}
			break;
		case 4:
			if(shop_anim_delay == 1){

				market_sabotage_panel_draw();
				VESA101_PRESENTSCREEN();
			}
			break;
		case 5:
			continue_prompt_anim_update();
			break;
		default:
			break;
		}

		switch(input_poll_key()){
		case DR_SCAN_ESCAPE:
			should_exit_market = -1;
			sound_restore_flag = 1;
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			underground_market_action_handle();
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_KP_8:
		case DR_SCAN_UP:
			market_select_loanshark_tab();
			break;
		case DR_SCAN_KP_4:
		case DR_SCAN_LEFT:
			market_navigate_left();
			break;
		case DR_SCAN_KP_6:
		case DR_SCAN_RIGHT:
			market_navigate_right();
			break;
		case DR_SCAN_KP_2:
		case DR_SCAN_DOWN:
			market_select_mines_tab();
			break;
		default:
			break;
		}

		quick_io_result = savegame_quick_io();

		if((int)quick_io_result > 0){
		
			memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*267);
			market_screen_background_draw();
			player_palette_apply();

			palette_scaled_set(palette_active, 0x20, 0x100, 0x640000);

			ui_copper_frame_clear(426, 243, 108, 114);
			ui_copper_frame_clear(10, 115, 108, 114);
			ui_copper_frame_clear(10, 243, 108, 114);
			ui_copper_frame_clear(114, 243, 108, 114);
			ui_copper_frame_clear(218, 243, 108, 114);
			ui_copper_frame_clear(322, 243, 108, 114);

			switch(market_active_tab){
			case 0:
				ui_copper_frame_draw(10, 115, 108, 114);
				market_loanshark_panel_draw();
				break;
			case 1:
				ui_copper_frame_draw(10, 243, 108, 114);
				market_item_panel_draw(MARKET_MINES);
				break;
			case 2:
				ui_copper_frame_draw(114, 243, 108, 114);
				market_item_panel_draw(MARKET_SPIKED_BUMPERS);
				break;
			case 3:
				ui_copper_frame_draw(218, 243, 108, 114);
				market_item_panel_draw(MARKET_ROCKET_FUEL);
				break;
			case 4:
				ui_copper_frame_draw(322, 243, 108, 114);
				market_sabotage_panel_draw();
				break;
			case 5:
				ui_copper_frame_draw(426, 243, 108, 114);
				market_continue_panel_draw();
				break;
			default:
				break;
			}

			panel_background_with_bars_draw(0, 371, 639, 109);

#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0){

				font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
				font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
			}
#endif // DR_MULTIPLAYER

			chatbox_render_minimized();
			VESA101_PRESENTSCREEN();
			memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
			
			switch(quick_io_result){
			case 1:	message_box_wait_for_key("Game Saved.");
				break;
			case 2:	message_box_wait_for_key("Game Loaded.");
				break;
			case 3:	message_box_wait_for_key("Game not found.");
				break;
			default:
				break;
			}

			memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_ScreenBufferA, MENU_W*MENU_H);
			VESA101_PRESENTSCREEN();
		}

#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE != 0)&&(multiplayer_in_game != 0)) should_exit_market = -1;
#endif // DR_MULTIPLAYER
	}

	exit_to_next_screen = 1;

	if(multiplayer_in_game == 0){
		
		if(return_from_underground == 0){

			player_palette_apply();

			n = -1;
			while(++n < 0x33){

				timing_wait_one_frame();

				if(should_exit_market == -1){

					if((n%2)&&(market_active_tab == 5)) continue_prompt_anim_update();
					dRally_Sound_setMasterVolume(0x51e*(50-n));
				}

				palette_scaled_set(palette_active, 0, 0x60, 0x20000*(50-n));
				palette_scaled_set(palette_active, 0x80, 0x100, 0x20000*(50-n));
			}
		}
	}
	else {

		network_game_started = 1;
	}
}
