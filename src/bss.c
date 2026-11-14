#include "drally.h"
#include "drally_structs_free.h"
#include "netpage.h"
#include "drally_structs_fixed.h"

#if defined(DR_MULTIPLAYER)
__DWORD__ MULTIPLAYER_ACTIVE;			// DR_MULTIPLAYER
#endif // DR_MULTIPLAYER
char track_name[0x10];
char key_label_table[0xf00];
__POINTER__ bpk_faces[20];
__DWORD__ mp_player_ids[4];
netgame_entry_t netgames_list[4];
palette_rgb_t palette_original[0x100];
palette_rgb_t palette_active[0x100];
record_t race_records[6][18];
__DWORD__ PriceMines;
__DWORD__ PriceSpikedBumpers;
__DWORD__ PriceRocketFuel;
__DWORD__ PriceSabotage;
__POINTER__ bpk_scenecar;
__POINTER__ bpk_tire_frames[4];		// decoded 96x64 frames (loose GIFs, frame96_blit())
__POINTER__ bpk_engine_frames[4];		// ...
__POINTER__ bpk_armor_frames[4];		// ...
__POINTER__ bpk_car_frames[6];			// ...

racer_t racers_table[20];
__DWORD__ market_item_available[4];
char cdrom_drive_path[0xc8];
hof_entry_t hall_of_fame[10];
__DWORD__ CONFIG_SOUND_ADDR;
FILE * pcx_file;
__BYTE__ race_finish_order[0xc];
__BYTE__ signup_slot_used[0x14];
__BYTE__ racer_swap_buf[0x6c];
__POINTER__ bpk_badtit;
__POINTER__ bpk_badsnap;
__POINTER__ bpk_prep4;
__POINTER__ bpk_escbox;
__POINTER__ bpk_prepw1;
__POINTER__ bpk_signline;
__POINTER__ mp_recv_buf;

__POINTER__ bpk_carres;
__POINTER__ bpk_pts_hard;
__POINTER__ bpk_p_pist;
__POINTER__ bpk_pts_easy;
__POINTER__ bpk_facexx;
__POINTER__ pal_copper;
__POINTER__ bpk_rank1c;
__POINTER__ bpk_placing;
__POINTER__ bpk_race_med;
__POINTER__ bpk_p_rank;
__POINTER__ bpk_rankinf1;
__POINTER__ bpk_rankinf2;
__POINTER__ bpk_rankinf3;
__POINTER__ bpk_resupok1;
__POINTER__ bpk_p_name;
__POINTER__ pal_carcol;
__POINTER__ bpk_race_har;
__POINTER__ bpk_mulsbg2;
__POINTER__ bpk_race_eas;
__POINTER__ bpk_pts_med;
int LAP_BEST_100;	
__POINTER__ bpk_mseletx1;
__BYTE__ bpk_15x150_buf[0x2c];

__DWORD__ race_difficulty_idx;
int LAP_PREVIOUS_100;
__POINTER__ bpk_trsnap_ptr1;
int LAP_BEST_MIN;
__POINTER__ bpk_trsnap_ptr2;
__DWORD__ player_race_slot;

__POINTER__ bpk_trsnap_frames[0x13];

int LAP_BEST_SEC;
__DWORD__ lap_best_hundredths;
int LAP_PREVIOUS_MIN;
__DWORD__ mp_received_player_count;
int LAP_PREVIOUS_SEC;
__DWORD__ race_total_minutes;
__POINTER__ bpk_trarr1;
__DWORD__ race_total_seconds;
__POINTER__ bpk_recotxt;
__POINTER__ bpk_f_sma3f;
__POINTER__ bpk_chatlin1;
__POINTER__ bpk_f_med1a;
__POINTER__ bpk_shoptxt1;
__POINTER__ bpk_recobar;
__POINTER__ bpk_15x150;
__POINTER__ pal_bgcop;
__POINTER__ bpk_f_big3a;
__POINTER__ bpk_f_big3d;
__POINTER__ bpk_entertx2;
__POINTER__ bpk_corn3b;
__POINTER__ bpk_fametxt;
__POINTER__ bpk_f_big3b;
__POINTER__ VESA101_DefaultScreenBufferA;
__POINTER__ bpk_shoptxt2;
__POINTER__ bpk_corn3a;
__POINTER__ bpk_cursor;
__POINTER__ bpk_facesel1;
__POINTER__ bpk_f_sma3b;
__POINTER__ VESA101_DefaultScreenBuffer;
__POINTER__ bpk_facearr1;
__POINTER__ bpk_f_sma3a;
__POINTER__ bpk_f_sma3c;
__POINTER__ menu_bpa_license3_buf;
__POINTER__ VESA101_ScreenBufferA;
//__POINTER__ VESA101_ACTIVESCREEN_PTR;
int NUM_OF_LAPS;
__POINTER__ VESA101_BACKGROUND;
kb_control_t kb_control;	
__DWORD__ track_selection_cursor;
__BYTE__ racer_slot_order[4];
chatbox_t chatbox;

