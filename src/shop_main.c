#include "drally.h"
#include "drally_structs_free.h"
#include "drally_keyboard.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "sfx.h"




enum CHEATS { CHEAT_NONE, CHEAT_DRAW, CHEAT_DROOL, CHEAT_DRIVE, CHEAT_DROP };

static const __DWORD__ DRAW_CHEAT	= 0x111e1320;
static const __DWORD__ DROOL_CHEAT	= 0x26181813;
static const __DWORD__ DRIVE_CHEAT	= 0x122f1713;
static const __DWORD__ DROP_CHEAT	= 0x19181320;

static __DWORD__ checkCheat(__BYTE__ * p){

	if(DRAW_CHEAT == D(p+6)) return CHEAT_DRAW;
	if(DROP_CHEAT == D(p+6)) return CHEAT_DROP;

	if(W(p+5) == 0x1320){

		if(DROOL_CHEAT == D(p+6)) return CHEAT_DROOL;
		if(DRIVE_CHEAT == D(p+6)) return CHEAT_DRIVE;
	}

	return CHEAT_NONE;
}

#define LONGCOND ((career_first_run == 0)&&(race_count_in_series != 3)&&(inconceivable_event_pending != 1)&&(reaper_event_pending != 1)&&(job_steroids_result == 0)&&(job_hitman_result == 0)&&(player_crashed_flag != 1))

// Broke: too little money (with the trade-in value) for the minimum, the repair, and a badly damaged car.
#define SHOP_MIN_CASH_GUARD		0x3e8
#define SHOP_HIGH_DAMAGE_GUARD	0x5f

static int shop_is_broke_and_unrepairable(const racer_t * player_racer, int trade_in_value){

	return ((int)(player_racer->money+trade_in_value) < SHOP_MIN_CASH_GUARD)
		&& ((int)car_repair_cost_calculate() > (int)player_racer->money)
		&& ((int)player_racer->damage > SHOP_HIGH_DAMAGE_GUARD);
}

static void shop_handle_unrepairable_outcome(racer_t * player_racer, __DWORD__ * abort_shop){

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){

		*abort_shop = 1;
	}
	else {
		/* Multiplayer gives a minimum cash reset instead of forcing shop exit. */
		__DWORD__ comeback_money;

		comeback_money = (int)(0.2*(double)(int)MP_MONEY);
		player_racer->money = 0x1ef;
		player_racer->money += comeback_money;
		panel_player_status_draw();
	}
#else
	*abort_shop = 1;
#endif // DR_MULTIPLAYER
}

static void shop_clear_event_state(__DWORD__ event_id, racer_t * player_racer){

	switch(event_id){
	case 1:
		career_first_run = 0;
		break;
	case 2:
		race_count_in_series = 0;
		break;
	case 3:
		inconceivable_event_pending = 0;
		break;
	case 4:
		reaper_event_pending = 0;
		break;
	case 5:
		job_steroids_result = 0;
		break;
	case 6:
		job_hitman_result = 0;
		break;
	case 7:
		player_racer->loanshark_type = -1;
		player_racer->loanshark_counter = -1;
		break;
	case 9:
		player_crashed_flag = 0;
		break;
	default:
		break;
	}
}

// The shop's bottom panel: the bar background, the multiplayer chat hint, the chat lines.
static void shop_bottom_panel_draw(void){

	panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
		font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
	}
#endif // DR_MULTIPLAYER
	chatbox_render_minimized();
}

// A job or the loanshark left the player broke: the "no money to repair" screen.
// (The first check after the race leaves *job_left_broke set -- as it always did.)
static void shop_no_money_check(racer_t * player_racer, __DWORD__ * job_left_broke, __DWORD__ * skip_too_slow, __DWORD__ * abort_shop, int reset){

	if(*job_left_broke == 1){

		race_result_no_repair_money_show();	// NO MONEY TO REPAIR
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		*skip_too_slow = 1;
		if(reset) *job_left_broke = 0;
		shop_handle_unrepairable_outcome(player_racer, abort_shop);
	}
}

