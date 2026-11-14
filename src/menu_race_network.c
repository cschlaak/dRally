#include "drally.h"
#include "drally_structs_free.h"
#include "drally_keyboard.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"

static __DWORD__ mp_race_results_pending = 0;


#if defined(DR_MULTIPLAYER)
// Scale palette entries 0x00-0x5f and 0x80-0xff (16.16 fade, 0x640000 = 100%).
static void palette_fade_apply(__DWORD__ fade_scale){

	palette_scaled_set(palette_active, 0, 0x60, fade_scale);
	palette_scaled_set(palette_active, 0x80, 0x100, fade_scale);
}
#endif // DR_MULTIPLAYER


void menu_race_network_show(void){

	__DWORD__ 	selection;
#if defined(DR_MULTIPLAYER)
	__DWORD__ 	fade, volume, key;
	int 		label_cmp, answer;
	__BYTE__ 	confirmed;
#endif // DR_MULTIPLAYER
	char 	buffer[0x96];
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	while(1){

		chat_new_message_flag = 1;

#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE == 0)||(multiplayer_in_game == 0)){
#endif // DR_MULTIPLAYER

			memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);

#if defined(DR_MULTIPLAYER)
		}
		else {

			// fade out (palette and music) down to 0, 51 frames
			volume = 0xffdc;
			fade = 0x640000;
			menu_boxes[0].row_i = 1;
			VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
			player_palette_apply();

			while(1){

				timing_wait_one_frame();
				if(network_game_started != 0) dRally_Sound_setMasterVolume(volume);

				palette_fade_apply(fade);

				fade -= 0x20000;
				volume -= 0x51e;
			
				if(fade == 0xfffe0000) break;
			}

			memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
			panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);

			if(mp_race_results_pending == 0){

				font_render_text(bpk_f_sma3b, &font_props_small, "press   to enter chat mode", MENU_XY(35, 365));
				font_render_text(bpk_f_sma3a, &font_props_small, "F1", MENU_XY(89, 365));
			}

			chatbox_render_minimized();
		}
#endif // DR_MULTIPLAYER

		menu_box_draw(0, 0);
		menu_box_draw(2, 1);

#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE != 0)&&(multiplayer_in_game != 0)){

			if(mp_show_results != 0) multiplayer_results_table_draw();

			player_racer_idx = 0x13;
			VESA101_PRESENTSCREEN();
			player_palette_apply();

			if(network_game_started != 0) dRally_Sound_setPosition(sound_pos_cache);

			// fade back in, 50 frames
			fade = 0;
			volume = 0;
			while(1){

				timing_wait_one_frame();

				if(network_game_started != 0) dRally_Sound_setMasterVolume(volume);

				palette_fade_apply(fade);

				fade += 0x20000;
				volume += 0x51e;

				if(fade == 0x640000) break;
			}


			if((mp_race_results_pending == 1)&&(CONNECTION_TYPE != 2)){
					
				MULTIPLAYER_ACTIVE = 0;
				CONNECTION_TYPE = 0;
			}

			mp_race_results_pending = 0;
			multiplayer_race_active = 0;
			network_game_started = 0;
			chatbox_render_enabled = 1;
			multiplayer_in_game = 0;

			if(mp_show_results != 0){

				input_poll_key();
				input_poll_char();

				key = 0;
				while(1){

					if((key == DR_SCAN_ENTER)||(key == DR_SCAN_KP_ENTER)) break;
					key = input_poll_key();
					frame_tasks_and_multiplayer_poll();
					frame_tasks_and_multiplayer_poll();

					if(key == DR_SCAN_ESCAPE) break;
				}

				input_poll_key();
				input_poll_char();
				mp_show_results = 0;
				race_series_idx = 0;
				memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);
				menu_box_draw(0, 0);
				menu_box_draw(2, 1);
				VESA101_PRESENTSCREEN();
			}
		}
#endif // DR_MULTIPLAYER

		screen_transition_reset_and_present(0);
		
		selection = menu_selection_loop_run(2);
		switch(selection){
#if defined(DR_MULTIPLAYER)
		case 0:
			chat_new_message_flag = 0;
			label_cmp = strcmp( menu_row_labels[2][0], "Continue Current Game");
			if(label_cmp){

				// Initialize A New Game
				multiplayer_new_game_setup_show(label_cmp);
			}
			else {

				shop_main();
    			multiplayer_race_active = 1;
			}
			break;
		case 1:
			chat_new_message_flag = 0;

			if(strcmp(menu_row_labels[2][1], "Abort Current Game")){
				
				netgames_browser_loop_run();	// join an existing netgame
			}
			else {

				menu_box_draw(2, 0);
				ui_dialog_frame_draw(0xaa, 0xdc, 0x12c, 0x50, 1);
				font_render_text(bpk_f_sma3a, &font_props_small, "Abort current game?", MENU_XY(218, 228));
				answer = 1;
				confirmed = menu_yes_no_prompt_run(0xb4, 0x102, 1, &answer);

				if((answer != 0)&&(confirmed != 0)){

					strcat(strcat(strcpy(buffer, "-- "), player_racer->name), " aborted current netgame.");
					dRChatbox_push(buffer, 0);
					netpage_packet_write(buffer, 0x64, 0x14);
					chatbox_render_minimized();
					multiplayer_menu_setup_apply();
					multiplayer_in_game = 0;
					racers_roster_initialize();
				}
			}
			break;
#endif // DR_MULTIPLAYER
		case 2:		// NETWORK CONNECTION
			chat_new_message_flag = 0;
			menu_network_connection_toggle();
			break;
		case 3:		// PREVIOUS MENU
			menu_boxes[2].row_i = 0;
			selection = -1;

			while(menu_row_enabled[2][menu_boxes[2].row_i] == 0){

				if((int)menu_boxes[2].row_i >= (int)(menu_boxes[2].row_n-1)){

					menu_boxes[2].row_i = 0;
				}
				else {

					menu_boxes[2].row_i++;
				}
			}
			chat_new_message_flag = 0;
			break;
		default:
			break;
		}

		if(selection == -1) break;
	}
	
	chat_new_message_flag = 0;
}
