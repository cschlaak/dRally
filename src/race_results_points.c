#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"

// The points the first three of each difficulty's race get (easy, medium, hard).
static const int race_points[3][3] = { {3, 2, 1}, {5, 3, 1}, {10, 7, 4} };
static const char * const race_results_titles[3] = { "Easy Race Results", "Medium Race Results", "Hard Race Results" };
static char Points[8];

static char * fmtPoints(int val){

	return itoa_watcom106(val, strcpy(Points, "+")+1, 10)-1;
}

/*
	The points of one difficulty's race (0 easy, 1 medium, 2 hard): the
	podium, drawn onto the results screen unless show_screen is set (then the
	points are only added). The easy screen comes first, faded in by
	pre_race_transition_sequence_run(), and asks for a key; the medium and
	hard ones set the palette themselves.
*/
void race_results_points_apply(int difficulty, __DWORD__ show_screen){

	__BYTE__ 	podium[4];		// racer ids, 1st..4th
	int 		i, j, n;
	int 		player_idx;
	int 		slice;
	__BYTE__ 	px;
	__POINTER__ title_image, points_image;
	racer_t * 	racer_list;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	title_image = (difficulty == 0) ? bpk_race_eas : (difficulty == 1) ? bpk_race_med : bpk_race_har;
	points_image = (difficulty == 0) ? bpk_pts_easy : (difficulty == 1) ? bpk_pts_med : bpk_pts_hard;

	// race_finish_order holds 4 racer ids per difficulty slice (easy +0, medium +4, hard +8)
	slice = 4*difficulty;
	if(race_difficulty_idx != (__DWORD__)difficulty){

		racers_sort_by_car_in_slice(0, 3, difficulty);
		podium[0] = race_finish_order[slice+3];
		podium[1] = race_finish_order[slice+2];
		podium[2] = race_finish_order[slice+1];
		podium[3] = race_finish_order[slice];
	}
	else {

		n = -1;
		while(++n < 4){

			if(car_setup[n].FinishPosition == 1) podium[0] = race_finish_order[slice+n];
			if(car_setup[n].FinishPosition == 2) podium[1] = race_finish_order[slice+n];
			if(car_setup[n].FinishPosition == 3) podium[2] = race_finish_order[slice+n];
			if(car_setup[n].FinishPosition == 4) podium[3] = race_finish_order[slice+n];
		}
	}

	if(show_screen == 0){

		race_results_frames_draw();

		j = -1;
		while(++j < 0x14){

			i = -1;
			while(++i < 0x110){

				if((px = title_image[0x110*j+i])) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+354, j+84)] = px;
			}
		}

		font_render_text(bpk_f_sma3a, &font_props_small, race_results_titles[difficulty], MENU_XY(400, 86));
		race_results_podium_render(4, podium);
	}

	n = -1;
	while(++n < 3){

		if((show_screen == 0)&&(racer_list[podium[n]].damage != 0x64)){

			if((podium[n] == player_idx)&&(player_crashed_flag == 1)) break;

			j = -1;
			while(++j < 0x12){

				i = -1;
				while(++i < 0x2a){

					if((px = points_image[0x2a*j+i])) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+217, 0x13*podium[n]+j+87)] = px;
				}
			}
		}

		if((racer_list[podium[n]].damage != 0x64)&&((podium[n] != player_idx)||(player_crashed_flag != 1))){

			racer_list[podium[n]].points += race_points[difficulty][n];
			font_render_text(bpk_f_med1a, &font_props_medium, fmtPoints(race_points[difficulty][n]), MENU_XY(230, 0x13*podium[n]+89));
		}
	}

	if(show_screen == 0){

		if(difficulty == 0){

			font_render_text(bpk_f_sma3a, &font_props_small, "Press any key to continue...", MENU_XY(366, 452));
		}
		else palette_upload_full();

		VESA101_PRESENTSCREEN();
	}
}