// The first event screen after a race (or the welcome on a new career): which one it was.
static __DWORD__ shop_event_first_show(racer_t * player_racer, __DWORD__ trade_in, __DWORD__ * skip_too_slow, __DWORD__ * job_left_broke){

	if(career_first_run != 0){

		shop_welcome_panel_draw();	// SHOP WELCOME
		return 1;
	}
	if(player_crashed_flag == 1){

		race_result_lapped_show();	// LAPPED
		*skip_too_slow = 1;
		return 9;
	}
	if(race_count_in_series == 3){

		race_result_winning_streak_show();	// WINNING STREAK
		return 2;
	}
	if(inconceivable_event_pending == 1){

		race_result_inconceivable_show();	// INCONCEIVABLE
		return 3;
	}
	if(reaper_event_pending == 1){

		race_result_reaper_show();	// REAPER
		return 4;
	}
	if(job_steroids_result != 0){

		if(race_result_steroids_job_apply() != 0) *job_left_broke = 1;	// STEROIDS
		return 5;
	}
	if(job_hitman_result != 0){

		if(race_result_hitman_job_apply() != 0) *job_left_broke = 1;	// HITMAN
		return 6;
	}
	if(player_racer->loanshark_counter == 4){

		if(loanshark_repayment_event_apply() != 0) *job_left_broke = 1;	// LOANSHARK
		return 7;
	}
	if(shop_is_broke_and_unrepairable(player_racer, trade_in)){

		race_result_no_repair_money_show();	// NO MONEY TO REPAIR
		*skip_too_slow = 1;
		return 8;
	}
	return 0;
}

