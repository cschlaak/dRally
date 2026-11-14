#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "sfx.h"

static __DWORD__ special_event_unlock_pts = 5;



__DWORD__ signup_special_event_offer(void){

	char 		text[0x34];
	char 		reward_str[0xc];
	int 		is_yes_selected;
	__DWORD__ 	job_tier;
	__DWORD__ 	target_slot;
	int 		i, j, n;
	__BYTE__ 	px;
	int 	rslt;
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	int 			player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	rslt = 0;

	n = rand_watcom106()%0x64;
	rslt = 0;

	if((n >= (int)special_event_unlock_pts)||(UseWeapons == 0)){

		if((int)special_event_unlock_pts < 0x61) special_event_unlock_pts += 2;
	}
	else {

		special_event_unlock_pts = 5;
		n = rand_watcom106()%0x64;

		if(n >= 0x32){	// HITMAN JOB

			if(player_racer->car == 5){

				job_tier = 1;
				strcpy(reward_str, "6000");
			}

			if(player_racer->car == 4){

				job_tier = 2;
				strcpy(reward_str, "4000");
			}

			if(player_racer->car == 3){
					
				job_tier = 3;
				strcpy(reward_str, "3000");
			}

			if(player_racer->car == 2){

				job_tier = 4;
				strcpy(reward_str, "2000");
			}

			if(player_racer->car == 1){

				job_tier = 5;
				strcpy(reward_str, "1000");
			}

			if(player_racer->car == 0){

				job_tier = 6;
				strcpy(reward_str, "500");
			}

			ui_dialog_frame_draw(0x21, 0x83, 0x1e2, 0xe6, 1);
			j = -1;
			while(++j < 0x80){

				i = -1;
				while(++i < 0x68){

					if((px = bpk_event_2[0x68*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+45, j+168)] = px;
				}
			}

			VESA101_16X16_FORMAT_PRINT("[Wanna be my hitman, driver?", 161, 168);
			VESA101_16X16_FORMAT_PRINT("", 161, 184);
			VESA101_16X16_FORMAT_PRINT("Wanna get rich, tough guy? OK.", 161, 200);
			VESA101_16X16_FORMAT_PRINT("[Here's the deal{. I have put some", 161, 216);
			VESA101_16X16_FORMAT_PRINT("major funds on this race, betting", 161, 232);

			// pick a random opponent from this race as the target
			while(1){

				target_slot = rand_watcom106()%4;
				if(race_finish_order[4*race_difficulty_idx+target_slot] != player_idx) break;
			}

			VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(text, "that ["), racer_list[race_finish_order[4*race_difficulty_idx+target_slot]].name), " won't reach the"), 161, 248);
			VESA101_16X16_FORMAT_PRINT("[finish line{. Make me right, and", 161, 264);
			VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(text, "[it'll pay you $"), reward_str), "."), 161, 280);
			VESA101_16X16_FORMAT_PRINT("", 161, 296);
			VESA101_16X16_FORMAT_PRINT("", 161, 312);
			VESA101_PRESENTSCREEN();

			n = -1;
			while(++n < 0x32) frame_tasks_and_multiplayer_poll();

			dRally_Sound_pushEffect(5, SFX_SPECIAL_OFFER, 0, sfx_volume, 0x24000, 0x8000);

			n = -1;
			while(++n < 0x14) frame_tasks_and_multiplayer_poll();

			is_yes_selected = 1;
			menu_yes_no_prompt_run(0x21+0x80, 0x83+0xbe, 0, &is_yes_selected);
		
			if(is_yes_selected == 1){

				job_hitman_result = job_tier;
				job_target_racer_idx = race_finish_order[target_slot+4*race_difficulty_idx];
				strcpy(job_target_name, racer_list[job_target_racer_idx].name);
			}
		}
		else {	// STEROIDS JOB

			if(player_racer->car == 5){

				job_tier = 1;
				strcpy(reward_str, "12000");
			}

			if(player_racer->car == 4){

				job_tier = 2;
				strcpy(reward_str, "8000");
			}

			if(player_racer->car == 3){

				job_tier = 3;
				strcpy(reward_str, "6000");
			}

			if(player_racer->car == 2){

				job_tier = 4;
				strcpy(reward_str, "4000");
			}

			if(player_racer->car == 1){

				job_tier = 5;
				strcpy(reward_str, "2000");
			}

			if(player_racer->car == 0){

				job_tier = 6;
				strcpy(reward_str, "1000");
			}

			ui_dialog_frame_draw(0x21, 0x83, 0x1e2, 0xe6, 1);
			j = -1;
			while(++j < 0x80){

				i = -1;
				while(++i < 0x68){

					if((px = bpk_drugdeal[0x68*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+45, j+168)] = px;
				}
			}

			VESA101_16X16_FORMAT_PRINT("[A slick steroid run, anyone?", 161, 168);
			VESA101_16X16_FORMAT_PRINT("", 161, 184);
			VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(text, "[Extra $"), reward_str), "{, anyone? You? This is"), 161, 200);
			VESA101_16X16_FORMAT_PRINT("easy as shifting gears 1-2-3.", 161, 216);
			VESA101_16X16_FORMAT_PRINT("[Just pick up some pills along the", 161, 232);
			VESA101_16X16_FORMAT_PRINT("[way, and get them to the finish", 161, 248);
			VESA101_16X16_FORMAT_PRINT("[line before things get crowded{, be", 161, 264);
			VESA101_16X16_FORMAT_PRINT("first, like, floor it, like.", 161, 280);
			VESA101_16X16_FORMAT_PRINT("", 161, 296);
			VESA101_16X16_FORMAT_PRINT("", 161, 312);
			VESA101_PRESENTSCREEN();
		
			n = -1;
			while(++n < 0x32) frame_tasks_and_multiplayer_poll();

			dRally_Sound_pushEffect(5, SFX_SPECIAL_OFFER, 0, sfx_volume, 0x24000, 0x8000);

			n = -1;
			while(++n < 0x14) frame_tasks_and_multiplayer_poll();

			is_yes_selected = 1;
			menu_yes_no_prompt_run(0x21+0x80, 0x83+0xbe, 0, &is_yes_selected);

			if(is_yes_selected == 1) job_steroids_result = job_tier;
		}
	
		dRally_Sound_freeEffectChannel(5);
		rslt = 1;
	}
	
	return rslt;
}
