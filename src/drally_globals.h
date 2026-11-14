#ifndef __DRALLY_GLOBALS_H
#define __DRALLY_GLOBALS_H

/*
	Globals with their real type, declared once here instead of as
	"extern __BYTE__ name[];" in every file and read through D(name) -- the
	decompiler's view of them. Defined in bss.c, data.c, multiplayer_data.c.
	(MY_CAR_IDX/NUM_OF_CARS are int: their D() reads were unsigned, but only
	ever in "++n < count" loops and equality tests, where that's the same.)
*/

#include "types.h"

extern __DWORD__ ai_assist_enabled;
extern __DWORD__ car_anim_frame;
extern __DWORD__ career_first_run;
extern __DWORD__ chat_new_message_flag;
extern __DWORD__ chatbox_render_enabled;
extern __DWORD__ cheat_full_health;
extern __DWORD__ cheat_full_rocket_fuel;
extern __DWORD__ cheat_full_turbo;
extern __DWORD__ collision_sound_vol;
extern __DWORD__ counter2_val;
extern __DWORD__ counter3_val;
extern __DWORD__ ctrl_buf_idx;
extern int current_car_idx;
extern __DWORD__ engine_sound_freq;
extern __DWORD__ exit_to_next_screen;
extern __DWORD__ finish_flag_wave_pos;
extern __DWORD__ finish_flag_y;
extern __DWORD__ frame_tick_delta;
extern __DWORD__ inconceivable_event_pending;
extern __DWORD__ info_screen_fade_step;
extern __DWORD__ job_hitman_result;
extern __DWORD__ job_steroids_result;
extern __DWORD__ job_target_racer_idx;
extern __DWORD__ lap_best_hundredths;	// the best lap time's 1/100 s
extern __DWORD__ lap_best_ticks;
extern __DWORD__ lap_display_timer;
extern __DWORD__ lap_notification_timer;
extern __DWORD__ lap_prev_ticks;
extern __DWORD__ lap_record_ticks;
extern __DWORD__ market_active_tab;
extern __DWORD__ mp_max_packet_size;
extern __DWORD__ mp_next_send_tick;
extern __DWORD__ mp_race_end_flag;
extern __DWORD__ mp_race_state;
extern __DWORD__ mp_received_player_count;
extern __DWORD__ mp_recv_car_idx;
extern __DWORD__ mp_recv_ready;
extern __DWORD__ mp_show_results;
extern __DWORD__ mp_state_packet_ready;
extern __DWORD__ multiplayer_in_game;
extern __DWORD__ multiplayer_race_active;
extern __DWORD__ network_game_started;
extern __DWORD__ panel_tick_fixed;
extern __DWORD__ pickup_spawn_timer;
extern __DWORD__ player_crashed_flag;
extern __DWORD__ player_name_pixel_width;
extern __DWORD__ player_race_slot;
extern __DWORD__ player_racer_idx;
extern __DWORD__ post_race_event_type;
extern __DWORD__ prev_frame_tick;
extern __DWORD__ race_count_in_series;
extern __DWORD__ race_difficulty_idx;
extern __DWORD__ race_end_countdown;
extern __DWORD__ race_final_lap_flag;
extern __DWORD__ race_input_frame;
extern __DWORD__ race_input_send_active;
extern __DWORD__ race_input_send_count;
extern __DWORD__ race_phase;
extern __DWORD__ race_position_idx;
extern __DWORD__ race_prize_bonus;
extern __DWORD__ race_prize_level;
extern __DWORD__ race_prize_money;
extern __DWORD__ race_running_flag;
extern __DWORD__ race_start_tick;
extern __DWORD__ race_started_flag;
extern __DWORD__ race_sync_counter;
extern __DWORD__ race_total_minutes;
extern __DWORD__ race_total_seconds;
extern __DWORD__ racers_finished_count;
extern __DWORD__ reaper_event_pending;
extern __DWORD__ return_from_underground;
extern __DWORD__ player_was_leading;
extern __DWORD__ shop_anim_delay;
extern __DWORD__ shop_armor_anim_frame;
extern __DWORD__ shop_car_anim_frame;
extern __DWORD__ shop_engine_anim_frame;
extern __DWORD__ shop_repair_anim_frame;
extern __DWORD__ shop_section;
extern __DWORD__ shop_selected_car_idx;
extern __DWORD__ shop_tires_anim_frame;
extern __DWORD__ shop_upgrade_anim_active;
extern __DWORD__ signup_tier1_offered;
extern __DWORD__ signup_tier2_offered;
extern __DWORD__ sound_pos_cache;
extern __DWORD__ sound_restore_flag;
extern __DWORD__ start_lights_anim_y;
extern __DWORD__ tire_slide_intensity;
extern __DWORD__ track_is_reversed;
extern __DWORD__ track_lap_cells;
extern __DWORD__ track_selection_cursor;
extern __DWORD__ turbo_boost_streak;
extern __DWORD__ underground_market_available;
extern __DWORD__ underground_market_open;
extern __DWORD__ warning_front_played;
extern __DWORD__ warning_rear_played;
extern __DWORD__ warning_slow_played;