__POINTER__ bpk_blacktx1;
__POINTER__ bpk_dealer2b;
__POINTER__ bpk_market1e;
__POINTER__ bpk_reaper_x;
__POINTER__ bpk_blacktx2;
__DWORD__ cursor_anim_frame;
__POINTER__ bpk_carbas2;
__POINTER__ bpk_spons1b;
__POINTER__ bpk_arrows1d;
__POINTER__ bpk_drugdeal;
__POINTER__ bpk_event_2;
__POINTER__ bpk_slidcop2;
__POINTER__ bpk_repaani;
__POINTER__ bpk_statpop4;
__POINTER__ bpk_career_extra;
__POINTER__ bpk_bases4;
__POINTER__ bpk_contani;
__POINTER__ bpk_slidmus2;
__POINTER__ bpk_carname;
__POINTER__ bpk_choo2;
__POINTER__ bpk_slidcur3;
__POINTER__ bpk_maxi1f;
__POINTER__ bpk_volcur2;
__DWORD__ shop_tires_anim_frame;
__DWORD__ shop_section;
__DWORD__ shop_engine_anim_frame;
__DWORD__ palette_pulse_dir;
__DWORD__ car_anim_frame;
__POINTER__ bpk_statbas7;
__DWORD__ shop_repair_anim_frame;
__DWORD__ palette_pulse_scale;
__DWORD__ shop_upgrade_anim_active;
__DWORD__ shop_selected_car_idx;
__DWORD__ shop_car_anim_frame;
__DWORD__ shop_armor_anim_frame;
__DWORD__ market_active_tab;
__DWORD__ sound_pos_cache;
__DWORD__ player_racer_idx;
__DWORD__ player_name_pixel_width;

/*
__DWORD__ cinem_num_frames;       // cinem.c
__DWORD__ cinem_dict_size;       // cinem.c
__DWORD__ cinem_dict_end;       // cinem.c
__BYTE__ * EncodedFrame;    // cinem.c
__BYTE__ * cinem_frame_sfx;      // cinem.c
__BYTE__ * cinem_lzw_table_b;      // cinem.c
__BYTE__ * cinem_lzw_table_c;      // cinem.c
__BYTE__ * cinem_frame_offsets;      // cinem.c
__BYTE__ * DecodedFrame;    // cinem.c
__DWORD__ * cinem_lzw_table_d;     // cinem.c
__BYTE__ * cinem_bitbuf_ptr;      // cinem.c
__DWORD__ cinem_bits_width;       // cinem.c
__DWORD__ LOC_RESET;        // cinem.c
__DWORD__ LOC_END;          // cinem.c
*/

__DWORD__ config_start_count;
__BYTE__ race_schedule[0x6];
__BYTE__ job_target_name[0xb];
__BYTE__ mp_track_list[0xa];
__BYTE__ story_quote_shown[0x13];
__BYTE__ CONFIG_SOUND_TYPE;
__BYTE__ CONFIG_SOUND_IRQ;
__BYTE__ CONFIG_SOUND_DMA;
__BYTE__ story_quotes_shown_count;
rgb24_t transition_palette[0x100];
rgbf_t transition_palette_float[0x100];
pal256_t race_palette;
pal256_t track_palette;
__BYTE__ bpk_entry_temp_buf[0x54b57];

__DWORD__ panel_car_y_offsets[4];
__DWORD__ panel_car_positions[4];
__DWORD__ panel_car_y_fixed[4];
__DWORD__ panel_car_scroll[4];

// Native-resolution buffers are sized RS2(classic byte size).
__BYTE__ track_section_map[RS2(0x3200)]; // native (64x200 classic)

