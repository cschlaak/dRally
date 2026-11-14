#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"
#include "sfx.h"


// FINAL CHALLENGE SIGNUP
void final_challenge_signup_show(void){

	__DWORD__ 	fade_scale, volume;
	__BYTE__ 	px;
	__BYTE__ 	key;
	__BYTE__ 	position_taken[4];
	int 		i, j, n;
	int 		finish_position;
	int 		max_points;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	palette_scaled_set(palette_active, 0xb0, 0xb7, 0x640000);

	memcpy(VESA101_DefaultScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 90), VESA101_BACKGROUND+MENU_XY(0, 90), MENU_W*273);
	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 367), VESA101_BACKGROUND+MENU_XY(0, 367), MENU_W*16);
	panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
	chatbox_render_minimized();
	panel_player_status_draw();

	j = -1;
	while(++j < 0x10){

		i = -1;
		while(++i < 0x1b8){

			if((px = bpk_escbox[0x1b8*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+40, j+92)] = px;
		}
	}

	j = -1;
	while(++j < 0xe4){

		i = -1;
		while(++i < 0x100){

			if((px = bpk_badsnap[0x100*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+176, j+128)] = px;
		}
	}

	j = -1;
	while(++j < 0x68){

		i = -1;
		while(++i < 0x73){

			if((px = bpk_badtit[0x73*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+28, j+242)] = px;
		}
	}

	ui_copper_frame_draw(0xaa, 0x78, 0x10c, 0xf4);
	screen_transition_reset_and_present(1);

	key = 0;
	n = -1;
	while(++n < 0x1e0){

		if((key == DR_SCAN_ENTER)||(key == DR_SCAN_KP_ENTER)||(key == DR_SCAN_ESCAPE)) break;
		frame_tasks_and_multiplayer_poll();
		key = input_poll_key();
	}

	if(key == DR_SCAN_ESCAPE){ // CHICKEN OUT

		dRally_Sound_pushEffect(0x1, SFX_LAUGHTER, 0, sfx_volume, 0x25500-0x1000, 0x8000);
		player_palette_apply();
		fade_scale = 0x640000;
		volume = 0xffdc;

		// fade palette (and music) out over 51 frames
		do {

			if((UseWeapons != 0)&&(underground_market_available != 0)) dRally_Sound_setMasterVolume(volume);

			timing_wait_one_frame();

			palette_scaled_set(palette_active, 0, 0x100, fade_scale);

			volume -= 0x51e;
			fade_scale -= 0x20000;
		} while(fade_scale != 0xfffe0000);

		if((UseWeapons != 0)&&(underground_market_available != 0)){

			dRally_Sound_setPosition(sound_pos_cache);
			sound_restore_flag = 1;
			dRally_Sound_freeEffectChannel(1);
		}

		palette_menu_load();

		n = -1;
		while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);

		while(1){

			race_signup_randomize(1);
			if((race_schedule[3] >= 4)&&(race_schedule[4] >= 4)&&(race_schedule[5] >= 4)) break;
		}

		// shuffle the finish positions 1-4
		memset(position_taken, 0, 4);

		n = -1;
		while(++n < 4){

			while(1){

				finish_position = 1+rand_watcom106()%4;
				car_setup[n].FinishPosition = finish_position;
				if(position_taken[finish_position-1] == 0) break;
			}
			
			position_taken[finish_position-1] = 1;
		}

		pre_race_transition_sequence_run(1);
		max_points = 0;

		n = -1;
		while(++n < 0x14){

			if((max_points < (int)racer_list[n].points)&&(n != player_idx)) max_points = racer_list[n].points;
		}

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE != 0){

			market_item_available[3] = 1;
		}
		else {
#endif // DR_MULTIPLAYER
			market_item_available[3] = !(max_points < (int)player_racer->points);
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER

		exit_to_next_screen = 1;
	}
	else {

		race_difficulty_idx = 3;
		player_race_slot = 1;
		race_prize_bonus = 0;
		race_prize_money = 0;
		race_prepare_to_race_show(2);

		if(race_prize_level == 1){
			
			signup_tier2_offered = 0;
			signup_tier1_offered = 0;
			underground_market_open = 0;
			career_first_run = 0;
			menu_row_enabled[0][1] = 1;
			strcpy(menu_row_labels[1][0], "Start A New Game");
			menu_row_enabled[1][1] = 0;
			menu_row_enabled[1][4] = 0;
			menu_row_enabled[1][2] = 0;
			strcpy(menu_row_labels[0][0], "Start Racing");
			racers_roster_initialize();
			new_game_first_race = 1;
			menu_boxes[1].row_i = 0;
			return_from_underground = 1;
			race_prize_level = 0;
		}
	}
}
