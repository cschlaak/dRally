#ifndef __DRALLY_FUNCTIONS_H
#define __DRALLY_FUNCTIONS_H

/*
	Prototypes of the functions other files call, taken from their
	definitions and grouped by the file that defines them (included by
	drally.h). Subsystems with their own header keep theirs (bpa.h, bpk.h,
	drmemory.h, watcom106.h, net_transport.h, race_loose_assets.h,
	drally_fonts.h, sound_internal.h, pcx.h, ...).
*/

// asset_integrity_check.c
void asset_integrity_check(void);

// backbuffer_text6x6_draw.c
void race_text6x6_draw(__BYTE__ * dst, int stride, const char * text);
void backbuffer_text6x6_native_draw_xy(const char * s, int x, int y);

// bpa_entry.c
void asset_fatal_error(const char * err);
void bpa_read_entry(const char * bpa_fname, __POINTER__ dst, size_t dst_size, const char * bpa_entry);
__POINTER__ bpa_read_entry_alloc(const char * bpa_fname, const char * bpa_entry, size_t * size);

// bpk.c

// frame96_blit.c
void frame96_blit(int dest_x, int dest_y, int aFrameIdx, const __BYTE__ * aFrames);

// car_market_panel_draw.c
void shop_car_market_panel_draw(void);

// car_repair_cost_calculate.c
__DWORD__ car_repair_cost_calculate(void);

// career_assets_load.c
void career_assets_load(void);

// career_progress_gate_update.c
void career_progress_gate_update(void);

// cdcheck_data_file_validate.c
int cdcheck_data_file_validate(void);

// cdrom_ini_read.c
void cdrom_ini_read(void);

// chat_window_input_loop.c
void chatbox_window_refresh(void);

// chatbox.c
void dRChatbox_clear(void);
int dRChatbox_getFont(int line);
char *dRChatbox_getLine(int line);
void dRChatbox_push(const char * line, int col);

// chatbox_lines_redraw.c
void chatbox_lines_redraw(void);

// chatbox_render_maximized.c
void chatbox_render_maximized(void);

// chatbox_render_minimized.c
void chatbox_render_minimized(void);

// cinem.c
void cinem_play_with_music(const char * a_haf_file, int a_msx_fmt, const char * a_msx_file, int a_sfx_fmt, const char * a_sfx_file, int a_skip, int a_height);

// config_file.c
void CONFIG_READ(void);
void CONFIG_WRITE(void);

// controls_key_config_validate.c
__DWORD__ controls_key_config_validate(void);

// controls_labels_build.c
void controls_labels_build(void);

// cursor_animate_present.c
void cursor_animate_present(__DWORD__ x, __DWORD__ y);

// cursor_clear_present.c
void cursor_clear_present(__DWORD__ x, __DWORD__ y);

// video_memory.c
__DWORD__ VESA101_CHECKBANKS(void);
void VESA101_PRESENTBOTTOMSCREEN(void);
void VESA101_PRESENTRECTANGLE(__DWORD__ offset, __POINTER__ src, __DWORD__ w, __DWORD__ h);
void VESA101_PRESENTSCREEN(void);

// display_config_read.c
void display_config_fullscreen_save(__BYTE__ fullscreen);
void display_config_read(SDL_ScaleMode * scale_race, SDL_ScaleMode * scale_menu, __BYTE__ * integer_scale, __BYTE__ * fullscreen);

// display_wait_cycles_stub.c
void display_wait_cycles(int cycle_count);


