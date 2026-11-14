#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"


// SABOTAGE
__DWORD__ sabotage_event_check(void){

	__DWORD__ 	dialog_x;
	__DWORD__ 	result;
	__BYTE__ 	race_racers[4];
	__BYTE__ 	race_ranks[4];
	char 		text[0x5c];
	char 		target_name[0x10];
	char 		damage_str[0xc];
	int 		n, x, y;
	int 		max_points;
	int 		target_rank;
	int 		target;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	dialog_x = 0x2d;
	race_racers[0] = race_finish_order[4*race_difficulty_idx];
	race_racers[1] = race_finish_order[4*race_difficulty_idx+1];
	race_racers[2] = race_finish_order[4*race_difficulty_idx+2];
	race_racers[3] = race_finish_order[4*race_difficulty_idx+3];

	n = -1;
	while(++n < 0x14){

		if(n != player_idx){
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
				racer_list[n].damage = 0;
#if defined(DR_MULTIPLAYER)
			}
#endif // DR_MULTIPLAYER
		}
	}
		
	max_points = 0;
	result = 0x1;

	n = -1;
	while(++n < 0x14){

		if((max_points < (int)racer_list[n].points)&&(n != player_idx)) max_points = racer_list[n].points;
	}

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

		if(max_points >= (int)player_racer->points){

			if(UseWeapons != 0){

				if(player_racer->sabotage == 1){

					n = -1;
					while(++n < 4) race_ranks[n] = racer_list[race_racers[n]].rank;

					// target: best (lowest) ranked opponent in this race
					target_rank = race_ranks[0];
					if(target_rank == player_racer->rank) target_rank = race_ranks[1];

					n = -1;
					while(++n < 4){

						if((int)race_ranks[n] < target_rank){

							if(race_ranks[n] != player_racer->rank) target_rank = race_ranks[n];
						}
					}

					target = 0;
					while(target_rank != racer_list[race_racers[target]].rank) target++;
					
					srand_watcom106(__GET_TIMER_TICKS());
					racer_list[race_racers[target]].damage = (rand_watcom106()%0x19)+0x19;
					itoa_watcom106(racer_list[race_racers[target]].damage, damage_str, 0xa);
					strcpy(target_name, racer_list[race_racers[target]].name);
					ui_dialog_frame_draw(dialog_x, 0xa5, 0x1ca, 0xc3, 1);
					x = MENU_XY(dialog_x+56, 205);
					y = x/MENU_W;
					x = x%MENU_W;
					VESA101_16X16_FORMAT_PRINT("Money talks, and [the damage is", x, y);
					strcpy(text, "[done, ");
					strcat(text, damage_str);
					strcat(text, "% worth! Sabotage says that");
					x = MENU_XY(dialog_x+56, 221);
					y = x/MENU_W;
					x = x%MENU_W;
					VESA101_16X16_FORMAT_PRINT(text, x, y);
					strcpy(text, "[");
					strcat(text, target_name);
					strcat(text, " is going down{ and staying");
					x = MENU_XY(dialog_x+56, 237);
					y = x/MENU_W;
					x = x%MENU_W;
					VESA101_16X16_FORMAT_PRINT(text, x, y);
					x = MENU_XY(dialog_x+56, 253);
					y = x/MENU_W;
					x = x%MENU_W;
					VESA101_16X16_FORMAT_PRINT("down. That's dough baked luck for", x, y);
					x = MENU_XY(dialog_x+56, 269);
					y = x/MENU_W;
					x = x%MENU_W;
					VESA101_16X16_FORMAT_PRINT("you. And luck, she ain't no lady.", x, y);
					x = MENU_XY(dialog_x+56, 280);
					y = x/MENU_W;
					x = x%MENU_W;
					VESA101_16X16_FORMAT_PRINT("", x, y);
					font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 315);
					VESA101_PRESENTSCREEN();
					input_wait_for_continue();
					return result;
				}
			}
		}
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	return 0;
}
