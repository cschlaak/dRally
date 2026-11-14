#include "drally.h"
#include "watcom106.h"
#include "drally_keyboard.h"
#include "drally_race.h"
#include "drenums.h"
#include "drmath.h"
#include "sfx.h"
#include "drally_structs_free.h"
#include "multiplayer_cpu.h"
#include "gamepad.h"

static __DWORD__ slowdown_warning_active = 0;
static __DWORD__ tab_key_held;


static void for_each_car(void (*cb)(int)){

	int 	n;

	n = -1;
	while(++n < NUM_OF_CARS) cb(n);
}

static __WORD__ track_music_offset_get(const char * cp){

	if(!strcmp(cp, "TR0")) return 0x1e00;
	if(!strcmp(cp, "TR1")) return 0x3700;
	if(!strcmp(cp, "TR2")) return 0x2d00;
	if(!strcmp(cp, "TR3")) return 0x3200;
	if(!strcmp(cp, "TR4")) return 0x2d00;
	if(!strcmp(cp, "TR5")) return 0x3700;
	if(!strcmp(cp, "TR6")) return 0x3200;
	if(!strcmp(cp, "TR7")) return 0x3200;
	if(!strcmp(cp, "TR8")) return 0x3200;
	if(!strcmp(cp, "TR9")) return 0x3200;

	return 0;
}

static void race_effect_channels_release(void){
	
	int 	n;

	n = -1;
	while(++n < 0xe) dRally_Sound_freeEffectChannel(n+1);
}

static __WORD__ race_music_pause_and_reposition(void){

	__DWORD__ 	music_pos, restart_pos;

	race_effect_channels_release();
	music_pos = dRally_Sound_getPosition()&0xff00;
	if((restart_pos = track_music_offset_get(track_name)) != 0) dRally_Sound_setPosition(restart_pos);
	dRally_Sound_setMasterVolume(0x8000);

	return music_pos;
}

// Extra local players (the host's second player in a network race, race_prepare_to_race.c): true if car_index
// is any of the local humans sharing this keyboard (player 1, or one of the
// up to 3 extra local players in EXTRA_LOCAL_PLAYER_CAR_IDX).
static int car_is_local_human(int car_index){

	int n;

	if(MY_CAR_IDX == car_index) return 1;

	n = -1;
	while(++n < 3) if(EXTRA_LOCAL_PLAYER_CAR_IDX[n] == car_index) return 1;

	return 0;
}

static void ai_controls_update_for_car(int car_index){


	if(ai_assist_enabled != 0){

		race_ai_control(car_index);
	}
	else {
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			if(!car_is_local_human(car_index)) race_ai_control(car_index);
#if defined(DR_MULTIPLAYER)
		}
		else {

			// a CPU car: the host drives it, the others get it as a remote car
			// (the host's second player: its keys, race_input_capture.c)
			if(multiplayer_cpu_driven_here(car_index)) multiplayer_cpu_ai_control(car_index);
		}
#endif // DR_MULTIPLAYER
	}
}

static void physics_step_for_car(int car_index){ current_car_idx = car_index; race_physics_engine(); }
static void mines_logic_step_for_car(int car_index){ current_car_idx = car_index; race_mines_logic(); }
static void collision_step_for_car(int car_index){ current_car_idx = car_index; race_spectator_collisions(); }
static void car_render_prepare_for_car(int car_index){ current_car_idx = car_index; race_pickups_logic(); }
static void machine_gun_logic_step_for_car(int car_index){ current_car_idx = car_index; race_machine_gun_logic(); }

// Race start: the cars, the track and its assets, the race view and its sound.
static void race_setup(int MyIndex, int NumCars){

	char 		music_file[0x1c];
	int 		n, single_player;

	MY_CAR_IDX = MyIndex;
	CAMERA_FOLLOW_CAR_IDX = MyIndex;	// race_viewport_camera_follow.c takes over from here (leader-follow in local multiplayer)
	NUM_OF_CARS = NumCars;
	race_racer_parameters_init();
	race_runtime_state_reset();

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		// every machine seeds the shared random stream the same: from the cars' colours
		ctrl_buf_idx = 0;
		race_sync_counter = 0;

		n = -1;
		while(++n < NUM_OF_CARS){

			race_sync_counter += car_params[n].ColorR;
			race_sync_counter += car_params[n].ColorG;
			race_sync_counter += car_params[n].ColorB;
			ctrl_buf_idx += 1;
		}

		srand_watcom106(race_sync_counter);
		race_running_flag = 0;
		mp_recv_ready = 1;
		mp_race_end_flag = 0;
		mp_race_state = 0;
		mp_next_send_tick = 0;
	}