// sdl_display.c
void DISPLAY_CLEAR_PALETTE(void);
void DISPLAY_GET_PALETTE(unsigned char * dst);
void __DISPLAY_GET_PALETTE_COLOR(unsigned char * dst, unsigned char n);
void __DISPLAY_SET_PALETTE_COLOR(int blue, int green, int red, int palette_index);
unsigned int __GET_FRAME_COUNTER(void);
unsigned int __PEEK_FRAME_COUNTER(void);
void __PRESENTSCREEN__(void);
void __RACE_VGA13_SETMODE(void);
void __VESA101_SETMODE(void);
void __VGA13_PRESENTSCREEN__(void);
void __VGA13_SETMODE(void);
void __VGA3_SETMODE(void);
void __VRETRACE_WAIT_FOR_START(void);
void dRally_Display_toggleFullscreen(void);
void __WAIT_5(void);

// drmemory.c
void dRally_Memory_clean(void);
void dRally_Memory_init(void);

// emergency_exit_cleanup.c
void emergency_exit_cleanup(void);

// esp_fatal_error.c
void esp_fatal_error(int err_n, ...);

// events.c
void IO_Loop(void);

// final_challenge_signup.c
void final_challenge_signup_show(void);

// font_render_solid.c
void font_render_solid(const char * text, __DWORD__ dst_offset);
int font_text_width_solid(const char * s);

// font_text_half_width_ui.c
int font_text_half_width_ui(const char * text);

// font_text_width_heading.c
__DWORD__ font_text_width_heading(const char * text);

// font_text_width_measure.c
int font_text_width_measure(const char * text);

// font_text_width_ui.c
int font_text_width_ui(const char * text);

// frame_palette_cycle_and_hotkeys.c
void frame_palette_cycle_and_hotkeys(void);

// frame_tasks_and_multiplayer_poll.c
void frame_tasks_and_multiplayer_poll(void);

// util.c
__DWORD__ GET_FILE_SIZE(const char * file_name);
__DWORD__ MULSHIFT(__DWORD__ d0, __DWORD__ d1);
void str_trim_inplace(char * s);

// game_main_entry.c
void game_init(void);

// game_startup_sequence.c
void game_startup_sequence(void);

// gameover_hall_of_fame_border_draw.c
void gameover_hall_of_fame_border_draw(int x, int y, int width, int height);

// gfx.c
void gfx_triangle_draw_filled(__BYTE__ fill_color, int Y3, int X3, int Y2, int X2, int Y1, int X1);
void gfx_triangle_draw_shaded(__BYTE__ * shade_table, int Y3, int X3, int Y2, int X2, int Y1, int X1);
void gfx_triangle_draw_textured(int Z3, int Y3, int X3, int Z2, int Y2, int X2, int Z1, int Y1, int X1);

// hud_damage_percentage_draw.c
__DWORD__ hud_damage_percentage_draw(__POINTER__ glyph_sheet, __DWORD__ glyph_width, __DWORD__ glyph_height, int damage_value, __DWORD__ glyph_row, __DWORD__ dst_offset, int alignment_shift, __DWORD__ hundreds_offset);

// input_poll_char.c
__BYTE__ input_poll_char(void);

// input_poll_key.c
__BYTE__ input_poll_key(void);

// input_wait_for_continue.c
void input_wait_for_continue(void);

// intro_animation_play.c
void intro_animation_play_startup(void);

// keyboard.c
void dRally_Keyboard_break(SDL_Scancode code);
void dRally_Keyboard_init(void);
void dRally_Keyboard_make(SDL_Scancode code, SDL_Keymod mod);
void dRally_Keyboard_padBreak(__BYTE__ key);
void dRally_Keyboard_padMake(__BYTE__ key);
__BYTE__ dRally_Keyboard_popLastChar(void);
__BYTE__ dRally_Keyboard_popLastKey(void);

// loanshark_offer_panel.c
void loanshark_offer_denied_panel_draw(void);
void loanshark_offer_panel_draw(void);

// loanshark_repayment_event.c
__DWORD__ loanshark_repayment_event_apply(void);

// market_continue_panel.c
void market_continue_panel_draw(void);

// market_held_from_race_panel.c
void market_held_from_race_panel_draw(void);

// market_item_info_box.c
void market_item_info_box_draw(int itemIndex);
void market_purchase_result_panel_draw(int itemIndex);

