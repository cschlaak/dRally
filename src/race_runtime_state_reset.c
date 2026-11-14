#include "drally.h"
#include "drally_structs_free.h"


void race_runtime_state_reset(void){

	__DWORD__ 	n;

	race_pause_dialog_result = 0;
	TRX_VIEWPORT_TL_X = 0;
	TRX_VIEWPORT_TL_Y = 0;
	Y_Inc = 0;
	X_Inc = 0;
	Y_IncOld = 0;
	X_IncOld = 0;
	camera_center_y = 0;
	camera_center_x = 0;
	camera_pan_ticks = 0;
	CURRENT_VIEWPORT_W = 256;
	CURRENT_VIEWPORT_H = 200;
	CURRENT_VIEWPORT_CENTER_X = 128;
	CURRENT_VIEWPORT_X = 64;
	resetCounter(6);

	n = -1;
	while(++n < 0x20){

		mines_state[n].Blast = -1;
		mines_state[n].BlastTick = 0;
	}

	racers_finished_count = 0;
	race_finish_positions[0] = -1;
	race_finish_positions[1] = -1;
	race_finish_positions[2] = -1;
	race_finish_positions[3] = -1;
	warning_slow_played = 0;
	cheat_full_health = 0;
	cheat_full_rocket_fuel = 0;
	cheat_full_turbo = 0;
	turbo_boost_streak = 0;
	race_end_countdown = 0;
	race_final_lap_flag = 0;
	race_start_tick = 0;
	race_phase = 0;
	warning_front_played = 0;
	warning_rear_played = 0;
	lap_notification_timer = 0;
	race_started_flag = 0;
	ai_assist_enabled = 0;
	resetCounter(1);
	lap_display_timer = 0;
	lap_prev_ticks = 0;
	lap_record_ticks = 0;
	lap_best_ticks = 0;
	ctrl_buf_idx = 4;
	engine_sound_freq = 0x28000;
	resetCounter(5);
}
