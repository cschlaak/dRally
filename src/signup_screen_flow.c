#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"
#include "sfx.h"





// SIGNUP SCREEN
void signup_screen_show(void){

	__DWORD__ 	slot, racer;
	char 		text[0x3c];
	char 		rank_str[0x14];
	char 		name_upper[0x14];
	__BYTE__ 	racer_taken[0x14];
	__BYTE__ 	race_racers[4];
	int 		done;
	int 	x, y, i, j, k, n, n2, n3, n4;
	__BYTE__ 		px;
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	int 			player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	race_difficulty_idx = -1;
	signup_candidates_randomize();

	palette_scaled_set(palette_active, 0xb0, 0xb7, 0x640000);

	memcpy(VESA101_DefaultScreenBufferA, VESA101_BACKGROUND, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	memcpy(VESA101_DefaultScreenBufferA+MENU_XY(0, 103), VESA101_BACKGROUND+MENU_XY(0, 103), MENU_W*260);
	signup_cards_draw();

	if(career_first_run == 0) ui_copper_frame_draw(0xa0*race_position_idx+0x16, 0x76, 0x94, 0x84);
	if(career_first_run != 0) menu_welcome_message_show();

	screen_transition_reset_and_present(1);

	if(career_first_run != 0){

		input_wait_for_continue();
		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 103), VESA101_BACKGROUND+MENU_XY(0, 103), MENU_W*260);
		signup_cards_draw();
		ui_copper_frame_draw(0xa0*race_position_idx+0x16, 0x76, 0x94, 0x84);
		VESA101_PRESENTSCREEN();
	}

	done = 0;

	while(1){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		race_signup_randomize(0x4b);

		switch(input_poll_key()){
		case DR_SCAN_ESCAPE:
			while(1){

				race_signup_randomize(1);
				if((race_schedule[3] >= 4)&&(race_schedule[4] >= 4)&&(race_schedule[5] >= 4)) break;
			}

			done = 0;
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			if((race_position_idx != 1)||(race_position_idx != signup_tier1_offered)||((int)player_racer->car >= 2)){

				if((race_position_idx != 2)||(signup_tier2_offered != 1)||((int)player_racer->car >= 4)){

					if(race_schedule[race_position_idx+3] >= 4){

						dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);

						while(1){

							race_signup_randomize(1);
							if((race_schedule[3] >= 4)&&(race_schedule[4] >= 4)&&(race_schedule[5] >= 4)) break;
						}

						done = 0;
					}
					else {

						dRally_Sound_pushEffect(1, SFX_SIGNUP_BRAKES, 0, sfx_volume, 0x28000, 0x8000);
						slot = race_schedule[race_position_idx+3];

						j = -1;
						while(++j < 2){

							i = -1;
							while(++i < 0x88){

								if((px = bpk_signline[0x88*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(0xa0*race_position_idx+i+27, 0x12*(slot+1)+j+262)] = px;
							}
						}

						itoa_watcom106(player_racer->rank, rank_str, 0xa);
						strcpy(text, "");
						if(strlen(rank_str) < 2) strcat(text, " ");
						strcat(strcat(strcat(text, rank_str), "."), strupr_watcom106(strcpy(name_upper, player_racer->name)));
						slot = race_schedule[race_position_idx+3];

						x = MENU_XY(0xa0*race_position_idx+34, 0x12*(slot+1)+256);
						y = x/MENU_W;
						x = x%MENU_W;
						font_print_at_xy(FONT_MED1A, text, x, y);
						slot = race_schedule[race_position_idx+3];
						race_difficulty_idx = race_position_idx;
						race_finish_order[4*race_position_idx+slot] = player_idx;
						race_schedule[race_position_idx+3]++;
						player_race_slot = slot;
						VESA101_PRESENTSCREEN();

						while(1){

							frame_tasks_and_multiplayer_poll();
							frame_tasks_and_multiplayer_poll();
							race_signup_randomize(3);
							if((race_schedule[3] >= 4)&&(race_schedule[4] >= 4)&&(race_schedule[5] >= 4)) break;
						}

						// sort each race's four entrants by descending racer index
						n2 = -1;
						while(++n2 < 3){

							memset(racer_taken, 0, 0x14);
							race_racers[0] = race_finish_order[4*n2];
							race_racers[1] = race_finish_order[4*n2+1];
							race_racers[2] = race_finish_order[4*n2+2];
							race_racers[3] = race_finish_order[4*n2+3];

							n3 = -1;
							while(++n3 < 4){

								k = 0;
								while(1){

									n = race_racers[k];
									k++;
									if(racer_taken[n] == 0) break;
								}

								racer = race_racers[1];
								if(((int)racer > n)&&(racer_taken[racer] == 0)) n = racer;

								racer = race_racers[2];
								if(((int)racer > n)&&(racer_taken[racer] == 0)) n = racer;

								racer = race_racers[3];
								if(((int)racer > n)&&(racer_taken[racer] == 0)) n = racer;

								racer_taken[n] = 1;
								race_finish_order[4*n2+n3] = n;
								if(player_idx == n) player_race_slot = n3;
							}
						}

						if(!sabotage_event_check()&&!signup_special_event_offer()){	// NO_SABOTAGE && NO_EVENTS

							n = 0;
							while(1){

								frame_tasks_and_multiplayer_poll();
								n++;
								if((input_poll_key() != 0)||(n >= 280)) break;
							}
						}

						done = 1;
						race_prepare_to_race_show(4);
						exit_to_next_screen = 1;
					}
				}
				else {

					signup_better_car_warning(signup_tier2_offered);
					signup_tier2_offered = 0;
				}
			}
			else {

				signup_better_car_warning(0);
				signup_tier1_offered = 0;
			}
			break;
		case DR_SCAN_KP_4:
		case DR_SCAN_LEFT:
			if((int)race_position_idx > 0){

				dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
				ui_copper_frame_clear(0xa0*race_position_idx+0x16, 0x76, 0x94, 0x84);
				race_position_idx--;
				ui_copper_frame_draw(0xa0*race_position_idx+0x16, 0x76, 0x94, 0x84);
				VESA101_PRESENTSCREEN();
			}
			break;
		case DR_SCAN_KP_6:
		case DR_SCAN_RIGHT:
			if((int)race_position_idx < 2){

				dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
				ui_copper_frame_clear(0xa0*race_position_idx+0x16, 0x76, 0x94, 0x84);
				race_position_idx++; 
				ui_copper_frame_draw(0xa0*race_position_idx+0x16, 0x76, 0x94, 0x84);
				VESA101_PRESENTSCREEN();
			}
			break;
		default:
			break;
		}

		if(done == 0){

			if((race_schedule[3] == 4)&&(race_schedule[3] == race_schedule[4])&&(race_schedule[3] == race_schedule[5])){
					
				ui_dialog_frame_draw(33, 200, 580, 112, 1);
				font_print_at_xy(FONT_BIG3A, "You did not sign up in any race.", 48, 225);
				font_print_at_xy(FONT_SMA3A, "Press any key to continue.", 208, 261);
				VESA101_PRESENTSCREEN();
				dRally_Sound_pushEffect(1, SFX_LAUGHTER, 0, sfx_volume, 0x25500-0x1000, 0x8000);

				while(1){

					frame_tasks_and_multiplayer_poll();
					if(input_poll_key() != 0) break;
				}

				player_palette_apply();

				n4 = -1;
				while(++n4 < 51){

					if((UseWeapons != 0)&&(underground_market_available != 0)) dRally_Sound_setMasterVolume(1310*(50-n4));

					timing_wait_one_frame();
					
					palette_scaled_set(palette_active, 0, 0x100, 0x20000*(50-n4));
				}

				if(UseWeapons != 0){

					if(underground_market_available != 0){

						dRally_Sound_setPosition(sound_pos_cache);
						sound_restore_flag = 1;
						dRally_Sound_freeEffectChannel(1);
					}
				}

				palette_menu_load();

				n = -1;
				while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);

				done = 1;
				pre_race_transition_sequence_run(1);
				exit_to_next_screen = 1;
			}
		}

		if(done != 0) break;
	}

}
