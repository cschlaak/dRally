#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"
#include "multiplayer_cpu.h"

/*
	MULTIPLAYER RANKING, shown after every network race (race_prepare_to_race.c):
	sorts the players by income, then by points, ranks them, shows the table
	(standings_table_draw()) and the race's podium, then the race summary.
	Written from the original's assembly (it was an unimplemented
	stub, so network games ended after their first race). 640-wide VESA
	screen offsets as there.
*/

// Transparent (index 0) blit of a w-wide, h-high image to a VESA screen offset.
// Sets colors first..last-1 to palette_active scaled by fade (16.16, 0x640000 = full).
static void palette_fade_range(int first, int last, __DWORD__ fade){

	int 	n;
	long long 	r, g, b;

	n = first-1;
	while(++n < last){

		// as the original's imul/shrd: (channel*fade+0x8000)>>16, then rounded >>16 again
		r = (((long long)(int)palette_active[n].r*(int)fade+0x8000)>>0x10);
		g = (((long long)(int)palette_active[n].g*(int)fade+0x8000)>>0x10);
		b = (((long long)(int)palette_active[n].b*(int)fade+0x8000)>>0x10);
		__DISPLAY_SET_PALETTE_COLOR((((int)b+0x8000)>>0x10)&0xff, (((int)g+0x8000)>>0x10)&0xff, (((int)r+0x8000)>>0x10)&0xff, n);
	}
}

// Swaps racers a and b (racer records and car setups), keeping
// player_racer_idx, mp_local_racer_idx and racer_slot_order pointing at the
// same players.
static void racers_swap(int a, int b){

	int 	k;

	if((int)player_racer_idx == a){

		player_racer_idx = b;
	}
	else if((int)player_racer_idx == b){

		player_racer_idx = a;
	}

	if((int)mp_local_racer_idx == a){

		mp_local_racer_idx = b;
	}
	else if((int)mp_local_racer_idx == b){

		mp_local_racer_idx = a;
	}

	memcpy(racer_swap_buf, &racers_table[a], sizeof(racer_t));
	memcpy(&racers_table[a], &racers_table[b], sizeof(racer_t));
	memcpy(&racers_table[b], racer_swap_buf, sizeof(racer_t));

	k = -1;
	while(++k < 4){

		if(racer_slot_order[k] == a){

			racer_slot_order[k] = b;
		}
		else if(racer_slot_order[k] == b){

			racer_slot_order[k] = a;
		}
	}

	memcpy(racer_swap_buf, &car_setup[a], sizeof(car_setup_t));
	memcpy(&car_setup[a], &car_setup[b], sizeof(car_setup_t));
	memcpy(&car_setup[b], racer_swap_buf, sizeof(car_setup_t));
}

static void wait_any_key(void){

	while(1){

		frame_tasks_and_multiplayer_poll();
		race_results_continue_prompt_blink_update();
		if(input_poll_key() != 0) break;
	}
}

void standings_flow_run(void){

	char 		text[0x28];
	char 		number[0x28];
	__BYTE__ 	podium[4];
	racer_t * 	racer_list;
	int 		player_count, count, n;
	__DWORD__ 	fade;

	racer_list = racers_table;
	player_count = multiplayer_ranked_count();	// the network players and the host's second one
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(300, 84), bpk_rank1c, 0x36, 0x182);
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(354, 84), bpk_resupok1, 0x110, 0x182);
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(10, 84), bpk_resupok1, 0x110, 0x182);

	strcpy(text, "Status after ");
	itoa_watcom106(racer_list[player_racer_idx].races, number, 10);
	strcat(strcat(text, number), " race(s)");
	font_render_text(bpk_f_sma3a, &font_props_small, text, MENU_XY(46, 452));
	font_render_text(bpk_f_sma3a, &font_props_small, "Multiplayer Ranking", MENU_XY(56, 86));
	race_results_frames_draw();

	// sort by income, then (stable for equal points) by points, both
	// ascending -- restarting from the front after every swap, as the original
	n = 0;
	while(n < player_count-1){

		if((int)racer_list[n].income > (int)racer_list[n+1].income){

			racers_swap(n, n+1);
			n = 0;
		}
		else {

			n++;
		}
	}

	n = 0;
	while(n < player_count-1){

		if((int)racer_list[n].points > (int)racer_list[n+1].points){

			racers_swap(n, n+1);
			n = 0;
		}
		else {

			n++;
		}
	}

	count = player_count;
	n = -1;
	while(++n < count) racer_list[n].rank = count-n;

	standings_table_draw();

	// "<track> N-player race:", centred
	strcpy(text, track_display_names[mp_track_list[race_series_idx]]);
	itoa_watcom106(player_count, number, 10);
	strcat(strcat(strcat(text, " "), number), "-player race:");
	n = font_text_width_measure(text);
	font_render_text(bpk_f_sma3a, &font_props_small, text, MENU_XY(490-n/2, 86));

	// podium: who finished 1st..4th -- the players (their count at entry, as
	// the original) and the CPU cars, which race but aren't ranked
	n = -1;
	while(++n < 4) podium[n] = n;

	n = -1;
	while(++n < player_count+(int)mp_cpu_count){

		if(car_setup[n].FinishPosition == 1) podium[0] = n;
		if(car_setup[n].FinishPosition == 2) podium[1] = n;
		if(car_setup[n].FinishPosition == 3) podium[2] = n;
		if(car_setup[n].FinishPosition == 4) podium[3] = n;
	}

	race_results_podium_render(player_count+mp_cpu_count, podium);
	race_results_continue_prompt_bg_restore();
	font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue...", MENU_XY(366, 452));
	VESA101_PRESENTSCREEN();

	// fade in (50 steps, up to just below full, as the original)
	fade = 0;
	while(fade != 0x640000){

		timing_wait_one_frame();
		palette_fade_range(0, 0x100, fade);
		fade += 0x20000;
	}

	wait_any_key();

	race_results_summary_screen_show();
	standings_table_draw();
	race_results_continue_prompt_bg_restore();
	font_render_text(bpk_f_sma3a, &font_props_small, "Please wait while loading...", MENU_XY(366, 452));
	VESA101_PRESENTSCREEN();
	menu_assets_load_gameplay();
	career_assets_load();
	menu_assets_load_race_prep();
	race_results_continue_prompt_bg_restore();
	dRally_Sound_pushEffect(1, 0x1c, 0, sfx_volume, 0x28000, 0x8000);
	font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue...", MENU_XY(366, 452));
	VESA101_PRESENTSCREEN();

	wait_any_key();

	// a racer marked as gone (difficulty -1): back to the network menu
	n = -1;
	while(++n < 4){

		if((car_setup[n].Difficulty == 0xffffffff)&&(multiplayer_in_game == 0)){

			multiplayer_menu_setup_apply();
			player_racer_idx = 0x13;
			break;
		}
	}

	player_palette_apply();

	if((UseWeapons == 0)&&(mp_show_results == 0)&&(multiplayer_in_game == 0)){

		// fade out colors 0..0x5f and 0x80..0xff
		fade = 0x640000;
		while(fade != 0xfffe0000){

			timing_wait_one_frame();
			palette_fade_range(0, 0x60, fade);
			palette_fade_range(0x80, 0x100, fade);
			fade -= 0x20000;
		}
	}

	input_poll_key();
	chatbox_render_enabled = 1;
}