// market_loan_paid_back_panel.c
void market_loan_paid_back_panel_draw(void);

// market_loanshark_panel.c
void market_loanshark_panel_draw(void);

// market_item_panel.c
void market_item_panel_draw(int item);

// market_navigate_left.c
void market_navigate_left(void);

// market_navigate_right.c
void market_navigate_right(void);

// market_out_of_stock_panel.c
void market_out_of_stock_panel_draw(void);

// market_sabotage_panel.c
void market_sabotage_panel_draw(void);

// market_screen_background.c
void market_screen_background_draw(void);

// market_select_loanshark_tab.c
void market_select_loanshark_tab(void);

// market_select_mines_tab.c
void market_select_mines_tab(void);

// memory_alloc_or_exit.c
__POINTER__ allocateMemory(__DWORD__ size);

// memory_requirements_check.c
__DWORD__ DPMI_GET_FREE_MEMORY_INFORMATION(void);
void memory_requirements_check(void);

// menu_assets_bundle.c
void menu_assets_free_common(void);
void menu_assets_free_gameplay(void);
void menu_assets_free_race(void);
void menu_assets_free_race_prep(void);
void menu_assets_load_common(void);
void menu_assets_load_gameplay(void);
void menu_assets_load_race_prep(void);
void menu_vesa_screen_alloc(void);

// menu_attract_mode.c
void menu_attract_mode_run(void);

// menu_blit.c
void menu_blit(__BYTE__ * dst, const __BYTE__ * src, int w, int h);
void menu_blit_transparent(__BYTE__ * dst, const __BYTE__ * src, int w, int h);

// menu_box_draw.c
void menu_box_draw(__DWORD__ menu_idx, __DWORD__ draw_active);

// menu_configure.c
void menu_configure_show(void);

// menu_credits_sequence.c
void menu_credits_sequence_run(void);

// menu_cursor_preview_animate.c
void menu_cursor_preview_animate(__DWORD__ cursor_x, __DWORD__ cursor_y, __DWORD__ cursor_x_offset, __DWORD__ show_car_preview, __DWORD__ preview_base_x, __DWORD__ preview_base_y);

// menu_hall_of_fame.c
void menu_hall_of_fame_show(void);

// menu_keyboard_bindings.c
void menu_keyboard_bindings_show(void);

// menu_main.c
void menu_main(void);

// menu_money_account_check.c
__DWORD__ menu_money_account_check(int value);

// menu_network_toggle.c
void menu_network_connection_toggle(void);

// menu_palette_fade_transition.c
void menu_palette_fade_transition_show(void);

// menu_race_network.c
void menu_race_network_show(void);

// menu_selection_loop.c
int menu_selection_loop_run(__DWORD__ menu_index);
void menu_tire_icon_spin_update(__DWORD__ menu_index);

// menu_start_new_game_setup.c
void menu_start_new_game_setup_reset(void);

// menu_start_racing.c
void menu_start_racing_show(void);

// menu_track_preview_blit.c
void menu_track_preview_blit(void);

// menu_welcome_message.c
void menu_welcome_message_show(void);

// menu_yes_no_prompt.c
int menu_yes_no_prompt_run(int x, int y, __DWORD__ allow_escape_cancel, __BOOL__ * is_yes_selected);

// message_box_wait_key.c
void message_box_wait_for_key(const char * message);

// mp_net_sync_tick.c
void mp_net_sync_tick(void);

// multiplayer_answer_received.c
__DWORD__ multiplayer_answer_received(__DWORD__ answer_byte);

// multiplayer_connection_setup.c
__DWORD__ multiplayer_connection_setup(void);

// multiplayer_error_exit.c
void multiplayer_error_exit(void);

// multiplayer_joined_game_setup.c
void multiplayer_joined_game_setup_apply(int StartingMoney);

// multiplayer_menu_setup.c
void multiplayer_menu_setup_apply(void);