#endif // DR_MULTIPLAYER

	system_exit_callback_set(&race_input_capture);
	race_track_info_load();
	race_alloc();
	race_trig_lookup_init();
	ctrlaltdel_handler = &race_emergency_exit_handler;
	race_assets_load();
	race_racers_state_init();
	race_left_panel_init();
	race_tree_texture_shading();
	race_finish_flag_init();
	race_texture_triangle_map();
	race_fadeout_audio_palette();
	dRally_Sound_stop();
	dRally_Sound_release();
	system_exit_flag_set();
	__RACE_VGA13_SETMODE();

	single_player = 1;
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) single_player = 0;
#endif // DR_MULTIPLAYER

	system_game_state_set(0x46, single_player);
	dRally_Sound_load(1, strcat(strcpy(music_file, track_name), "-MUS.CMF"), 2, "GEN-EFE.CMF", 0xe);
	dRally_Sound_setMasterVolume(0);
	dRally_Sound_setMusicVolume(msx_volume);
	dRally_Sound_setEffectsVolume(sfx_volume);
	dRally_Sound_setSampleRate(SOUND_MIX_RATE);
	dRally_Sound_play();
	dRally_Sound_setMasterVolume(0);
	if(!dRally_Race_getSettings(RACE_MSX)) dRally_Sound_setMusicVolume(0);
	if(!dRally_Race_getSettings(RACE_SFX)) dRally_Sound_setEffectsVolume(0);
	race_info_palette_zero_and_load();
	if(track_is_reversed != 0) race_reverse_track_mode();
	race_local_players_teleport_init();	// the local players' paths for the teleport back into view
	race_pickup_init();
	race_left_panel_init();
	race_runtime_state_reset();
	race_view_update();
	dRally_Sound_pushEffect(1, (car_params[CAMERA_FOLLOW_CAR_IDX].Car&0xff)+25, 0, 0x10000, 0x28000, 0x8000);
	resetCounter(1);
	lap_prev_ticks = 0;
	lap_display_timer = 0;
	lap_record_ticks = 0;
	lap_best_ticks = 0;
	resetCounter(5);
	resetCounter(2);
	race_input_send_active = 0;
}

// The start of a frame: the ticks queued since the last one (counter 5), the lap notice, network input.
static void race_frame_begin(void){

	int 	n;

	resetCounter(4);
	setCounter(5, getCounter(2));
	resetCounter(2);
	racers[MY_CAR_IDX].ActionFlags_r = racers[MY_CAR_IDX].ActionFlags_i;

	n = -1;
	while(++n < 3) if(EXTRA_LOCAL_PLAYER_CAR_IDX[n] >= 0) racers[EXTRA_LOCAL_PLAYER_CAR_IDX[n]].ActionFlags_r = racers[EXTRA_LOCAL_PLAYER_CAR_IDX[n]].ActionFlags_i;

	if((int)lap_notification_timer > 0){

		lap_notification_timer -= frame_tick_delta;

		if((int)lap_notification_timer <= 0){

			dRally_Sound_pushEffect(2, SFX_LAP_RECORD, 0, 0x10000, 0x50000, 0x8000);
			lap_notification_timer = 0;
		}
	}

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE != 0)&&(race_running_flag != 0)) race_multiplayer_state_receive();
#endif // DR_MULTIPLAYER
}

