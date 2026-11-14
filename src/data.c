#include "drally.h"
#include "drally_structs_free.h"

const char80 final_challenge_text[10] = {
    [0] = "",
    [1] = "[Congratulations, driver.",
    [2] = "",
    [3] = "You've made it through the hot rod road-hell",
    [4] = "Purgatory. [You are #1.{ Now you must",
    [5] = "challenge the demon king of the race, [the",
    [6] = "[Adversary{, for the Grail, for the throne,",
    [7] = "for the hand of the Queen Road. [Winner takes",
    [8] = "[it all.{ Dig it, you have to.",
    [9] = "",
};

const __BYTE__ track_order[] = {
// << Easy
    0,  // "Suburbia"
    7,  // "Holocaust"
// << Medium
    5,  // "Oasis"
    3,  // "Rock Zone"
    4,  // "Snake Alley"
// Easy >>
// << Hard
    2,  // "Utopia"
    8,  // "Bogota"
    1,  // "Downtown"
// Medium >>
    6,  // "Velodrome"
// Hard >>

// << Easy
    9,  // "West End"
    16, // "Toxic Dump"
// << Medium
    14, // "Palm Side"
    12, // "Hell Mountain"
    13, // "Desert Run"
// Easy >>
// << Hard
    11, // "Complex"
    17, // "Borneo"
    10, // "Newark"
// Medium >>
    15, // "Eidolon"
// Hard >>

    16,
    17,
    18,
    0,
    0,
    0
};

__DWORD__ UseWeapons = 1;
__DWORD__ post_race_event_type = 0;
__DWORD__ ChatMaximized = 0;
//extern __DWORD__ __attribute((alias("ChatMaximized"))) ChatMaximized;
__DWORD__ exit_to_next_screen = 0;
__DWORD__ multiplayer_race_active = 0;
__DWORD__ sound_restore_flag = 0;
__DWORD__ return_from_underground = 0;
__DWORD__ network_game_started = 0;
__DWORD__ shop_anim_delay = 0;
__DWORD__ career_first_run = 0;
__DWORD__ underground_market_open = 0;
__DWORD__ signup_tier1_offered = 0;
__DWORD__ signup_tier2_offered = 0;
__DWORD__ underground_market_available = 0;
__DWORD__ race_position_idx = 0;
__DWORD__ MP_MONEY = 10000;

__DWORD__ chatbox_render_enabled = 1;
__DWORD__ chat_new_message_flag = 0;
__DWORD__ mp_show_results = 0;
__DWORD__ multiplayer_in_game = 0;

__DWORD__ difficulty = 1;
__DWORD__ race_count_in_series = 0;
__DWORD__ inconceivable_event_pending = 0;	// "Inconceivable" bonus after the race: weapons race without a scratch (race_prepare_to_race.c)
__DWORD__ reaper_event_pending = 0;			// "Reaper" bonus after the race: every other car wrecked, the player's not
__DWORD__ job_steroids_result = 0;
__DWORD__ job_hitman_result = 0;
__DWORD__ job_target_racer_idx = 0;
__DWORD__ player_crashed_flag = 0;
__DWORD__ player_was_leading = 0;	// ahead of every other racer after the last race (cleared on loading a game)
__DWORD__ num_selected_tracks = 0;

__DWORD__ race_series_idx = 0;
__DWORD__ copper_palette_scroll = 0x1ff;
__DWORD__ mp_player_count = 2;
__DWORD__ race_prize_level = 0;
__DWORD__ race_prize_money = 0;
__DWORD__ race_prize_bonus = 0;

int CURRENT_VIEWPORT_W = 320;
int CURRENT_VIEWPORT_CENTER_X = 0x64;
int CURRENT_VIEWPORT_H = 200;
int CURRENT_VIEWPORT_X = 0;
__DWORD__ track_is_reversed = 0;
__DWORD__ turbo_boost_streak = 0;
__DWORD__ cheat_full_health = 0;
__DWORD__ cheat_full_rocket_fuel = 0;
__DWORD__ cheat_full_turbo = 0;
int TRX_VIEWPORT_TL_X = 0;
int TRX_VIEWPORT_TL_Y = 0;
__DWORD__ pickup_spawn_timer = 0;
__DWORD__ race_final_lap_flag = 0;
__DWORD__ race_start_tick = 0;
__DWORD__ race_phase = 0;
__DWORD__ race_started_flag = 0;
__DWORD__ warning_front_played = 0;
__DWORD__ warning_rear_played = 0;
__DWORD__ lap_notification_timer = 0;
__DWORD__ warning_slow_played = 0;
__DWORD__ engine_sound_freq = 0x28000;

__DWORD__ mp_state_packet_ready = 0;

__DWORD__ info_screen_fade_step = 0;
__DWORD__ PHYSICS_DAMP_09 = 0x3f666666;
__DWORD__ PHYSICS_DAMP_10 = 0x3f800000;