// multiplayer_net_broadcast_state.c
void multiplayer_net_broadcast_state(__DWORD__ state_code, __DWORD__ player_count);

// multiplayer_net_connect.c
__DWORD__ multiplayer_net_connect(void);

// multiplayer_net_disconnect.c
void multiplayer_net_disconnect(void);

// multiplayer_net_init.c
__DWORD__ multiplayer_net_init(void);

// multiplayer_net_receive_packets.c
void multiplayer_net_receive_packets(void);

// multiplayer_net_send_receive.c
void multiplayer_net_flush_send_buffer(void);
void multiplayer_net_receive(void);

// multiplayer_netgame_host_init.c
__DWORD__ multiplayer_get_player_count(void);

// multiplayer_new_game_setup.c
void multiplayer_new_game_setup_show(int menu_action);

// multiplayer_player_list_sort.c
void multiplayer_player_list_sort(__DWORD__ left_index, __DWORD__ right_index);

// multiplayer_player_slots_sort.c
__DWORD__ multiplayer_sync_payloads_collect(__DWORD__ payload_size, __POINTER__ * payload_ptrs);

// multiplayer_race_sync_start.c
void multiplayer_race_sync_start(__DWORD__ sync_slot);

// multiplayer_results_table_draw.c
void multiplayer_results_table_draw(void);

// multiplayer_send_race_event.c
void multiplayer_send_race_event(__DWORD__ msg_byte);

// multiplayer_slot_sync_broadcast.c
void multiplayer_slot_sync_broadcast(void);

// multiplayer_sync_state_init.c
void multiplayer_sync_state_init(void);

// multiplayer_track_selection.c
void multiplayer_track_selection_setup(void);

// multiplayer_wait_all_players.c
__DWORD__ multiplayer_wait_all_players(__DWORD__ packet_type, __DWORD__ expected_players, __POINTER__ payload, int payload_size);

// multiplayer_wait_all_players_simple.c
__DWORD__ multiplayer_wait_all_players_simple(__DWORD__ packet_type, __DWORD__ expected_players);

// multiplayer_wait_for_host_start.c
__DWORD__ multiplayer_wait_for_host_start(__DWORD__ panel_x, __DWORD__ panel_y, __DWORD__ channel_id);

// multiplayer_wait_for_tick.c
void multiplayer_wait_for_tick(__DWORD__ target_tick);

// multiplayer_waiting_blink_update.c
void multiplayer_waiting_blink_update(void);

// netgames_browser_loop.c
void netgames_browser_loop_run(void);

// netgames_list_draw.c
void netgames_list_draw_panel(__DWORD__ panel_x, __DWORD__ panel_y, __DWORD__ selected_slot);

// netpage_packet_read.c
int netpage_packet_read(__POINTER__ packet_out, int packet_type);

// netpage_packet_write.c
void netpage_packet_write(__POINTER__ data_buf, __BYTE__ data_size, __BYTE__ packet_type);

// netpage_reset_all.c
void netpage_reset_all(void);

// netpage_write_repeated_byte.c
void netpage_write_repeated_byte(__BYTE__ byte_value);

// network_config_read.c
void network_config_read(char * server, int server_size, int * port);

// new_game_config.c
void new_game_config_read(int * car, int * money, int * points);

// pal.c
void palette_gradient_accent_set(__DWORD__ f1, __DWORD__ f2, __DWORD__ f3);
void palette_gradient_range_set(__DWORD__ f1, __DWORD__ f2, __DWORD__ f3);
void palette_load_by_name(const char * pal_name);
void palette_menu_load(void);
void setIntensitypalette_active(__DWORD__ i);

// palette_gradient_apply.c
void palette_gradient_apply(__DWORD__ color_r, __DWORD__ color_g, __DWORD__ color_b);

// palette_gradient_build.c
void palette_gradient_build(int palette_index, float red, float green, float blue);