// The shop fades in (and the sound back up, if it was turned down), animating the continue panel.
static void shop_fade_in(racer_t * player_racer, __DWORD__ trade_in){

	__DWORD__ 	fade_scale, volume;
	int 		frame;

	if(sound_restore_flag != 0) dRally_Sound_setPosition(sound_pos_cache);

	player_palette_apply();
	volume = 0;
	fade_scale = 0;

	frame = -1;
	while(++frame < 0x32){

		timing_wait_one_frame();

		if(sound_restore_flag != 0) dRally_Sound_setMasterVolume(volume);

		if(frame%2 != 0){
			if(LONGCOND&&(player_racer->loanshark_counter != 4)){

				if(!shop_is_broke_and_unrepairable(player_racer, trade_in)){

					frame96_blit(0x1b0, 0x10d, shop_car_anim_frame, bpk_contani);
					VESA101_PRESENTRECTANGLE(MENU_XY(432, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(432, 269), 0x60, 0x40);
					shop_car_anim_frame++;
					if((int)shop_car_anim_frame > 0x16) shop_car_anim_frame = 0;
				}
			}
		}

		if(frame%2 != 0){
			if(LONGCOND&&(player_racer->loanshark_counter != 4)){

				if(shop_is_broke_and_unrepairable(player_racer, trade_in)) cursor_animate_present(0xa4, 0x141);
			}
			else {

				cursor_animate_present(0xa4, 0x141);
			}
		}

		// fade_scale counts 0..98 percent
		palette_scaled_set(palette_active, 0, 0x60, 0x10000*fade_scale);
		palette_scaled_set(palette_active, 0x80, 0x100, 0x10000*fade_scale);

		volume += 0x51e;
		fade_scale = (__WORD__)(fade_scale+2);
	}
}

// One of the events still pending after the first, shown and cleared: 1 when none was left.
static int shop_event_next_show(racer_t * player_racer, __DWORD__ trade_in, __DWORD__ * job_left_broke, __DWORD__ * skip_too_slow, __DWORD__ * abort_shop){

	if(player_crashed_flag == 1){

		race_result_lapped_show();	// LAPPED
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		player_crashed_flag = 0;
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		*skip_too_slow = 1;
		return 0;
	}
	if(race_count_in_series == 3){

		race_result_winning_streak_show();	// WINNING STREAK
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		race_count_in_series = 0;
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		return 0;
	}
	if(inconceivable_event_pending == 1){

		race_result_inconceivable_show();	// INCONCEIVABLE
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		inconceivable_event_pending = 0;
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		return 0;
	}
	if(reaper_event_pending == 1){

		race_result_reaper_show();	// REAPER
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		reaper_event_pending = 0;
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		return 0;
	}
	if(job_steroids_result != 0){

		if(race_result_steroids_job_apply() != 0) *job_left_broke = 1;
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		job_steroids_result = 0;
		shop_no_money_check(player_racer, job_left_broke, skip_too_slow, abort_shop, 1);
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		return 0;
	}
	if(job_hitman_result != 0){

		if(race_result_hitman_job_apply() != 0) *job_left_broke = 1;
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		job_hitman_result = 0;
		shop_no_money_check(player_racer, job_left_broke, skip_too_slow, abort_shop, 1);
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		return 0;
	}
	if(player_racer->loanshark_counter == 4){

		if(loanshark_repayment_event_apply() != 0) *job_left_broke = 1;
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		player_racer->loanshark_counter = -1;
		player_racer->loanshark_type = -1;
		shop_no_money_check(player_racer, job_left_broke, skip_too_slow, abort_shop, 1);
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		return 0;
	}
	if(shop_is_broke_and_unrepairable(player_racer, trade_in)&&(*abort_shop == 0)){

		race_result_no_repair_money_show();	// NO MONEY TO REPAIR
		VESA101_PRESENTSCREEN();
		input_wait_for_continue();
		*skip_too_slow = 1;
		shop_handle_unrepairable_outcome(player_racer, abort_shop);
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
	}
	return 1;
}

// Back from a race (or a new career): the event screens, the fade-in, then the rest of the events.
static void shop_events_after_race(racer_t * player_racer, __DWORD__ trade_in, __DWORD__ * job_left_broke, __DWORD__ * abort_shop){

	__DWORD__ 	event_id, skip_too_slow;
	int 		show_events;

	skip_too_slow = 0;
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
	shop_screen_refresh();
	event_id = shop_event_first_show(player_racer, trade_in, &skip_too_slow, job_left_broke);

	shop_section = 5;
	shop_bottom_panel_draw();
	VESA101_PRESENTSCREEN();

	shop_fade_in(player_racer, trade_in);

	show_events = !LONGCOND;
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		if((int)player_racer->rank <= 7) show_events = 1;	// ranked 7th or better
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER
	if((post_race_event_type == 4)||(player_racer->loanshark_counter == 4)) show_events = 1;
	if(shop_is_broke_and_unrepairable(player_racer, trade_in)) show_events = 1;

	if(show_events){

		if(event_id != 0){

			input_wait_for_continue();
			panel_player_status_draw();
			VESA101_PRESENTSCREEN();
		}

		shop_no_money_check(player_racer, job_left_broke, &skip_too_slow, abort_shop, 0);

		shop_clear_event_state(event_id, player_racer);
		if(event_id == 8) shop_handle_unrepairable_outcome(player_racer, abort_shop);

		while((*abort_shop == 0)&&!shop_event_next_show(player_racer, trade_in, job_left_broke, &skip_too_slow, abort_shop));

		if(post_race_event_type == 4){
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
				if(skip_too_slow == 0) race_result_too_slow_show();
#if defined(DR_MULTIPLAYER)
			}
#endif // DR_MULTIPLAYER
			post_race_event_type = 0;
		}

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*267);
		shop_screen_refresh();
		shop_bottom_panel_draw();
		ui_copper_frame_draw(0x1aa, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
	}

	sound_restore_flag = 0;
}