// The local humans' captured inputs (their ActionFlags ring) into Ctrls[], one per queued tick.
static void race_controls_replay(void){

	__DWORD__ 	replayed;
	int 		p, car_idx;

	ctrl_buf_idx = 0;

	if((int)getCounter(5) <= 0) return;

	while(1){

		racers[MY_CAR_IDX].ActionFlags_r--;
		if((int)racers[MY_CAR_IDX].ActionFlags_r < 0) racers[MY_CAR_IDX].ActionFlags_r = 0xf;
		ctrl_buf_idx++;
		racers[MY_CAR_IDX].Ctrls[getCounter(5)-ctrl_buf_idx] = racers[MY_CAR_IDX].ActionFlags[racers[MY_CAR_IDX].ActionFlags_r];
		if((int)ctrl_buf_idx >= (int)getCounter(5)) break;
	}

	// Extra local players (the host's second player in a network race, race_prepare_to_race.c): each
	// extra local player's inputs are captured into their own
	// racers[...].ActionFlags ring buffer by
	// race_input_capture_extra_player(), exactly like player 1's above --
	// but nothing else ever drains that ring buffer into Ctrls[] (the
	// array race_physics_engine.c/race_ai_control.c actually read) for
	// any car except MY_CAR_IDX. Without this, an extra player's car sits
	// with a permanently-zeroed Ctrls[] and never moves, even though
	// ActionFlags is being captured correctly every frame.
	p = -1;
	while(++p < 3){

		car_idx = EXTRA_LOCAL_PLAYER_CAR_IDX[p];
		if(car_idx < 0) continue;

		replayed = 0;
		while(1){

			racers[car_idx].ActionFlags_r--;
			if((int)racers[car_idx].ActionFlags_r < 0) racers[car_idx].ActionFlags_r = 0xf;
			replayed++;
			racers[car_idx].Ctrls[getCounter(5)-replayed] = racers[car_idx].ActionFlags[racers[car_idx].ActionFlags_r];
			if((int)replayed >= (int)getCounter(5)) break;
		}
	}
}

// One physics step of every car (after the start lights): controls, movement, collisions, weapons.
static void race_physics_tick(void){

	int 	k;

	for_each_car(&ai_controls_update_for_car);
	k = -1; while(++k < NUM_OF_CARS) racers[k].WallContact = 0;
	for_each_car(&physics_step_for_car);
	k = -1; while(++k < NUM_OF_CARS) racers[k].CarHitX = 0;
	k = -1; while(++k < NUM_OF_CARS) racers[k].CarHitY = 0;
	race_collision_detection();
	for_each_car(&mines_logic_step_for_car);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		for_each_car(&collision_step_for_car);
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	for_each_car(&car_render_prepare_for_car);
	for_each_car(&machine_gun_logic_step_for_car);
}

// The cars' wall/car hit counters, the push-back of a car that hit another, and the damage of a hit.
static void race_hits_update(void){

	int 	k;

	k = -1;
	while(++k < NUM_OF_CARS){

		if((int)0 < (int)racers[k].WallHitCount) racers[k].WallHitCount--;
		if((int)0 < (int)racers[k].CarHitCount) racers[k].CarHitCount--;

		if(racers[k].WallContact == 1) racers[k].WallHitCount += 2;

		if(racers[k].CarHitX == 1){

			racers[k].XLocation = racers[k].PrevX;
			racers[k].CarHitCount += 2;
		}

		if(racers[k].CarHitY == 1){

			racers[k].YLocation = racers[k].PrevY;
			racers[k].CarHitCount += 2;
		}

		racers[k].PrevY = racers[k].YLocation;
		racers[k].PrevDirection = racers[k].Direction;
		racers[k].PrevX = racers[k].XLocation;

		if((racers[k].WallHitCount == 2)||(racers[k].CarHitCount == 2)){

			if(racers[k].Finished == 0){

				collision_sound_vol = (int)((double)(0x400-car_params[k].Armor)*(double)(racers[k].PushVX*racers[k].PushVX+racers[k].PushVY*racers[k].PushVY));
				if((int)collision_sound_vol > 0x2710) collision_sound_vol = 0x2710;
				car_params[k].Health -= collision_sound_vol;
				if((int)0 > (int)car_params[k].Health) car_params[k].Health = 0;
			}
		}
	}
}