// batch 2: also used directly somewhere, or not a __DWORD__
extern float car_lateral_vel;
extern __DWORD__ cursor_anim_frame;
extern __DWORD__ mp_net_session_id;
extern __DWORD__ mp_player_count;
extern int MY_CAR_IDX;
extern int NUM_OF_CARS;
extern int NUM_OF_OBJECTS;
extern int NUM_OF_TEXTURES;
extern __DWORD__ num_shadows;
extern __DWORD__ num_track_objects;
extern __DWORD__ palette_pulse_dir;
extern __DWORD__ palette_pulse_scale;
extern __DWORD__ race_series_idx;
extern __DWORD__ UseWeapons;

// batch 3: small arrays, byte flags, the race palette
extern __DWORD__ market_item_available[4];	// per market item: 1 for sale, 0 sold out, -1 held back from this race
#define MARKET_MINES			0
#define MARKET_SPIKED_BUMPERS	1
#define MARKET_ROCKET_FUEL		2
extern __DWORD__ panel_car_positions[4];
extern __DWORD__ panel_car_scroll[4];
extern __DWORD__ panel_car_slots[8];
extern __DWORD__ panel_car_y_fixed[4];
extern __DWORD__ panel_car_y_offsets[4];
extern __BYTE__ mp_sync_players_ready;
extern __DWORD__ num_selected_tracks;
extern int race_pause_dialog_result;	// -1: undecided, 0: go on, 1: abort/quit

// The menu tables (menu_data.c): one box per menu, its rows' enabled flags and labels.
#pragma pack(push, 1)
typedef struct menubox_s {
	__DWORD__ 	row_n;			// +00 rows
	__DWORD__ 	x;				// +04
	__DWORD__ 	y;				// +08
	__DWORD__ 	row_h;			// +0c
	__DWORD__ 	w;				// +10
	__DWORD__ 	h;				// +14
	__DWORD__ 	row_i;			// +18 the selected row
} menubox_t;
#pragma pack(pop)

extern menubox_t menu_boxes[7];
extern __BYTE__ menu_row_enabled[7][9];
extern char menu_row_labels[7][9][50];