__BYTE__ panel_road_strip[RS2(0x3180)]; // native (24x24 x22 frames classic)
__BYTE__ hud_health_strip[RS2(0x1f80)]; // native (64x21 x6 frames classic)
__BYTE__ font_6x6_glyphs_native[RS2(0x900)]; // native (6x6 x64 glyphs classic), the race font: HUD panel, pickup popups, F1 info screen, pause/race-over message box
__BYTE__ hud_car_damage_strip[RS2(0x800)]; // native (64x32 classic)
__BYTE__ panel_car_strip[RS2(0x5800)]; // native (32x32 x22 frames classic)
__BYTE__ lap_marker_sprites[RS2(0x320)]; // native (8x10 x10 frames classic)
__BYTE__ hud_damage_base_sprite[RS2(0x50)]; // native (8x10 classic) -- dead asset (never loaded), kept sized for the blit's own bounds
car_param_t car_params[4];
car_setup_t car_setup[4];
int X_coord_table[0x100];
int Y_coord_table[0x100];
mine_t mines_state[MINES_MAX];
spectator_t spectators[20];
__DWORD__ track_object_vert_count[100][75];
car_state_t racers[4];
int shadow_vert_idx1[0x100];
int shadow_vert_idx2[0x100];
int shadow_vert_idx3[0x100];
int obj_texture_map[100][100];
__BYTE__ pickups_state[20*PICKUP_STATE_STRIDE];
track_object_t track_3d_objects[100];
track_texture_t track_textures[100];
int TRX_OHI_DAT[0x100];
float TRX_DRV_DAT[0x200];
int race_finish_positions[4];
__POINTER__ RACE_SPLATX_BPK[2];
__POINTER__ RACE_ROCKETX_BPK[2];
__POINTER__ RACE_FLAMEX_BPK[6];
void_cb ctrlaltdel_handler;
int * cos_lookup_table;
int * trig_lookup_table;
__DWORD__ mp_race_end_flag;
__DWORD__ mp_recv_car_idx;
__DWORD__ start_lights_anim_y;
__DWORD__ finish_flag_wave_pos;
__DWORD__ finish_flag_y;
__DWORD__ panel_tick_fixed;
__DWORD__ prev_frame_tick;
__DWORD__ frame_tick_delta;
int track_panel_y_pos[0xa3];
int track_panel_x_pos[0xa4];
__DWORD__ panel_car_slots[8];
__DWORD__ race_input_frame;
__DWORD__ mp_next_send_tick;
__DWORD__ race_running_flag;
__DWORD__ mp_recv_ready;
__DWORD__ counter3_val;
__DWORD__ counter2_val;
float armor_damage_scale[7];
int LAP_RECORD_SEC;
int LAP_RECORD_MIN;
int LAP_RECORD_100;
__DWORD__ num_shadows;
__DWORD__ race_end_countdown;
__DWORD__ collision_sound_vol;
__DWORD__ tire_slide_intensity;
__DWORD__ num_track_objects;
int current_car_idx;

__BYTE__ ______ssss[0xc];
int NUM_OF_OBJECTS;
int camera_center_x;
int camera_center_y;
int NUM_OF_TEXTURES;
__DWORD__ lap_prev_ticks;
__DWORD__ race_input_send_count;
__DWORD__ lap_record_ticks;
int camera_pan_ticks;
int X_Inc;
int Y_Inc;
int X_IncOld;
int Y_IncOld;
__DWORD__ race_input_send_active;
__DWORD__ lap_best_ticks;
__DWORD__ mp_race_state;
__DWORD__ lap_display_timer;
__DWORD__ ai_assist_enabled;
__DWORD__ racers_finished_count;
int MY_CAR_IDX;
int EXTRA_LOCAL_PLAYER_CAR_IDX[3];	// extra players on this keyboard: which car slot local players 2/3/4 drive, or -1 for any not in use (only player 2 is used: the host's second player in a network race, race_prepare_to_race.c)
int CAMERA_FOLLOW_CAR_IDX;	// which car slot the shared camera/engine sound currently follows -- MY_CAR_IDX outside local multiplayer, otherwise whichever local human is currently leading (see race_viewport_camera_follow.c)

__DWORD__ track_lap_cells;
int NUM_OF_CARS;
float car_lateral_vel;
int TRX_HEIGHT_QTR;
__DWORD__ ctrl_buf_idx;
__DWORD__ race_sync_counter;
int race_pause_dialog_result;
int TRX_WIDTH;
int TRX_HEIGHT;
int TRX_WIDTH_QTR;
__POINTER__ SIDEBOM1_BPK;
__POINTER__ RACE_OBSTACLE_BPK;
__POINTER__ GOALNUM2_BPK;
__POINTER__ RACE_PEDESTR_BPK;
__DWORD__ new_game_first_race;
__POINTER__ DAMSLID_BPK;
__POINTER__ GEN_MES_BPK;
__POINTER__ GEN_FLA_BPK;
__POINTER__ TRX_LR1;
__POINTER__ TRX_IMA;
__POINTER__ track_object_data_buf;
__POINTER__ TRX_MAS;
__POINTER__ RACE_SMOKE_BPK;
__POINTER__ RACE_BURN1A_BPK;
__POINTER__ GEN_LAM_BPK;
__POINTER__ CPY_GEN_MES_BPK;
car_spins_t * car_spin_sprites;
__POINTER__ TRX_VAI;
__POINTER__ RACE_BLOWI_BPK;
__POINTER__ BACKBUFFER;
__POINTER__ RASTI1_BPK;
__POINTER__ RACE_SHOTS_BPK;
__POINTER__ RACE_MINES1A_BPK;
__BYTE__ racer_state_packet[0x32];
char TRX_BPA[0xe];
dialog_particle_t dialog_anim_particles[1100];
__DWORD__ sfx_volume;
__DWORD__ msx_volume;
NetPage * net_player_recv_pages[4];
__BYTE__ net_player_ids[0x28];
__BYTE__ net_sync_payloads[5*0x400];	// one 0x400 slot per player -- multiplayer_sync_state_init() clears 5 (was 0x1000: it wiped the variables after it)
__DWORD__ net_player_timestamps[10];
NetPage * net_recv_page;
__POINTER__ net_local_id;
NetPage * net_send_page;
__POINTER__ net_sync_marker;
__DWORD__ CONNECTION_TYPE;
__POINTER__ net_send_buf;
__BYTE__ net_recv_player_ids[0xa];

__POINTER__ VESA101_ACTIVESCREEN_PTR;