// palette_pulse_update.c
void palette_pulse_update(void);

// palette_upload_full.c
__BYTE__ palette_color_scale(__DWORD__ color_value, __DWORD__ scale_factor);
void palette_upload_full(void);

// palx.c
void palette_and_music_fade_out(void);
void palette_fade_in(void);
void palette_fade_out(void);

// panel_background_with_bars_draw.c
void panel_background_with_bars_draw(__DWORD__ panel_x, __DWORD__ panel_y, __DWORD__ panel_w, __DWORD__ panel_h);

// panel_player_status.c
void panel_player_status_draw(void);

// pcx_rle_emit_run.c
__DWORD__ pcx_rle_emit_run(__DWORD__ run_value, __DWORD__ run_count);

// pcx_rle_row_encode.c
void pcx_rle_row_encode(__BYTE__ * row_p, int row_size);

// player_palette_apply.c
void player_palette_apply(void);

// player_penalty_apply.c
__DWORD__ player_penalty_apply(void);

// player_profile_setup_dialog.c
__DWORD__ player_profile_setup_dialog_run(__DWORD__ show_confirmation);

// pre_race_transition_sequence.c
void pre_race_transition_sequence_run(__DWORD__ transition_mode);

// race_ai_control.c
void race_ai_control(int idx);

// race_assets_load.c
void race_assets_load(void);

// race_cheat_codes.c
void race_cheat_codes(void);

// race_collision_detection.c
void race_collision_detection(void);

// race_difficulty_adjustment.c
void race_difficulty_adjustment(void);

// race_drug_effect_distortion.c
void race_drug_effect_distortion(void);

// race_emergency_exit_handler.c
void race_emergency_exit_handler(void);

// race_fadeout_audio_palette.c
void race_fadeout_audio_palette(void);

// race_finish_flag_animation.c
void race_finish_flag_animation(void);

// race_finish_flag_init.c
void race_finish_flag_init(void);

// race_horn_audio.c
void race_horn_audio(void);

// race_hud_status_panel.c
void DamageWarning(void);
void race_hud_topleft_box_draw(void);

// race_info_screen_controls.c
void race_info_screen_controls(void);

// race_info_screen_palette.c
void race_info_palette_apply(void);
void race_info_palette_zero_and_load(void);
void race_info_screen_fade_in(void);
void race_info_screen_fade_out(void);

// race_input_capture.c
void race_input_capture(void);

// race_lap_position_update.c
void race_lap_position_update(void);

// race_left_panel_init.c
void race_left_panel_init(void);

// race_left_panel_render.c
void race_left_panel_render(void);

// race_local_players_teleport.c
void race_local_players_teleport_init(void);
void race_local_players_teleport_update(void);

// race_machine_gun_effects.c
void race_machine_gun_effects(void);

// race_machine_gun_fire.c
void race_machine_gun_fire(void);

// race_machine_gun_logic.c
void race_machine_gun_logic(void);

// race_main.c
void race_main(int MyIndex, int NumCars);

// race_mines_auxiliary.c
void race_mines_auxiliary(void);

// race_mines_logic.c
void race_mines_logic(void);

// race_multiplayer_state_receive.c
void race_multiplayer_state_receive(void);

// race_multiplayer_state_send.c
void race_multiplayer_state_send_init(void);

// race_object_visibility_update.c
void race_object_visibility_update(void);

// race_pause_dialog_animation.c
void race_pause_dialog_hide(__DWORD__ prompt_mode);
void race_pause_dialog_show(__DWORD__ auto_close);

// race_physics_engine.c
void race_physics_engine(void);

// race_pickup_init.c
void race_pickup_init(void);

// race_pickup_popup_text.c
void race_pickup_popup_text(void);

// race_pickup_spawn_cycle.c
void race_pickup_spawn_cycle(void);

// race_pickups_logic.c
void race_pickups_logic(void);

// race_player_position_correction.c
void race_player_position_correction(void);