// Batch 4: the remaining plain-typed globals, by defining file.
// bss.c
extern __POINTER__ BACKBUFFER;
extern __POINTER__ bpk_15x150;
extern __BYTE__ bpk_15x150_buf[0x2c];
extern __POINTER__ bpk_armor_frames[4];
extern __POINTER__ bpk_arrows1d;
extern __POINTER__ bpk_badsnap;
extern __POINTER__ bpk_badtit;
extern __POINTER__ bpk_bases4;
extern __POINTER__ bpk_blacktx1;
extern __POINTER__ bpk_blacktx2;
extern __POINTER__ bpk_car_frames[6];
extern __POINTER__ bpk_carbas2;
extern __POINTER__ bpk_carname;
extern __POINTER__ bpk_carres;
extern __POINTER__ bpk_chatlin1;
extern __POINTER__ bpk_choo2;
extern __POINTER__ bpk_contani;
extern __POINTER__ bpk_corn3a;
extern __POINTER__ bpk_corn3b;
extern __POINTER__ bpk_cursor;
extern __POINTER__ bpk_dealer2b;
extern __POINTER__ bpk_drugdeal;
extern __POINTER__ bpk_engine_frames[4];
extern __POINTER__ bpk_entertx2;
extern __BYTE__ bpk_entry_temp_buf[0x54b57];
extern __POINTER__ bpk_escbox;
extern __POINTER__ bpk_event_2;
extern __POINTER__ bpk_f_big3a;
extern __POINTER__ bpk_f_big3b;
extern __POINTER__ bpk_f_big3d;
extern __POINTER__ bpk_f_med1a;
extern __POINTER__ bpk_f_sma3f;
extern __POINTER__ bpk_facearr1;
extern __POINTER__ bpk_faces[20];
extern __POINTER__ bpk_facesel1;
extern __POINTER__ bpk_facexx;
extern __POINTER__ bpk_fametxt;
extern __POINTER__ bpk_market1e;
extern __POINTER__ bpk_maxi1f;
extern __POINTER__ bpk_mseletx1;
extern __POINTER__ bpk_mulsbg2;
extern __POINTER__ bpk_p_name;
extern __POINTER__ bpk_p_pist;
extern __POINTER__ bpk_p_rank;
extern __POINTER__ bpk_placing;
extern __POINTER__ bpk_prep4;
extern __POINTER__ bpk_prepw1;
extern __POINTER__ bpk_pts_easy;
extern __POINTER__ bpk_pts_hard;
extern __POINTER__ bpk_pts_med;
extern __POINTER__ bpk_race_eas;
extern __POINTER__ bpk_race_har;
extern __POINTER__ bpk_race_med;
extern __POINTER__ bpk_rank1c;
extern __POINTER__ bpk_rankinf1;
extern __POINTER__ bpk_rankinf2;
extern __POINTER__ bpk_rankinf3;
extern __POINTER__ bpk_reaper_x;
extern __POINTER__ bpk_recobar;
extern __POINTER__ bpk_recotxt;
extern __POINTER__ bpk_repaani;
extern __POINTER__ bpk_resupok1;
extern __POINTER__ bpk_scenecar;
extern __POINTER__ bpk_shoptxt1;
extern __POINTER__ bpk_shoptxt2;
extern __POINTER__ bpk_signline;
extern __POINTER__ bpk_slidcop2;
extern __POINTER__ bpk_slidcur3;
extern __POINTER__ bpk_slidmus2;
extern __POINTER__ bpk_spons1b;
extern __POINTER__ bpk_statbas7;
extern __POINTER__ bpk_statpop4;
extern __POINTER__ bpk_tire_frames[4];
extern __POINTER__ bpk_trarr1;
extern __POINTER__ bpk_trsnap_frames[0x13];
extern __POINTER__ bpk_trsnap_ptr1;
extern __POINTER__ bpk_trsnap_ptr2;
extern __POINTER__ bpk_volcur2;
extern int camera_center_x;
extern int camera_center_y;
extern int CAMERA_FOLLOW_CAR_IDX;
extern int camera_pan_ticks;
extern __DWORD__ CONFIG_SOUND_ADDR;
extern __BYTE__ CONFIG_SOUND_DMA;
extern __BYTE__ CONFIG_SOUND_IRQ;
extern __BYTE__ CONFIG_SOUND_TYPE;
extern __DWORD__ config_start_count;
extern __POINTER__ CPY_GEN_MES_BPK;
extern void_cb ctrlaltdel_handler;
extern __POINTER__ DAMSLID_BPK;
extern int EXTRA_LOCAL_PLAYER_CAR_IDX[3];
extern __BYTE__ font_6x6_glyphs_native[RS2(0x900)];
extern __POINTER__ GEN_FLA_BPK;
extern __POINTER__ GEN_LAM_BPK;
extern __POINTER__ GEN_MES_BPK;
extern __POINTER__ GOALNUM2_BPK;
extern __BYTE__ hud_car_damage_strip[RS2(0x800)];
extern __BYTE__ hud_damage_base_sprite[RS2(0x50)];
extern __BYTE__ hud_health_strip[RS2(0x1f80)];
extern __BYTE__ job_target_name[0xb];
extern char key_label_table[0xf00];
extern int LAP_BEST_100;
extern int LAP_BEST_MIN;
extern int LAP_BEST_SEC;
extern __BYTE__ lap_marker_sprites[RS2(0x320)];
extern int LAP_PREVIOUS_100;
extern int LAP_PREVIOUS_MIN;
extern int LAP_PREVIOUS_SEC;
extern int LAP_RECORD_100;
extern int LAP_RECORD_MIN;
extern int LAP_RECORD_SEC;
extern __POINTER__ menu_bpa_license3_buf;
extern __DWORD__ mp_player_ids[4];
extern __POINTER__ mp_recv_buf;
extern __BYTE__ mp_track_list[0xa];
extern __DWORD__ msx_volume;
extern __DWORD__ MULTIPLAYER_ACTIVE;
extern __POINTER__ net_local_id;
extern __BYTE__ net_player_ids[0x28];
extern __DWORD__ net_player_timestamps[10];
extern __BYTE__ net_recv_player_ids[0xa];
extern __POINTER__ net_send_buf;
extern __BYTE__ net_sync_payloads[5*0x400];
extern __DWORD__ new_game_first_race;
extern int NUM_OF_LAPS;
extern __POINTER__ pal_carcol;
extern __BYTE__ panel_car_strip[RS2(0x5800)];
extern __BYTE__ panel_road_strip[RS2(0x3180)];
extern __BYTE__ pickups_state[];
extern __DWORD__ PriceMines;
extern __DWORD__ PriceRocketFuel;
extern __DWORD__ PriceSabotage;
extern __DWORD__ PriceSpikedBumpers;
extern __POINTER__ RACE_BLOWI_BPK;
extern __POINTER__ RACE_BURN1A_BPK;
extern __BYTE__ race_finish_order[0xc];
extern int race_finish_positions[4];
extern __POINTER__ RACE_FLAMEX_BPK[6];
extern __POINTER__ RACE_MINES1A_BPK;
extern __POINTER__ RACE_OBSTACLE_BPK;
extern __POINTER__ RACE_PEDESTR_BPK;
extern __POINTER__ RACE_ROCKETX_BPK[2];
extern __BYTE__ race_schedule[0x6];
extern __POINTER__ RACE_SHOTS_BPK;
extern __POINTER__ RACE_SMOKE_BPK;
extern __POINTER__ RACE_SPLATX_BPK[2];
extern __BYTE__ racer_slot_order[4];
extern __BYTE__ racer_state_packet[0x32];
extern __BYTE__ racer_swap_buf[0x6c];
extern __POINTER__ RASTI1_BPK;
extern __DWORD__ sfx_volume;
extern __POINTER__ SIDEBOM1_BPK;
extern __BYTE__ signup_slot_used[0x14];
extern __BYTE__ story_quote_shown[0x13];
extern __BYTE__ story_quotes_shown_count;
extern char track_name[0x10];
extern __POINTER__ track_object_data_buf;
extern int track_panel_x_pos[0xa4];	// speedometer arc points (race_left_panel_init.c), native
extern int track_panel_y_pos[0xa3];
extern __BYTE__ track_section_map[RS2(0x3200)];
extern char TRX_BPA[0xe];
extern float TRX_DRV_DAT[0x200];
extern int TRX_HEIGHT;
extern int TRX_HEIGHT_QTR;
extern __POINTER__ TRX_IMA;
extern __POINTER__ TRX_LR1;
extern __POINTER__ TRX_MAS;
extern int TRX_OHI_DAT[0x100];
extern __POINTER__ TRX_VAI;
extern int TRX_WIDTH;
extern int TRX_WIDTH_QTR;
// The 640x480 menu screen (VESA mode 101h) the VESA101_* buffers hold: the byte
// offset of pixel (x, y) is MENU_XY(x, y). (The race view has its own, RACE_BB_STRIDE/RACE_SCREEN_W.)
#define MENU_W			640
#define MENU_H			480
#define MENU_XY(x, y)	(MENU_W*(y)+(x))
extern __POINTER__ VESA101_ACTIVESCREEN_PTR;
extern __POINTER__ VESA101_BACKGROUND;	// 640*480
extern __POINTER__ VESA101_DefaultScreenBuffer;
extern __POINTER__ VESA101_DefaultScreenBufferA;
extern __POINTER__ VESA101_ScreenBufferA;
extern int X_Inc;
extern int X_IncOld;
extern int Y_Inc;
extern int Y_IncOld;
// car_data.c
extern const __DWORD__ armor_enc_table[][0x10];
extern const __DWORD__ car_enc_table[][0x40];
extern const __DWORD__ engine_enc_table[][0x18];
extern const __DWORD__ tires_enc_table[][0xc];
// data.c
extern __DWORD__ ChatMaximized;
extern __DWORD__ copper_palette_scroll;
extern int CURRENT_VIEWPORT_CENTER_X;
extern int CURRENT_VIEWPORT_H;
extern int CURRENT_VIEWPORT_W;
extern int CURRENT_VIEWPORT_X;
extern __DWORD__ difficulty;
extern __DWORD__ MP_MONEY;
extern const __BYTE__ track_order[];
extern int TRX_VIEWPORT_TL_X;
extern int TRX_VIEWPORT_TL_Y;
// video_memory.c
extern __BYTE__ *RACE_VGA13_ACTIVESCREEN;
extern __BYTE__ RACE_VGA13_ACTIVESCREEN_2[RS_X(320)*RS_Y(240)];
extern __BYTE__ VESA101_ACTIVESCREEN[640*480];
extern __BYTE__ *VGA13_ACTIVESCREEN;
extern __BYTE__ VGA13_ACTIVESCREEN_2[320*240];
// keyboard.c
extern __BYTE__ kmap[256];
// menu_data.c
extern const __DWORD__ continue_anim_enc[];
extern const char difficulty_names[][0x18];
extern const __DWORD__ repair_anim_enc[];
// multiplayer_data.c
extern __DWORD__ mp_channel_base;
extern __DWORD__ MP_ERROR;
// race_assets_load.c
extern __BYTE__ TRX_BLO_TAB[0x100];
extern __BYTE__ TRX_LIT_TAB[0x100];
extern __BYTE__ TRX_SKI_TAB[0x100];
extern __BYTE__ VARJO_TAB[0x100];
// race_view.c
extern __POINTER__ RACE_HUD_PANEL_BUFFER;
extern int WORLD_VIEW_CX;
extern int WORLD_VIEW_CY;
extern int WORLD_VIEW_H;
extern int WORLD_VIEW_W;
extern int WORLD_VIEW_X;
// racers_roster_initialize.c
extern const char name_list[0x14][0xb];
// savegame_save_menu.c
extern const __BYTE__ text_input_allowed_chars[];