// The selected section's animation: one frame (and, after a short delay, its info panel).
static void shop_section_animate(racer_t * player_racer){

	__DWORD__ 	upgrade_level;

	switch(shop_section){
	case 0:
		frame96_blit(0x10, 0x8d, car_anim_frame, bpk_car_frames[shop_selected_car_idx]);
		VESA101_PRESENTRECTANGLE(MENU_XY(16, 141), VESA101_ACTIVESCREEN_PTR+MENU_XY(16, 141), 0x60, 0x40);
		car_anim_frame++;
		if((int)car_anim_frame > 0x3f) car_anim_frame = 0;
		if(shop_anim_delay == 1){

			shop_car_market_panel_draw();
			VESA101_PRESENTSCREEN();
		}
		break;
	case 1:
		upgrade_level = player_racer->engine;
		if((int)upgrade_level < (int)car_data_table[player_racer->car].n_engine_upgrades){

			frame96_blit(0x10, 0x10d, shop_engine_anim_frame, bpk_engine_frames[upgrade_level]);
			VESA101_PRESENTRECTANGLE(MENU_XY(16, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(16, 269), 0x60, 0x40);
			shop_engine_anim_frame++;
			if((int)shop_engine_anim_frame > 0x17) shop_engine_anim_frame = 0;
		}
		if(shop_anim_delay == 1){

			shop_upgrade_panel_draw(UPGRADE_ENGINE, 0);
			VESA101_PRESENTSCREEN();
		}
		break;
	case 2:
		upgrade_level = player_racer->tires;
		if((int)upgrade_level < (int)car_data_table[player_racer->car].n_tire_upgrades){

			frame96_blit(0x78, 0x10d, shop_tires_anim_frame, bpk_tire_frames[upgrade_level]);
			VESA101_PRESENTRECTANGLE(MENU_XY(120, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(120, 269), 0x60, 0x40);
			shop_tires_anim_frame++;
			if((int)shop_tires_anim_frame > 0xb) shop_tires_anim_frame = 0;
		}
		if(shop_anim_delay == 1){

			shop_upgrade_panel_draw(UPGRADE_TIRE, 0);
			VESA101_PRESENTSCREEN();
		}
		break;
	case 3:
		upgrade_level = player_racer->armor;
		if((int)upgrade_level < (int)car_data_table[player_racer->car].n_armor_upgrades){

			frame96_blit(0xe0, 0x10d, shop_armor_anim_frame, bpk_armor_frames[upgrade_level]);
			VESA101_PRESENTRECTANGLE(MENU_XY(224, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(224, 269), 0x60, 0x40);
			if(shop_upgrade_anim_active != 0){

				shop_armor_anim_frame--;
				if((int)shop_armor_anim_frame < 1) shop_upgrade_anim_active = 0;
			}
			else {

				shop_armor_anim_frame++;
				if((int)shop_armor_anim_frame > 0xe) shop_upgrade_anim_active = 1;
			}
		}
		if(shop_anim_delay == 1){

			shop_upgrade_panel_draw(UPGRADE_ARMOR, 0);
			VESA101_PRESENTSCREEN();
		}
		break;
	case 4:
		frame96_blit(0x148, 0x10d, shop_repair_anim_frame, bpk_repaani);
		VESA101_PRESENTRECTANGLE(MENU_XY(328, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(328, 269), 0x60, 0x40);
		shop_repair_anim_frame++;
		if((int)shop_repair_anim_frame > 0x17) shop_repair_anim_frame = 0;
		break;
	case 5:
		frame96_blit(0x1b0, 0x10d, shop_car_anim_frame, bpk_contani);
		VESA101_PRESENTRECTANGLE(MENU_XY(432, 269), VESA101_ACTIVESCREEN_PTR+MENU_XY(432, 269), 0x60, 0x40);
		shop_car_anim_frame++;
		if((int)shop_car_anim_frame > 0x16) shop_car_anim_frame = 0;
		break;
	default:
		break;
	}
}

// The last 10 keys typed spelling a cheat (single player only).
static void shop_cheat_check(__BYTE__ * cheat_buf, __BYTE__ key_scan, racer_t * player_racer){

	int 	n;

	n = -1;
	while(++n < 9) cheat_buf[n] = cheat_buf[n+1];

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) return;
#endif // DR_MULTIPLAYER
	cheat_buf[9] = key_scan;

	switch(checkCheat(cheat_buf)){
	case CHEAT_DRAW:
		player_racer->money += 1000;
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		break;
	case CHEAT_DROOL:
		dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, 0xf500, 0x25500-0x7000, 0x8000);
		player_racer->money = 500000;
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		break;
	case CHEAT_DRIVE:
		player_racer->points += 10;
		rankings_sort_by_points(0, 0x13);
		rankings_assign_positions(0x14);
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		break;
	case CHEAT_DROP:
		player_racer->points -= 10;
		rankings_sort_by_points(0, 0x13);
		rankings_assign_positions(0x14);
		panel_player_status_draw();
		VESA101_PRESENTSCREEN();
		break;
	default:
		break;
	}
}

// After a quick save/load: the shop redrawn and the result shown.
static void shop_quick_io_redraw(__DWORD__ quick_io_result){

	// the sections' frames: car market, engine, tires, armor, repair, continue
	static const int 	frames[6][4] = { {0, 0x73, 0x80, 0x72}, {0xa, 0xf3, 0x6c, 0x72}, {0x72, 0xf3, 0x6c, 0x72},
									 {0xda, 0xf3, 0x6c, 0x72}, {0x142, 0xf3, 0x6c, 0x72}, {0x1aa, 0xf3, 0x6c, 0x72} };
	static const int 	clear_order[6] = { 5, 0, 1, 2, 3, 4 };
	int 				n;

	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*267);
	shop_screen_refresh();
	player_palette_apply();
	palette_scaled_set(palette_active, 0x20, 0x100, 0x640000);

	n = -1;
	while(++n < 6) ui_copper_frame_clear(frames[clear_order[n]][0], frames[clear_order[n]][1], frames[clear_order[n]][2], frames[clear_order[n]][3]);

	if(shop_section < 6) ui_copper_frame_draw(frames[shop_section][0], frames[shop_section][1], frames[shop_section][2], frames[shop_section][3]);
	switch(shop_section){
	case 0:
		shop_car_market_panel_draw();
		break;
	case 1:
		shop_upgrade_panel_draw(UPGRADE_ENGINE, 0);
		break;
	case 2:
		shop_upgrade_panel_draw(UPGRADE_TIRE, 0);
		break;
	case 3:
		shop_upgrade_panel_draw(UPGRADE_ARMOR, 0);
		break;
	case 4:
		shop_repair_panel_draw();
		break;
	case 5:
		shop_continue_panel_draw();
		break;
	default:
		break;
	}

	shop_bottom_panel_draw();
	VESA101_PRESENTSCREEN();
	memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);

	if(quick_io_result == 1) message_box_wait_for_key("Game Saved.");
	if(quick_io_result == 2) message_box_wait_for_key("Game Loaded.");
	if(quick_io_result == 3) message_box_wait_for_key("Game not found.");

	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_ScreenBufferA, MENU_W*MENU_H);
	VESA101_PRESENTSCREEN();
}