// race_position_after_kills.c
void race_position_after_kills(void);

// race_prepare_to_race.c
void race_prepare_to_race_show(int NumCars);

// race_racer_parameters_init.c
void race_racer_parameters_init(void);

// race_racers_state_init.c
void race_racers_state_init(void);

// race_render_cars.c
void race_render_cars(void);

// race_render_shadows.c
void race_render_shadows(void);

// race_render_track_objects.c
void race_render_track_objects(void);

// race_result_bonus_events.c
void race_result_inconceivable_show(void);
void race_result_reaper_show(void);
void race_result_winning_streak_show(void);

// race_result_hitman_job.c
__DWORD__ race_result_hitman_job_apply(void);

// race_result_lapped.c
void race_result_lapped_show(void);

// race_result_no_repair_money.c
void race_result_no_repair_money_show(void);

// race_result_steroids_job.c
int race_result_steroids_job_apply(void);

// race_result_too_slow.c
void race_result_too_slow_show(void);

// race_results_car_palette_build.c
void race_results_car_palette_build(__DWORD__ palette_offset, float color_r, float color_g, float color_b);

// race_results_continue_prompt_bg.c
void race_results_continue_prompt_bg_restore(void);

// race_results_continue_prompt_blink.c
void race_results_continue_prompt_blink_update(void);

// race_results_frames_draw.c
void race_results_frames_draw(void);

// race_results_points.c
void race_results_points_apply(int difficulty, __DWORD__ show_screen);

// race_results_podium_render.c
void race_results_podium_render(__DWORD__ podium_size, __POINTER__ sorted_racer_ids);

// race_results_rankings_render.c
void race_results_rankings_render(int racer_count);

// race_results_summary_screen.c
void race_results_summary_screen_show(void);

// race_reverse_track_mode.c
void race_reverse_track_mode(void);

// race_rocket_fuel_effects.c
void race_rocket_fuel_effects(void);

// race_runtime_state_reset.c
void race_runtime_state_reset(void);

// race_screen_transition.c
void race_screen_transition_enter(void);
void race_screen_transition_exit(void);

// race_screenshot_pcx.c
void race_screenshot_pcx(void);

// race_signup_randomize.c
void race_signup_randomize(__DWORD__ spawn_chance_divisor);

// race_sort_objects_by_distance.c
void race_sort_objects_by_distance_tick(void);

// race_spectator_animate_render.c
void race_spectator_animate_render(void);

// race_spectator_collisions.c
void race_spectator_collisions(void);

// race_start_lights_countdown.c
void race_start_lights_countdown(void);

// race_sync_racer_stats.c
void race_sync_racer_stats(void);

// race_tab_status_panel.c
void race_tab_status_panel(void);

// race_texture_triangle_map.c
void race_texture_triangle_map(void);

// race_tire_dust_effects.c
void race_tire_dust_effects(void);

// race_track_info_load.c
void race_track_info_load(void);

// race_track_surface_marks.c
void race_car_wheel_points_update(int n);
void race_car_wheel_points_settle(int n);
void race_track_surface_marks(void);

// race_tree_texture_shading.c
void race_tree_texture_shading(void);

// race_trig_lookup_init.c
void race_trig_lookup_init(void);

// race_vga13_clear_present.c
void VGA13_PRESENTCLEARSCREEN(void);

// race_view.c
void race_view_compose_hud(void);
void race_view_compose_world(void);
void race_view_fps_draw(void);
void race_view_fps_toggle(void);
void race_view_hud_panel_begin(void);
void race_view_hud_panel_end(void);
void race_view_update(void);
void race_view_zoom_cycle(void);

// race_viewport_camera_follow.c
void race_viewport_camera_follow(void);

// racer_state_packet_apply.c
void racer_state_packet_apply_for_car(int car_index);

// racer_state_packet_read.c
void racer_state_packet_read(void);