// The player's own crash sounds.
static void race_collision_sounds(void){

	if(!(racers[MY_CAR_IDX].WallContact||racers[MY_CAR_IDX].CarHitX||racers[MY_CAR_IDX].CarHitY)) return;

	collision_sound_vol = (int)(25000.0*sqrt((double)(racers[MY_CAR_IDX].PushVX*racers[MY_CAR_IDX].PushVX+racers[MY_CAR_IDX].PushVY*racers[MY_CAR_IDX].PushVY)));

	if((int)collision_sound_vol > 0x10000) collision_sound_vol = 0x10000;

	if((racers[MY_CAR_IDX].CarHitX != 0)||(racers[MY_CAR_IDX].CarHitY != 0)){

		switch((int)getCounter(3)%3){
		case 0:
			dRally_Sound_pushEffect(5, SFX_CAR_HIT_1, 0, collision_sound_vol, 0x21000, 0x8000);
			break;
		case 1:
			dRally_Sound_pushEffect(5, SFX_METAL, 0, collision_sound_vol, 0x23000, 0x8000);
			break;
		case 2:
			dRally_Sound_pushEffect(5, SFX_CAR_HIT_3, 0, collision_sound_vol, 0x23000, 0x8000);
			break;
		default:
			break;
		}
	}

	ctrl_buf_idx = rand_watcom106()%0x6000;	// (a random pitch, kept in ctrl_buf_idx as the original did)

	switch(racers[MY_CAR_IDX].WallContactType){
	case 0:
		switch((int)getCounter(3)%3){
		case 0:
			dRally_Sound_pushEffect(5, SFX_METAL_HIT, 0, collision_sound_vol, ctrl_buf_idx+0x22000, 0x8000);
			break;
		case 1:
			dRally_Sound_pushEffect(5, SFX_CAR_HIT_2, 0, collision_sound_vol, ctrl_buf_idx+0x22000, 0x8000);
			break;
		case 2:
			dRally_Sound_pushEffect(5, SFX_CAR_HIT_3, 0, collision_sound_vol, ctrl_buf_idx+0x22000, 0x8000);
			break;
		default:
			break;
		}
		break;
	case 1:
		dRally_Sound_pushEffect(5, SFX_CAR_HIT_1, 0, collision_sound_vol, ctrl_buf_idx+0x22000, 0x8000);
		break;
	case 2:
		dRally_Sound_pushEffect(5, SFX_CAR_HIT_2, 0, collision_sound_vol, ctrl_buf_idx+0x22000, 0x8000);
		break;
	case 3:
		dRally_Sound_pushEffect(5, SFX_CAR_HIT_3, 0, collision_sound_vol, ctrl_buf_idx+0x22000, 0x8000);
		break;
	default:
		break;
	}
}

// The tire-slide warning, and the engine sound of the car the camera follows.
static void race_engine_sounds(void){

	float 	speed_fraction;

	if(((int)tire_slide_intensity > 0)&&(slowdown_warning_active == 0)){

		if(((int)car_params[MY_CAR_IDX].Health > 0)&&(racers[MY_CAR_IDX].Finished == 0)){

			if(race_phase == 2){

				dRally_Sound_pushEffect(6, SFX_BRAKES, 0, tire_slide_intensity, 0x28000, 0x8000);
				slowdown_warning_active = 1;
			}
		}
	}

	if((tire_slide_intensity == 0)&&(slowdown_warning_active == 1)){

		dRally_Sound_freeEffectChannel(6);
		slowdown_warning_active = 0;
	}

	tire_slide_intensity = 0;

	// Engine sound (channel 1) follows whichever car the camera is
	// currently presenting, same as the pitch/pushEffect calls
	// elsewhere -- silence it only once THAT car is destroyed or
	// finished, not specifically player 1's (who might not even be
	// the one being watched right now).
	if(((int)car_params[CAMERA_FOLLOW_CAR_IDX].Health <= 0)||(racers[CAMERA_FOLLOW_CAR_IDX].Finished != 0)){

		dRally_Sound_freeEffectChannel(1);
	}

	// Channel 6 here is player 1's own tire-slide/brake warning
	// sound (generated from tire_slide_intensity above, which is
	// always player 1-specific), so it stays tied to MY_CAR_IDX.
	if(((int)car_params[MY_CAR_IDX].Health <= 0)||(racers[MY_CAR_IDX].Finished != 0)){

		dRally_Sound_freeEffectChannel(6);
	}

	speed_fraction = (float)dRMath_abs((double)racers[CAMERA_FOLLOW_CAR_IDX].Speed/(double)car_params[CAMERA_FOLLOW_CAR_IDX].MaxSpeed);
	engine_sound_freq = (int)((double)(5*racers[CAMERA_FOLLOW_CAR_IDX].EnginePitchRange)*(double)speed_fraction+(double)(racers[CAMERA_FOLLOW_CAR_IDX].EnginePitchBase+0x28000));
	dRally_Sound_adjustEffect(1, 0x10000, engine_sound_freq, 0x8000);
}

