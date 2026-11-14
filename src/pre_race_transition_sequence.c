#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "sfx.h"

// The player has just become #1 (wasn't after the race before): fade out
// completely and play ENDANI0.HAF before the final challenge's sign-up.
static __BYTE__ leader_cinematic_pending;

// Keeps the "continue" prompt blinking until a key comes in.
static __BYTE__ wait_continue_key(void){

	__BYTE__ 	key;

	while(1){

		frame_tasks_and_multiplayer_poll();
		race_results_continue_prompt_blink_update();
		key = input_poll_key();
		if(key != 0) break;
	}

	return key;
}

void pre_race_transition_sequence_run(__DWORD__ transition_mode){

	__DWORD__	fade, volume, show_screen;
	int 		n, best_other;
	char 		path[0x70];
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	int 			player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	chatbox_render_enabled = 0;
	leader_cinematic_pending = 0;

	if(transition_mode != 2){

		memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
		menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(300, 84), bpk_rank1c, 0x36, 0x182);
		menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(354, 84), bpk_resupok1, 0x110, 0x182);

		volume = 0;
		race_results_rankings_render(0x14);
		fade = 0;
		race_results_points_apply(0, 0);
		VESA101_PRESENTSCREEN();

		// fade in (and the sound back up, if it was turned down)
		while(1){

			if(sound_restore_flag != 0) dRally_Sound_setMasterVolume(volume);

			timing_wait_one_frame();
			palette_scaled_set(palette_active, 0, 0x100, fade);

			volume += 0x51e;
			fade += 0x20000;
			if(fade == 0x640000) break;
		}

		sound_restore_flag = 0;

		// key 1 shows the next points screen; any other key skips it and
		// waits for another key there
		show_screen = (wait_continue_key() == 1);
		race_results_points_apply(1, show_screen);

		if(show_screen == 0) show_screen = (wait_continue_key() == 1);

		race_results_points_apply(2, show_screen);

		if(show_screen == 0) wait_continue_key();

		rankings_sort_by_points(0, 0x13);
		rankings_assign_positions(0x14);
		race_results_summary_screen_show();
		race_results_rankings_render(0x14);
		VESA101_PRESENTSCREEN();

		if(transition_mode == 0){

			// most points of any other racer
			best_other = 0;
			n = -1;
			while(++n < 0x14){

				if(best_other < (int)racer_list[n].points){

					if(player_idx != n) best_other = racer_list[n].points;
				}
			}

			if(best_other < (int)player_racer->points){

				if(player_was_leading == 0) leader_cinematic_pending = 1;
			}

			player_was_leading = (best_other < (int)player_racer->points);
			race_results_continue_prompt_bg_restore();
			font_render_text(bpk_f_sma3a, &font_props_small, "Please wait while loading...", MENU_XY(366, 452));
			VESA101_PRESENTSCREEN();
			menu_assets_load_gameplay();
			career_assets_load();
			menu_assets_load_race_prep();
			race_results_continue_prompt_bg_restore();
			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue...", MENU_XY(366, 452));
			VESA101_PRESENTSCREEN();
		}

		if(transition_mode == 1){

			font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue...", MENU_XY(366, 452));
			VESA101_PRESENTSCREEN();
		}

		wait_continue_key();
	}
	else {

		race_results_summary_screen_show();
		race_results_rankings_render(0x14);
		fade = 0;
		font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue...", MENU_XY(366, 452));
		VESA101_PRESENTSCREEN();
		player_palette_apply();

		while(1){

			timing_wait_one_frame();
			palette_scaled_set(palette_active, 0, 0x60, fade);
			palette_scaled_set(palette_active, 0x80, 0x100, fade);

			fade += 0x20000;
			if(fade == 0x640000) break;
		}

		wait_continue_key();

		player_palette_apply();
		fade = 0x640000;

		// fade out, down to 0 inclusive
		while(1){

			timing_wait_one_frame();
			palette_scaled_set(palette_active, 0, 0x60, fade);
			palette_scaled_set(palette_active, 0x80, 0x100, fade);

			fade -= 0x20000;
			if(fade == 0xfffe0000) break;
		}
	}

	if((transition_mode == 2)||((UseWeapons != 0)&&(career_first_run == 0)&&(underground_market_available != 0))){

		player_palette_apply();
		fade = 0x640000;

		while(1){

			timing_wait_one_frame();

			if(leader_cinematic_pending == 1) palette_scaled_set(palette_active, 0, 0x100, fade);

			fade -= 0x20000;
			if(fade == 0xfffe0000) break;
		}

		if(leader_cinematic_pending == 1){

			dRally_Sound_release();

			if((int)GET_FILE_SIZE(strcat(strcpy(path, cdrom_drive_path), "endani0.haf")) > 0){

				cinem_play_with_music("endani0.haf", 1, "tr0-mus.cmf", 2, "endani0e.cmf", 1, 0x78);
				dRally_Sound_release();
			}

			dRally_Sound_load(1, "MEN-MUS.CMF", 2, "MEN-SAM.CMF", 5);
			dRally_Sound_setMusicVolume(msx_volume);
			dRally_Sound_setSampleRate(SOUND_MIX_RATE);
			dRally_Sound_play();
			leader_cinematic_pending = 0;
			system_exit_flag_set();
			__VESA101_SETMODE();
			player_palette_apply();
			system_game_state_set(0x46, 0);
			reaper_event_pending = 0;
			inconceivable_event_pending = 0;
			race_count_in_series = 0;

			palette_scaled_set(palette_active, 0x60, 0x80, 0x640000);
		}
	}
	else {

		player_palette_apply();
		fade = 0x640000;

		while(1){

			timing_wait_one_frame();

			if(leader_cinematic_pending != 1){

				palette_scaled_set(palette_active, 0, 0x60, fade);
				palette_scaled_set(palette_active, 0x80, 0x100, fade);
			}
			else {

				palette_scaled_set(palette_active, 0, 0x100, fade);
			}

			fade -= 0x20000;
			if(fade == 0xfffe0000) break;
		}

		if(leader_cinematic_pending == 1){

			dRally_Sound_release();
			strcpy(path, "");
			strcat(path, cdrom_drive_path);
			strcat(path, "endani0.haf");

			if((int)GET_FILE_SIZE(path) > 0){

				cinem_play_with_music("endani0.haf", 0x1, "tr0-mus.cmf", 0x2, "endani0e.cmf", 1, 0x78);
				dRally_Sound_release();
			}

			dRally_Sound_load(0x1, "MEN-MUS.CMF", 0x2, "MEN-SAM.CMF", 5);
			dRally_Sound_setMusicVolume(msx_volume);
			dRally_Sound_setSampleRate(SOUND_MIX_RATE);
			dRally_Sound_play();
			leader_cinematic_pending = 0;
			system_exit_flag_set();
			__VESA101_SETMODE();
			player_palette_apply();
			system_game_state_set(0x46, 0);

			palette_scaled_set(palette_active, 0x60, 0x80, 0x640000);
		}
	}

	input_poll_key();
	chatbox_render_enabled = 1;
	return;
}