// racers_roster_initialize.c
void racers_roster_initialize(void);

// racers_sort_by_car_in_slice.c
void racers_sort_by_car_in_slice(__DWORD__ start_index, __DWORD__ end_index, __DWORD__ car_slice_index);

// rankings_assign_positions.c
void rankings_assign_positions(int racer_count);

// rankings_sort_by_points.c
void rankings_sort_by_points(__DWORD__ start_idx, __DWORD__ end_idx);

// records_screen_draw.c
void records_screen_draw_page(__DWORD__ records_page_index);

// sabotage_event_apply.c
__DWORD__ sabotage_event_check(void);

// saved_game_name_read.c
void saved_game_name_read(char * name_buf, const char * filename);

// savegame_load_menu.c
__DWORD__ savegame_load_menu_show(void);

// savegame_quick_io.c
__DWORD__ savegame_quick_io(void);

// savegame_save_menu.c
void savegame_save_menu_show(void);

// screen_transition_prepare_to_race.c
void screen_transition_narrow(int fade_direction);
void screen_transition_reset_and_present(int v);
void screen_transition_wide(int fade_direction);

// screenshot_save_pcx.c
void screenshot_save_pcx(void);

// shop_car_purchase_update.c
void shop_car_purchase_update(void);

// shop_car_selector_animate.c
void shop_car_selector_animate(void);

// shop_continue_panel.c
void shop_continue_panel_draw(void);

// shop_enter_action.c
void shop_enter_action(void);

// shop_main.c
void shop_main(void);

// shop_navigation.c
void shop_navigate_down(void);
void shop_navigate_left(void);
void shop_navigate_right(void);
void shop_navigate_up(void);

// shop_repair_panel.c
void shop_repair_panel_draw(void);

// shop_screen_refresh.c
void shop_screen_refresh(void);

// shop_upgrade_panels.c
enum { UPGRADE_ENGINE = 0, UPGRADE_TIRE = 1, UPGRADE_ARMOR = 2 };
void shop_upgrade_panel_draw(int type, int installed);

// shop_welcome_panel.c
void shop_welcome_panel_draw(void);

// signup_better_car_warning.c
void signup_better_car_warning(__DWORD__ car_tier);

// signup_candidates_randomize.c
void signup_candidates_randomize(void);

// signup_cards_draw.c
void signup_cards_draw(void);

// signup_screen_flow.c
void signup_screen_show(void);

// signup_special_event_offer.c
__DWORD__ signup_special_event_offer(void);

// slide_show_with_palette.c
int slide_show_with_palette(const char * pal_name, const char * bpa_entry, int duration_frames);

// sound.c
void DO_NOTHING(void);
void SET_AUDIO_DATA_CB(void_cb cb);
void SampleLib_addSample(__POINTER__ isd_p, __POINTER__ isd_end_p, __POINTER__ isd_loop_p, __POINTER__ isd_loopend_p, __DWORD__ flags);
void SampleLib_init(__DWORD__ size, __DWORD__ instruments, __BYTE__ flags);
void sound_create_planes(void);
void sound_tick(void);
void sound_update_volume(void);

// sound4.c
void sound_samples_convert_16to8(void);

// sound_api.c
void dRally_Sound_adjustEffect(__BYTE__ channel, __DWORD__ vol, __DWORD__ freq, __DWORD__ balance);
void dRally_Sound_deviceReport(void);
void dRally_Sound_freeEffectChannel(__BYTE__ ch_num);
__DWORD__ dRally_Sound_getPosition(void);
void dRally_Sound_init(__BYTE__ sound);
void dRally_Sound_load(__DWORD__ msx_t, const char * msx_f, __DWORD__ sfx_t, const char * sfx_f, __DWORD__ num_ch);
void dRally_Sound_play(void);
void dRally_Sound_pushEffect(__BYTE__ sfx_channel, __BYTE__ n, __DWORD__ offset, __DWORD__ vol, __DWORD__ freq, __DWORD__ balance);
void dRally_Sound_quit(void);
void dRally_Sound_release(void);
void dRally_Sound_setEffectsVolume(__DWORD__ vol);
void dRally_Sound_setMasterVolume(__DWORD__ vol);
void dRally_Sound_setMusicVolume(__DWORD__ vol);
__BYTE__ dRally_Sound_setPosition(__DWORD__ pos_n);
void dRally_Sound_setSampleRate(__DWORD__ freq);
#define SOUND_MIX_RATE		44100	// the mixer's output rate (the original allowed up to 44100; it used 22050)
void dRally_Sound_stop(void);