// Batch 5: globals some files used to declare with another type.
extern __DWORD__ CONNECTION_TYPE;		// 0 not connected, 2 network
extern int X_coord_table[0x100];		// track objects' vertices (-SCE.BPK), world coordinates
extern int Y_coord_table[0x100];
extern int shadow_vert_idx1[0x100];		// shadow triangles: vertex indexes into X/Y_coord_table
extern int shadow_vert_idx2[0x100];
extern int shadow_vert_idx3[0x100];
extern char cdrom_drive_path[0xc8];		// CDROM.INI
extern __DWORD__ mp_session_timestamp;	// multiplayer_data.c
extern const char track_display_names[][0xf];	// menu_data.c
extern const float ai_diff_speed_up[6];		// race_difficulty_adjustment.c: rubber band, per difficulty
extern const float ai_diff_slow_down[6];
// system_exit_callback_state.c
extern __BYTE__ exit_flag;
extern __BYTE__ exit_callback_enabled;
extern int game_state_a;
extern int game_state_b;

// Raw asset buffers (bss.c), whatever their content
extern __POINTER__ bpk_f_sma3a;	// fonts, viewed as font16x16_t by font_16x16_format_print.c
extern __POINTER__ bpk_f_sma3b;
extern __POINTER__ bpk_f_sma3c;
extern __POINTER__ pal_copper;		// copper.pal: players' car colours (rgb24_t)
extern __POINTER__ pal_bgcop;		// bgcop.pal

// bss.c
extern FILE * pcx_file;					// the screenshot being written (screenshot_save_pcx.c)
extern float armor_damage_scale[7];	// per car: how much of a hit armour lets through
extern __DWORD__ track_object_vert_count[100][75];
extern int obj_texture_map[100][100];

#endif // __DRALLY_GLOBALS_H