// Positions and laps, and the countdown to the race's end once (nearly) everybody has stopped.
static void race_positions_and_end_check(void){

	int 	players_stopped;

	race_track_surface_marks();	// POSITION, LAP COUNTER
	race_lap_position_update();	// POSITION, LAP COUNTER
	race_local_players_teleport_update();	// a local player who fell off the screen to just behind the leader

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE == 0)||(mp_race_end_flag == 0)){
#endif // DR_MULTIPLAYER
		race_position_after_kills();
#if defined(DR_MULTIPLAYER)
	}

	if((MULTIPLAYER_ACTIVE == 0)&&(EXTRA_LOCAL_PLAYER_CAR_IDX[0] < 0)){
#endif // DR_MULTIPLAYER
		// Single-player only: end the race as soon as the lone human
		// finishes/dies, without waiting on the AI stragglers. A local
		// N-player race (EXTRA_LOCAL_PLAYER_CAR_IDX[0] >= 0, i.e. at
		// least a player 2) has 2-4 real humans, so it needs the same
		// "wait for all but one car to stop" rule as real multiplayer
		// below (race_sync_counter), not this one -- otherwise the
		// race would end the instant player 1 finishes, even if the
		// other local players are still racing.
		if((racers[MY_CAR_IDX].Finished != 0)||((int)car_params[MY_CAR_IDX].Health <= 0)) race_end_countdown++;
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	current_car_idx = 0;
	race_sync_counter = 0;
	players_stopped = 0;

	if(NUM_OF_CARS > 0){

		while(1){

			if(racers[current_car_idx].Speed <= 0.5f){

				if((racers[current_car_idx].Finished != 0)||((int)car_params[current_car_idx].Health <= 0)){

					race_sync_counter++;
					if(!multiplayer_cpu_car(current_car_idx)) players_stopped++;
				}
			}

			current_car_idx++;
			if(current_car_idx >= NUM_OF_CARS) break;
		}
	}

	if(NUM_OF_CARS-1 <= (int)race_sync_counter){

		race_end_countdown++;
	}
#if defined(DR_MULTIPLAYER)
	else if((MULTIPLAYER_ACTIVE != 0)&&(mp_cpu_count != 0)&&(players_stopped >= NUM_OF_CARS-(int)mp_cpu_count)){

		race_end_countdown++;	// with CPU cars, also once all players are through
	}
#endif // DR_MULTIPLAYER
}

// The race's logic: one tick per 70 Hz timer tick queued since the last frame (counter 5).
static void race_logic_ticks(void){

	if((int)getCounter(5) <= 0) return;

	while(1){

		incCounter(1);

		if((int)getCounter(1) > 0xbe) race_physics_tick();	// after the start lights

#if defined(DR_MULTIPLAYER)
		// the CPU cars' control bytes of this tick (the host), as
		// race_input_capture() sends the player's own
		if((MULTIPLAYER_ACTIVE != 0)&&(race_running_flag != 0)) multiplayer_cpu_ctrls_send((int)getCounter(1) > 0xbe);
#endif // DR_MULTIPLAYER

		race_hits_update();
		race_collision_sounds();
		race_engine_sounds();
		race_positions_and_end_check();

		incCounter(4);
		decCounter(5);
		if((int)getCounter(5) <= 0) break;
	}
}