// sound_cb.c
void audio_s16_stereo_cb(__POINTER__ udata, unsigned char * stream, unsigned int size);

// sound_memory.c
__POINTER__ sound_memory_alloc(__DWORD__ size);
void sound_memory_free_all(void);
__POINTER__ sound_memory_realloc(__DWORD__ size);

// sound_s3m.c
__DWORD__ sound_s3m_get_position(void);
__BYTE__ sound_s3m_set_position(__DWORD__ position);

// sound_thread.c
void sound_thread_init(void);
void sound_thread_tick(void);
__DWORD__ s3m_note_frequency(__WORD__ note_period);

// sound_thread_switches.c
void s3m_effect_row(__BYTE__ effect);
void s3m_effect_tick(__BYTE__ effect);

// sound_xm.c
__DWORD__ XM_getPeriod(int Note, int FineTune);
__DWORD__ sound_xm_period_to_frequency(__DWORD__ period);

// splash_screens_show.c
void splash_screens_show(void);

// standings_flow.c
void standings_flow_run(void);

// standings_table_draw.c
void standings_table_draw(void);

// story_quote_push.c
void story_quote_push_all(void);

// system_exit_callback_state.c
void system_exit_callback_clear(void);
void system_exit_callback_set(void_cb callback);
void system_exit_flag_set(void);
void system_game_state_set(int state_value_a, int state_value_b);
void system_game_state_set_with_exit_hook(int state_value_a, int state_value_b);

// sdl_system.c
unsigned int __GET_TIMER_TICKS(void);
void dRally_System_addExitCallback(void_cb fp);
void dRally_System_clean(void);
void dRally_System_init(void);
void dRally_System_removeExitCallback(void_cb fp);

// timing_wait_one_frame.c
void timing_wait_one_frame(void);

// title_screen_show.c
void title_screen_show(void);

// top_racers_screen_show.c
void top_racers_screen_show(void);

// track_selection_info_draw.c
void track_selection_info_draw(void);

// ui_copper_frame_clear.c
void ui_copper_frame_clear(__DWORD__ x, __DWORD__ y, __DWORD__ width, __DWORD__ height);

// ui_copper_frame_draw.c
void ui_copper_frame_draw(__DWORD__ x, __DWORD__ y, __DWORD__ width, __DWORD__ height);

// ui_dialog_frame_draw.c
void ui_dialog_frame_draw(__DWORD__ x, __DWORD__ y, __DWORD__ dx, __DWORD__ dy, __DWORD__ active);

// ui_text_input_dialog.c
__DWORD__ ui_text_input_dialog(__POINTER__ text_buffer, __DWORD__ panel_x, __DWORD__ panel_y, const __BYTE__ * char_allow_table, __DWORD__ max_length, __DWORD__ max_pixel_width, __DWORD__ allow_f1, __DWORD__ allow_escape, __DWORD__ portrait_mode);

// underground_main.c
void underground_main(void);

// underground_market_action_handler.c
void underground_market_action_handle(void);

// underground_market_intro_panel.c
void underground_market_intro_panel(void);

// underground_market_pricing.c
__DWORD__ underground_market_pricing_update(void);

// victory_story_push.c
void victory_story_push_all(void);

#endif // __DRALLY_FUNCTIONS_H
