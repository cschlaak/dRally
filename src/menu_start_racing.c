#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"

#if defined(DR_CDCHECK)
#include "drally_keyboard.h"
#include "sfx.h"
#endif // DR_CDCHECK


static void menu_start_racing_loop(void){

	int 		selection, confirmed;
	__DWORD__ 	answer, player_color;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;
		
		
	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	multiplayer_race_active = 0;

	while(1){

		if(return_from_underground) return;
		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 92), VESA101_BACKGROUND+MENU_XY(0, 92), MENU_W*275);
		menu_box_draw(0, 0);
		menu_box_draw(1, 1);
		screen_transition_reset_and_present(0);

		selection = menu_selection_loop_run(1);
		if(selection == -1) return;

		switch(selection){
		case 0: // START A NEW GAME / ENTER THE SHOP
			if(strcmp(menu_row_labels[1][0], "Start A New Game") == 0){

				menu_box_draw(1, 0);

				if(player_profile_setup_dialog_run(1)){
					
					menu_row_enabled[0][1] = 0;
					menu_row_enabled[1][1] = 1;
					menu_row_enabled[1][2] = 1;
					menu_row_enabled[1][4] = 1;
					signup_tier2_offered = 1;
					signup_tier1_offered = 1;
					underground_market_open = 1;
					career_first_run = 1;
					player_color = player_racer->color;
					racers_roster_initialize();
					player_racer->color = player_color;
					palette_upload_full();
					new_game_first_race = 1;
					menu_row_enabled[1][1] = 1;  
					strcpy(menu_row_labels[0][0], "Continue Racing");
					strcpy(menu_row_labels[1][0], "Enter The Shop");
					shop_main();
    				multiplayer_race_active = 1;
				}
			}
			else {

				shop_main();
    			multiplayer_race_active = 1;
			}
			break;
		case 1: // END CURRENT GAME
			menu_box_draw(1, 0);
			ui_dialog_frame_draw(0xaa, 0xdc, 0x12c, 0x50, 1);
			font_print_at_xy(FONT_SMA3A, "End current game?", 232, 228);
			confirmed = 1;
			answer = menu_yes_no_prompt_run(0xb4, 0x102, 1, &confirmed)&0xff;

			if(confirmed&&answer){
				
				menu_row_enabled[0][1] = 1;
				menu_row_enabled[1][1] = 0;
				menu_row_enabled[1][2] = 0;
				menu_row_enabled[1][4] = 0;
				signup_tier2_offered = 0;
				signup_tier1_offered = 0;
				strcpy(menu_row_labels[1][0], "Start A New Game");
				underground_market_open = 0;
				career_first_run = 0;
				strcpy(menu_row_labels[0][0], "Start Racing");
				racers_roster_initialize();
				palette_upload_full();
				new_game_first_race = 1;
				menu_boxes[1].row_i = 0;
			}
			break;
		case 2: // SEE CURRENT STATISTICS
			menu_palette_fade_transition_show();
			break;
		case 3:	// LOAD GAME
			if(savegame_load_menu_show()){
				
				shop_main();
    			multiplayer_race_active = 1;
			}
			break;
		case 4: // SAVE GAME
			savegame_save_menu_show();
			break;
		case 5: // PREVIOUS MENU
			menu_boxes[1].row_i = 0;
			while(menu_row_enabled[1][menu_boxes[1].row_i] == 0){

				if((int)menu_boxes[1].row_i >= (int)(menu_boxes[1].row_n-1)){

					menu_boxes[1].row_i = 0;
				}
				else {

					menu_boxes[1].row_i++;
				}
			}
			return;
		default:
			break;
		}
	}
}

// START RACING
void menu_start_racing_show(void){

#if defined(DR_CDCHECK)
	__BYTE__ 	scan;

	if(cdcheck_data_file_validate()){
#endif // DR_CDCHECK
		menu_start_racing_loop();
#if defined(DR_CDCHECK)
	}
	else {
			
		menu_box_draw(0, 0);
		ui_dialog_frame_draw(78, 175, 0x1e4, 0x61, 1);
		font_print_at_xy(FONT_SMA3A, "Please insert Death Rally to CD-ROM drive!", 118, 193);
		font_print_at_xy(FONT_BIG3A, "CONTINUE", 244, 225);
		cursor_animate_present(218, 231);
		VESA101_PRESENTSCREEN();

		while(1){

			dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
			input_poll_key();
			input_poll_char();
			scan = 0;

			while(1){

				if((scan == DR_SCAN_ENTER)||(scan == DR_SCAN_KP_ENTER)) break;
				scan = input_poll_key();
				frame_tasks_and_multiplayer_poll();
				frame_tasks_and_multiplayer_poll();
				cursor_animate_present(218, 231);
				if(scan == DR_SCAN_ESCAPE) break;
			}

			input_poll_key();
			input_poll_char();
			if(cdcheck_data_file_validate()) break;
			if(scan == DR_SCAN_ESCAPE) break;
		}

		if(scan != DR_SCAN_ESCAPE) menu_start_racing_loop();
	}
#endif // DR_CDCHECK
}
