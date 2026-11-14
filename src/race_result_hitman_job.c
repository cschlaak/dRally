#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



// HITMAN RESULT
__DWORD__ race_result_hitman_job_apply(void){

	char 		text[0x34];
	char 		amount_str[0x10];	// money won/lost, for the message
	int 		penalty;
	__BYTE__ 	pixel;
	int 		i, j;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	ui_dialog_frame_draw(33, 131, 482, 230, 1);

	j = -1;
	while(++j < 128){

		i = -1;
		while(++i < 104){

			if((pixel = bpk_event_2[0x68*j+i])) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+45, j+168)] = pixel;
		}
	}

	if((int)job_hitman_result <= 0){

		penalty = 0;	// (the original left it unset for codes outside -1..-6)

		if(job_hitman_result == -1){
		
			penalty = 3000;
			strcpy(amount_str, "3000");
		}

		if(job_hitman_result == -2){

			penalty = 2000;
			strcpy(amount_str, "2000");
		}

		if(job_hitman_result == -3){
		
			penalty = 1000;
			strcpy(amount_str, "1000");
		}

		if(job_hitman_result == -4){
		
			penalty = 750;
			strcpy(amount_str, "750");
		}

		if(job_hitman_result == -5){
		
			penalty = 500;
			strcpy(amount_str, "500");
		}

		if(job_hitman_result == -6){

			penalty = 250;
			strcpy(amount_str, "250");
		}

		VESA101_16X16_FORMAT_PRINT("[Your hit missed!",                   161, 168);
		VESA101_16X16_FORMAT_PRINT("",                                    161, 184);
		VESA101_16X16_FORMAT_PRINT("You sissy Sunday driver. [The",       161, 200);
		VESA101_16X16_FORMAT_PRINT("[simplest job, and you screw it up!", 161, 216);
		VESA101_16X16_FORMAT_PRINT("I bet you are afraid of the dark as", 161, 232);
		VESA101_16X16_FORMAT_PRINT("well. I'll show you what happens",    161, 248);
		VESA101_16X16_FORMAT_PRINT("when you break your promises to me.", 161, 264);
		VESA101_16X16_FORMAT_PRINT("[I'm gonna make you pay!",            161, 280);
		VESA101_16X16_FORMAT_PRINT("",                                    161, 296);
		VESA101_16X16_FORMAT_PRINT("",                                    161, 312);

		if((int)player_racer->money < penalty){

			player_penalty_apply();
		}
		else {

			player_racer->money -= penalty;
		}
	}
	else {

		if(job_hitman_result == 1){

			strcpy(amount_str, "6000");
			player_racer->money += 6000;
		}

		if(job_hitman_result == 2){

			strcpy(amount_str, "4000");
			player_racer->money += 4000;
		}

		if(job_hitman_result == 3){

			strcpy(amount_str, "3000");
			player_racer->money += 3000;
		}

		if(job_hitman_result == 4){

			strcpy(amount_str, "2000");
			player_racer->money += 2000;
		}

		if(job_hitman_result == 5){

			strcpy(amount_str, "1000");
			player_racer->money += 1000;
		}

		if(job_hitman_result == 6){

			strcpy(amount_str, "500");
			player_racer->money += 500;
		}

		VESA101_16X16_FORMAT_PRINT("[You totally slew that car.", 161, 168);
		VESA101_16X16_FORMAT_PRINT("", 161, 184);
		VESA101_16X16_FORMAT_PRINT("A killer race! The bullets took the", 161, 200);
		VESA101_16X16_FORMAT_PRINT("sky like clouds of locusts, and", 161, 216);
		VESA101_16X16_FORMAT_PRINT("the screams of motors were a", 161, 232);
		VESA101_16X16_FORMAT_PRINT("banshee wail. [Death!{ You were", 161, 248);
		VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(text, "beautiful, ["), job_target_name), " is in a car-"), 161, 264);
		VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(text, "[coffin grave. $"), amount_str), ", your money."), 161, 280);
		VESA101_16X16_FORMAT_PRINT("", 161, 296);
		VESA101_16X16_FORMAT_PRINT("", 161, 312);
	}

	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);

	return 0;
}