// The race's keys: screenshot, F1 info screen, TAB panel, F2-F7 options, pause.
static void race_hotkeys(void){

	__DWORD__ 	music_pos;

	if(kmap[DR_SCAN_F12] != 0) race_screenshot_pcx();
	if(kmap[DR_SCAN_F1] != 0){

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			music_pos = race_music_pause_and_reposition();
			race_info_screen_controls();
			dRally_Sound_setPosition(music_pos);
			dRally_Sound_setMasterVolume(0x10000);
			dRally_Sound_pushEffect(1, (car_params[CAMERA_FOLLOW_CAR_IDX].Car&0xff)+25, 0, 0x10000, 0x28000, 0x8000);
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}

	if(!tab_key_held&&kmap[DR_SCAN_TAB]){

		tab_key_held = 1;
		dRally_Race_toggleSettings(RACE_NOTWIDE);
	}

	if(kmap[DR_SCAN_TAB] == 0) tab_key_held = 0;

	if((int)car_params[MY_CAR_IDX].Health <= 0) dRally_Race_setSettings(RACE_NOTWIDE);

	if(kmap[DR_SCAN_F2] != 0){	// MSX

		dRally_Sound_setMusicVolume(dRally_Race_getSettings(RACE_MSX) ? 0 : msx_volume);
		dRally_Race_toggleSettings(RACE_MSX);
		kmap[DR_SCAN_F2] = 0;
	}

	if(kmap[DR_SCAN_F3] != 0){	// SFX

		dRally_Sound_setEffectsVolume(dRally_Race_getSettings(RACE_SFX) ? 0 : sfx_volume);
		dRally_Race_toggleSettings(RACE_SFX);
		kmap[DR_SCAN_F3] = 0;
	}

	if(kmap[DR_SCAN_F4] != 0){	// TEXTURES

		dRally_Race_toggleSettings(RACE_TEXTURES);
		kmap[DR_SCAN_F4] = 0;
	}

	if(kmap[DR_SCAN_F5] != 0){	// SHADOWS

		dRally_Race_toggleSettings(RACE_SHADOWS);
		kmap[DR_SCAN_F5] = 0;
	}

	if(kmap[DR_SCAN_F6] != 0){	// ZOOM (1x / 1.5x / 2x -- see race_view.c)

		race_view_zoom_cycle();
		kmap[DR_SCAN_F6] = 0;
	}

	if(kmap[DR_SCAN_F7] != 0){	// FRAMES PER SECOND counter on/off (race_view.c)

		race_view_fps_toggle();
		kmap[DR_SCAN_F7] = 0;
	}

	if(kmap[DR_SCAN_P] != 0){	// GAME PAUSED
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			music_pos = race_music_pause_and_reposition();
			race_msg(E_GAME_PAUSED);
			race_pause_dialog_show(0);
			dRally_Sound_setPosition(music_pos);
			dRally_Sound_setMasterVolume(0x10000);
			dRally_Sound_pushEffect(1, (car_params[CAMERA_FOLLOW_CAR_IDX].Car&0xff)+25, 0, 0x10000, 0x28000, 0x8000);
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}
}

// COPY TRACK BACKGROUND: the visible part of the track image into the BACKBUFFER (world view, see race_view.c).
static void race_track_background_copy(void){

	int 	m, sub_row, track_row_w;

	// columns copied per row: the view width rounded up past it to a multiple of 4
	track_row_w = (WORLD_VIEW_W+4)&~3;
	m = -1;
	while(++m < WORLD_VIEW_H){

		// TRX_IMA is stored at the race view's native (RACE_SCALE_X x _Y)
		// resolution (see race_memory.c), so each world-space row m
		// corresponds to RACE_SCALE_Y native rows of both TRX_IMA and
		// BACKBUFFER -- everything else here (CURRENT_VIEWPORT_W/X,
		// TRX_VIEWPORT_TL_X/Y, TRX_WIDTH) is deliberately left as the
		// original world-space value and only scaled where used below.
		__POINTER__ src_row0 = TRX_IMA+RS_X(TRX_WIDTH)*RS_Y(TRX_VIEWPORT_TL_Y+m)+RS_X(TRX_VIEWPORT_TL_X);

		sub_row = -1;
		while(++sub_row < RACE_SCALE_Y) memcpy(BACKBUFFER+RACE_BB_STRIDE*(RS_Y(m)+sub_row)+RS_X(WORLD_VIEW_X)+RACE_BB_MARGIN, src_row0+RS_X(TRX_WIDTH)*sub_row, RS_X(track_row_w));
	}
}

