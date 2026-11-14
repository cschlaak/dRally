#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



// RACE SIGNUP RANDOMIZATION
void race_signup_randomize(__DWORD__ spawn_chance_divisor){

	char 		text[0x50];
	char 		rank_str[0x1c];
	int 		group;
	const int max_racers = 0x14;
	const int max_group_retries = 0x32;
	const int max_pick_retries = 0x64;
	int 		retry_index;
	int 		selected_racer_idx;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	if((rand_watcom106()%spawn_chance_divisor) == 0){
	
		for (retry_index = 0; retry_index < max_group_retries; retry_index++) {

			group = rand_watcom106()%3;
			if(race_schedule[group+3] <= 3) break;
		}

		if(retry_index < max_group_retries){

			while(1){

				if(group == 0){

					for (retry_index = 0; retry_index < max_pick_retries; retry_index++) {

						selected_racer_idx = rand_watcom106()%max_racers;
						if((racer_list[selected_racer_idx].car >= 0)&&(racer_list[selected_racer_idx].car <= 2)) break;
					}
				}

				if(group == 1){

					for (retry_index = 0; retry_index < max_pick_retries; retry_index++) {

						selected_racer_idx = rand_watcom106()%max_racers;

						if(((int)player_racer->car >= 0)&&((int)player_racer->car <= 2)){	

							if(((int)racer_list[selected_racer_idx].car >= 1)&&((int)racer_list[selected_racer_idx].car) <= 3) break;
						}

						if(((int)player_racer->car >= 3)&&((int)player_racer->car <= 5)){

							if(((int)racer_list[selected_racer_idx].car >= 2)&&((int)racer_list[selected_racer_idx].car <= 4)) break;
						}
					}
				}

				if(group == 2){

					for (retry_index = 0; retry_index < max_pick_retries; retry_index++) {

						selected_racer_idx = rand_watcom106()%max_racers;
						if((racer_list[selected_racer_idx].car >= 3)&&(racer_list[selected_racer_idx].car <= 5)) break;
					}
				}

				if(signup_slot_used[selected_racer_idx] != 1) break;
			}

			signup_slot_used[selected_racer_idx] = 1;
			race_finish_order[race_schedule[group+3]+4*group] = selected_racer_idx;
			race_schedule[group+3]++; 
			itoa_watcom106(racer_list[selected_racer_idx].rank, rank_str, 0xa);
			strcpy(text, "");
			if(strlen(rank_str) < 2)strcat(text, " ");
			strcat(strcat(strcat(text, rank_str), "."), racer_list[selected_racer_idx].name);
			font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(0xa0*group+34, 0x12*race_schedule[group+3]+256));
			VESA101_PRESENTSCREEN();
		}
	}
}
