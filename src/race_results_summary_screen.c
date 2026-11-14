#include "drally.h"
#include "watcom106.h"
#include "multiplayer_cpu.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"


// "5" -> "05"
static void pad_two_digits(char * s){

	if(strlen(s) == 1){

		s[2] = 0;
		s[1] = s[0];
		s[0] = '0';
	}
}

// RESULTS AFTER POINTS ASSIGNED
void race_results_summary_screen_show(void){

	// The original's text buffers, kept in their original (contiguous) layout.
	struct {
		char 		line[0x50];		// +00
		char 		sec[0x14];		// +50
		char 		value[0x14];	// +64
		char 		min[0x14];		// +78
		char 		sec100[0x18];	// +8c
	} 				t;
	int 			lap_time, record_time;
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	record_t * 		player_track_record;
	int 			player_idx;
	int 			track_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(300, 84), bpk_rank1c, 0x36, 0x182);
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(354, 84), bpk_resupok1, 0x110, 0x182);

	// Values below are printed at x = 526, on the same row as their label.

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(10, 84), bpk_resupok1, 0x110, 0x182);

		strcpy(t.line, "Status after ");
		itoa_watcom106(player_racer->races, t.value, 0xa);
		strcat(t.line, t.value);
		strcat(t.line, " race(s)");
		font_print_at_xy(FONT_SMA3A, t.line, 46, 452);
	}

	if(MULTIPLAYER_ACTIVE != 0){

		font_print_at_xy(FONT_SMA3A, "Multiplayer Ranking", 56, 86);
	}
#endif // DR_MULTIPLAYER

	font_print_at_xy(FONT_SMA3A, "Your Statistics:", 416, 86);
	itoa_watcom106(player_racer->rank, t.value, 0xa);
	strcat(t.value, ".");
	strcpy(t.line, "Position");
	font_print_at_xy(FONT_SMA3A, t.line, 360, 115);
	strcpy(t.line, ": ");
	strcat(t.line, t.value);
	font_print_at_xy(FONT_SMA3A, t.line, 526, 115);
	itoa_watcom106(player_racer->wins, t.value, 0xa);
	strcpy(t.line, "Races won");
	font_print_at_xy(FONT_SMA3A, t.line, 360, 138);
	strcpy(t.line, ": ");
	strcat(t.line, t.value);
	font_print_at_xy(FONT_SMA3A, t.line, 526, 138);
	itoa_watcom106(player_racer->races, t.value, 0xa);
	strcpy(t.line, "Total races");
	font_print_at_xy(FONT_SMA3A, t.line, 360, 161);
	strcpy(t.line, ": ");
	strcat(t.line, t.value);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		strcat(t.line, " / ");
		itoa_watcom106(num_selected_tracks, t.value, 0xa);
		strcat(t.line, t.value);
	}
#endif // DR_MULTIPLAYER

	font_print_at_xy(FONT_SMA3A, t.line, 526, 161);
	itoa_watcom106(player_racer->income, t.value, 0xa);
	strcpy(t.line, "Total income");
	font_print_at_xy(FONT_SMA3A, t.line, 360, 184);
	strcpy(t.line, ": $");
	strcat(t.line, t.value);
	font_print_at_xy(FONT_SMA3A, t.line, 526, 184);
	itoa_watcom106(player_racer->money, t.value, 0xa);
	strcpy(t.line, "Total money");
	font_print_at_xy(FONT_SMA3A, t.line, 360, 207);
	strcpy(t.line, ": $");
	strcat(t.line, t.value);
	font_print_at_xy(FONT_SMA3A, t.line, 526, 207);

	// the player's race (none when they didn't sign up: race_difficulty_idx is
	// still -1 then, so the track and its lap record are looked up only here --
	// the original read race_schedule[-1] regardless, harmless in 32-bit DOS,
	// 4 GB past the array with the unsigned index here)
	if((int)race_prize_level > 0){

		track_idx = race_schedule[race_difficulty_idx];
		player_track_record = &race_records[player_racer->car][track_idx];

		strcpy(t.line, track_display_names[race_schedule[race_difficulty_idx]]);

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE != 0){

			strcpy(t.line, track_display_names[mp_track_list[race_series_idx]]);
		}

		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			if(race_difficulty_idx == 0) strcat(t.line, " easy race:");
			if(race_difficulty_idx == 1) strcat(t.line, " medium race:");
			if(race_difficulty_idx == 2) strcat(t.line, " hard race:");
			if(race_difficulty_idx == 3) strcpy(t.line, "The Arena:");
#if defined(DR_MULTIPLAYER)
		}

		if(MULTIPLAYER_ACTIVE != 0){

			itoa_watcom106(multiplayer_ranked_count(), t.value, 0xa);
			strcat(t.line, " ");
			strcat(t.line, t.value);
			strcat(t.line, "-player race:");
		}