// The world and the HUD layer of a frame, drawn into the BACKBUFFER / HUD buffer.
static void race_frame_render(void){

	race_view_update();
	race_viewport_camera_follow();
	race_object_visibility_update();

	race_track_background_copy();
	race_prof_mark(RACE_PROF_TRACK);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		race_spectator_animate_render();
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER
	current_car_idx = -1;
	while(++current_car_idx < NUM_OF_CARS) race_tire_dust_effects();
	race_render_cars();	// RENDER CARS
	race_mines_auxiliary();
	race_prof_mark(RACE_PROF_SPRITES);
	if(dRally_Race_getSettings(RACE_SHADOWS)) race_render_shadows();
	race_prof_mark(RACE_PROF_SHADOWS);
	current_car_idx = -1;
	while(++current_car_idx < NUM_OF_CARS) race_machine_gun_fire();
	current_car_idx = -1;
	while(++current_car_idx < NUM_OF_CARS) race_rocket_fuel_effects();
	race_prof_mark(RACE_PROF_EFFECTS);
	race_sort_objects_by_distance_tick();	// SORT OBJECTS
	race_render_track_objects();	// OBJECTS
	race_prof_mark(RACE_PROF_OBJECTS);
	current_car_idx = -1;
	while(++current_car_idx < NUM_OF_CARS) race_machine_gun_effects();
	race_pickup_popup_text();
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		race_cheat_codes();	// INRACE CHEATS
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER
	race_prof_mark(RACE_PROF_EFFECTS);
	// HUD layer (constant size regardless of zoom): side panel / TAB
	// top-left box, start lights and finish flag, shown at half size in
	// the top-left / top-right corner, and the F7 FPS counter, top centre
	// (race_view.c).
	race_view_hud_panel_begin();
	if((int)getCounter(1) < 0x122) race_start_lights_countdown();
	if(CURRENT_VIEWPORT_W != 0x140){

		if(CURRENT_VIEWPORT_X < 0x40) race_hud_topleft_box_draw();	// box under the panel while it slides
		race_left_panel_render();
	}
	else {

		race_tab_status_panel();
	}

	current_car_idx = -1;
	while(++current_car_idx < NUM_OF_CARS){

		if((racers[current_car_idx].Position == 1)&&(race_final_lap_flag != 0)) race_finish_flag_animation();
	}
	race_view_fps_draw();
	race_view_hud_panel_end();
	race_prof_mark(RACE_PROF_HUD);
}

// The drug effect wearing off, and the side panel sliding in/out (TAB, or when the player is out).
static void race_viewport_slide(void){

	int 	i;

	current_car_idx = 0;
	i = -1;
	while(++i < 4){

		if((int)racers[i].Drug > 0) racers[i].Drug -= frame_tick_delta;
	}

	current_car_idx = 4;

	if(dRally_Race_getSettings(RACE_NOTWIDE)){

		if(CURRENT_VIEWPORT_W > 0x100) CURRENT_VIEWPORT_W -= 4*frame_tick_delta;
		if(CURRENT_VIEWPORT_W < 0x100) CURRENT_VIEWPORT_W = 0x100;
	}
	else {

		if(CURRENT_VIEWPORT_W < 0x140) CURRENT_VIEWPORT_W += 2*frame_tick_delta;
		if(CURRENT_VIEWPORT_W > 0x140) CURRENT_VIEWPORT_W = 0x140;
	}

	CURRENT_VIEWPORT_CENTER_X = CURRENT_VIEWPORT_W/2;
	CURRENT_VIEWPORT_X = 0x140-CURRENT_VIEWPORT_W;
}

// ESC (or, in a network race, the other side aborting): the abort question.
static void race_abort_check(void){

#if defined(DR_MULTIPLAYER)
	if(!(	(!MULTIPLAYER_ACTIVE&&kmap[DR_SCAN_ESCAPE])
		||	(MULTIPLAYER_ACTIVE&&kmap[DR_SCAN_ESCAPE]&&((int)getCounter(1) > 0xc8))
		||	(MULTIPLAYER_ACTIVE&&mp_race_state&&((int)getCounter(1) > 0xc8)))) return;
#else
	if(!kmap[DR_SCAN_ESCAPE]) return;
#endif // DR_MULTPLAYER

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		race_running_flag = 0;
		if(mp_race_state == 0) multiplayer_send_race_event(0xfd);
	}