// ___2b8ach
void shop_main(void){

	int 		multiplayer_shop_resume;
	__BYTE__ 	key_scan;
	__BYTE__ 	cheat_buf[0xa];		// last 10 keys typed (never initialised, as in the original)
	__DWORD__ 	trade_in;
	__DWORD__ 	job_left_broke;
	__DWORD__ 	leave_shop;
	__DWORD__ 	abort_shop;
	__DWORD__ 	quick_io_result;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 			player_idx;
	__DWORD__ 	repair_tick_cost;
	__DWORD__ 	damage_penalty;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	abort_shop = 0;
	job_left_broke = 0;
	/* Trade-in value starts from 25% of total refundable spend. */
	trade_in = (player_racer->refund+3)/4;
	repair_tick_cost = (__DWORD__)car_data_table[player_racer->car].price_repair / 0xa;
	damage_penalty = (int)player_racer->damage*(int)repair_tick_cost;

	if(UseWeapons != 0) damage_penalty = (int)damage_penalty/2;

	trade_in -= damage_penalty;
	if((int)trade_in < 0) trade_in = 0;

	multiplayer_shop_resume = 0;
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) multiplayer_shop_resume = 1;
#endif // DR_MULTIPLAYER

	if((return_from_underground == 0)&&((career_first_run == 0)||multiplayer_shop_resume)){

		memcpy(VESA101_DefaultScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
		VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
		memcpy(VESA101_DefaultScreenBufferA+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*267);
		shop_screen_refresh();

		palette_gradient_apply(
			pal_copper[3*player_racer->color],
			pal_copper[3*player_racer->color+1],
			pal_copper[3*player_racer->color+2]
		);

		screen_transition_reset_and_present(1);
	}

	leave_shop = 0;
	exit_to_next_screen = 0;
	shop_section = 5;

	while(1){

		// The player's slot in racers_table moves whenever the standings are
		// re-sorted (rankings_sort_by_points(): after every race run from
		// signup_screen_show() below, and by the DRIVE/DROP cheats), so the
		// pointer must be re-derived from player_racer_idx rather than cached
		// for the whole shop session -- a stale one showed another racer's
		// (usually stock) engine/tires/armor in the selected upgrade panel.
		player_racer = &racer_list[player_racer_idx];

		if((return_from_underground != 0)||(abort_shop != 0)) break;

		if(career_first_run != 0){
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
				player_palette_apply();
				signup_screen_show();
				player_racer = &racer_list[player_racer_idx];
#if defined(DR_MULTIPLAYER)
			}
#endif // DR_MULTIPLAYER
		}

		if(exit_to_next_screen == 1){

			exit_to_next_screen = 0;
			shop_events_after_race(player_racer, trade_in, &job_left_broke, &abort_shop);
		}

		player_racer = &racer_list[player_racer_idx];	// see the loop-head comment
		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();

		if((int)shop_anim_delay > 0) shop_anim_delay--;

		shop_section_animate(player_racer);

		key_scan = input_poll_key();
		if(key_scan != 0) shop_cheat_check(cheat_buf, key_scan, player_racer);

		switch(key_scan){
		case DR_SCAN_ESCAPE:
			leave_shop = -1;
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			shop_enter_action();	// SHOP ENTER
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_UP:
		case DR_SCAN_KP_8:
			shop_navigate_up();	// SHOP UP
			break;
		case DR_SCAN_LEFT:
		case DR_SCAN_KP_4:
			shop_navigate_left();	// SHOP LEFT
			break;
		case DR_SCAN_RIGHT:
		case DR_SCAN_KP_6:
			shop_navigate_right();	// SHOP RIGHT
			break;
		case DR_SCAN_DOWN:
		case DR_SCAN_KP_2:
			shop_navigate_down();	// SHOP DOWN
			break;
		default:
			break;
		}

		quick_io_result = savegame_quick_io();
		if((int)quick_io_result > 0) shop_quick_io_redraw(quick_io_result);
#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE != 0)&&(multiplayer_in_game != 0)) leave_shop = -1;
#endif // DR_MULTIPLAYER
		if(leave_shop != 0) break;
	}

	if(abort_shop == 1) menu_start_new_game_setup_reset();

	memcpy(VESA101_DefaultScreenBufferA, VESA101_BACKGROUND, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	shop_bottom_panel_draw();
}