#endif // DR_MULTIPLAYER

		font_print_at_xy(FONT_SMA3A, t.line, 360, 247);
		itoa_watcom106(race_prize_level, t.value, 0xa);
		strcat(t.value, ".");
		strcpy(t.line, "Placing");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 270);
		strcpy(t.line, ": ");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 270);
		itoa_watcom106(race_prize_money, t.value, 0xa);
		strcpy(t.line, "Race income");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 293);
		strcpy(t.line, ": $");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 293);
		itoa_watcom106(race_prize_bonus, t.value, 0xa);
		strcpy(t.line, "Bonus income");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 316);
		strcpy(t.line, ": $");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 316);
		itoa_watcom106(race_prize_money+race_prize_bonus, t.value, 0xa);
		strcpy(t.line, "Total race income");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 339);
		strcpy(t.line, ": $");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 339);
		itoa_watcom106(NUM_OF_LAPS, t.value, 0xa);
		strcpy(t.line, "Number of laps");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 362);
		strcpy(t.line, ": ");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 362);
		itoa_watcom106(race_total_minutes, t.min, 0xa);
		itoa_watcom106(race_total_seconds, t.sec, 0xa);
		itoa_watcom106(lap_best_hundredths, t.sec100, 0xa);
		pad_two_digits(t.min);
		pad_two_digits(t.sec);
		pad_two_digits(t.sec100);
		strcpy(t.value, t.min);
		strcat(t.value, ":");
		strcat(t.value, t.sec);
		strcat(t.value, ".");
		strcat(t.value, t.sec100);
		strcpy(t.line, "Race time");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 385);
		strcpy(t.line, ": ");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 385);

		// new lap record (times in hundredths)?
		record_time = player_track_record->sec100+100*player_track_record->sec+6000*player_track_record->min;
		lap_time = 0x64*LAP_BEST_SEC+0x1770*LAP_BEST_MIN+LAP_BEST_100;

		if(lap_time < record_time){

			if(LAP_BEST_MIN+LAP_BEST_SEC+LAP_BEST_100 != 0){

				strcpy(player_track_record->name, player_racer->name);
				strupr_watcom106(player_track_record->name);
				player_track_record->min = LAP_BEST_MIN;
				player_track_record->sec = LAP_BEST_SEC;
				player_track_record->sec100 = LAP_BEST_100;
			}
		}

		if(player_track_record->min+player_track_record->sec+player_track_record->sec100 == 0){

			if(0x64*LAP_BEST_SEC+0x1770*LAP_BEST_MIN+LAP_BEST_100 > 0){

				strcpy(player_track_record->name, player_racer->name);
				strupr_watcom106(player_track_record->name);
				player_track_record->min = LAP_BEST_MIN;
				player_track_record->sec = LAP_BEST_SEC;
				player_track_record->sec100 = LAP_BEST_100;
			}
		}

		itoa_watcom106(LAP_BEST_MIN, t.min, 0xa);
		itoa_watcom106(LAP_BEST_SEC, t.sec, 0xa);
		itoa_watcom106(LAP_BEST_100, t.sec100, 0xa);
		pad_two_digits(t.min);
		pad_two_digits(t.sec);
		pad_two_digits(t.sec100);
		strcpy(t.value, t.min);
		strcat(t.value, ":");
		strcat(t.value, t.sec);
		strcat(t.value, ".");
		strcat(t.value, t.sec100);
		strcpy(t.line, "Best lap");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 408);
		strcpy(t.line, ": ");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 408);
		itoa_watcom106(player_track_record->min, t.min, 0xa);
		itoa_watcom106(player_track_record->sec, t.sec, 0xa);
		itoa_watcom106(player_track_record->sec100, t.sec100, 0xa);

		if(strlen(t.min) == 1){

			// as in the original: the '0' is written before the digit is
			// moved, so a one-digit minute always shows as "00"
			t.min[0] = '0';
			t.min[2] = 0;
			t.min[1] = t.min[0];
		}

		pad_two_digits(t.sec);
		pad_two_digits(t.sec100);
		strcpy(t.value, t.min);
		strcat(t.value, ":");
		strcat(t.value, t.sec);
		strcat(t.value, ".");
		strcat(t.value, t.sec100);
		strcpy(t.line, "Best lap ever");
		font_print_at_xy(FONT_SMA3A, t.line, 360, 431);
		strcpy(t.line, ": ");
		strcat(t.line, t.value);
		font_print_at_xy(FONT_SMA3A, t.line, 526, 431);
	}

	race_prize_level = 0;
	return;
}