#endif // DR_MULTIPLAYER

	race_pause_dialog_result = -1;
	race_effect_channels_release();

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE != 0)&&(mp_race_state != 0)){

		race_msg(E_ABOUT_TO_ABORT);
		race_pause_dialog_hide(1);
	}
	else {
#endif // DR_MULTIPLAYER
		race_msg(E_ABORT_RACE);
#if defined(DR_MULTIPLAYER)
	}

	if((MULTIPLAYER_ACTIVE != 0)&&(mp_race_state == 0)) race_pause_dialog_hide(0);
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		race_pause_dialog_show(0);
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	if(race_pause_dialog_result != 1){

		race_pause_dialog_result = 0;
		dRally_Sound_pushEffect(1, (car_params[CAMERA_FOLLOW_CAR_IDX].Car&0xff)+25, 0, 0x10000, 0x28000, 0x8000);
	}
	else {
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			race_player_position_correction();
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE != 0)&&(race_pause_dialog_result == 0)){

		race_running_flag = 1;
		mp_race_state = 0;
	}
#endif // DR_MULTIPLAYER
}

// ___56774h
void race_main(int MyIndex, int NumCars){		// my_position_index, number_of_racers

	int 	n, frames;


	race_setup(MyIndex, NumCars);
	gamepad_race_mode(1);		// gamepads drive the car now (gamepad.c)

	while(1){

		race_frame_begin();
		race_controls_replay();
		race_horn_audio();	// HORNS
		race_pickup_spawn_cycle();
		race_logic_ticks();

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			if(car_params[0].Car != 6) race_difficulty_adjustment();	// (not against the boss)
#if defined(DR_MULTIPLAYER)
		}
		else if(mp_cpu_count != 0){

			multiplayer_cpu_catch_up();
		}

		if((MULTIPLAYER_ACTIVE != 0)&&(race_running_flag != 0)) race_multiplayer_state_send_init();

#endif // DR_MULTIPLAYER
		race_hotkeys();

		race_prof_mark(RACE_PROF_LOGIC);
		frames = __PEEK_FRAME_COUNTER();	// no sleep here: the wait loop below advances the timer

		race_frame_render();

		if((int)race_end_countdown > 0x12c){
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) race_running_flag = 0;
#endif // DR_MULTIPLAYER
			race_effect_channels_release();
			dRally_Sound_pushEffect(2, SFX_RACE_OVER, 0, 0x10000, 0x50000, 0x8000);
			race_msg(E_RACE_OVER);
			race_pause_dialog_show(0);
			race_pause_dialog_result = 1;
		}

		while (frames == __GET_FRAME_COUNTER());
		race_prof_mark(RACE_PROF_WAIT);

		race_view_compose_world();	// zoomed world -> RACE_VGA13_ACTIVESCREEN

		if((int)racers[MY_CAR_IDX].Drug > 0){

			race_drug_effect_distortion();	// distorts the world (before the HUD goes on top)
			race_view_compose_hud();
			race_prof_mark(RACE_PROF_COMPOSE);
			__VGA13_PRESENTSCREEN__();
			race_prof_mark(RACE_PROF_PRESENT);
		}
		else {

			race_view_compose_hud();
			race_prof_mark(RACE_PROF_COMPOSE);
			__VGA13_PRESENTSCREEN__();
			race_prof_mark(RACE_PROF_PRESENT);
			racers[MY_CAR_IDX].Drug = 0;
		}

		race_viewport_slide();
		race_abort_check();

#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE != 0)&&(mp_race_end_flag == 1)){

			race_running_flag = 0;
			multiplayer_send_race_event(0xfc);
			race_pause_dialog_result = -1;
			race_msg(E_CONNECTION_LOST);
			race_pause_dialog_hide(0);
			race_pause_dialog_result = 1;
			car_setup[0].Difficulty = -1;
		}
#endif // DR_MULTIPLAYER

		race_start_tick++;
		if(race_start_tick == 1){

			race_screen_transition_enter();	// ENTERING RACE SCREEN ANIMATION

#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

				if(new_game_first_race != 0){

					race_msg(E_WELCOME);
					race_pause_dialog_show(0);
				}
#if defined(DR_MULTIPLAYER)
			}
#endif // DR_MULTIPLAYER
		}

		if(race_pause_dialog_result != 0) break;
	}

	gamepad_race_mode(0);

	race_screen_transition_exit();	// LEAVING RACE SCREEN ANIMATION
	VGA13_PRESENTCLEARSCREEN();

	n = -1;
	while(++n < NUM_OF_CARS) car_params[n].FinishPosition = racers[n].Position;

	system_exit_callback_clear();
	dRally_Sound_stop();
	dRally_Sound_release();
	race_sync_racer_stats();
	race_free();
	kmap[DR_SCAN_ESCAPE] = 0;
}
