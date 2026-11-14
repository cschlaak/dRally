#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



static const char rewards[6][6] = { "12000", "8000", "6000", "4000", "2000", "1000" };

// STREOIDS RESULT
int race_result_steroids_job_apply(void){

	__BYTE__ 	pixel;
	char 		reward_text[0x34];
	int 		i, j, result, penalty;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	result = 0;
	ui_dialog_frame_draw(0x21, 0x83, 0x1e2, 0xe6, 1);

	j = -1;
	while(++j < 0x80){

		i = -1;
		while(++i < 0x68){

			if((pixel = bpk_drugdeal[0x68*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+45, j+168)] = pixel;
		}
	}

	if((int)job_steroids_result <= 0){

		if(job_steroids_result == -1) penalty = 6000;
		if(job_steroids_result == -2) penalty = 4000;
		if(job_steroids_result == -3) penalty = 3000;
		if(job_steroids_result == -4) penalty = 2000;
		if(job_steroids_result == -5) penalty = 1000;
		if(job_steroids_result == -6) penalty = 500;

		VESA101_16X16_FORMAT_PRINT("[Where're my steroids?", 161, 168);
		VESA101_16X16_FORMAT_PRINT("", 161, 184);
		VESA101_16X16_FORMAT_PRINT("[The whole deal went sour{ because", 161, 200);
		VESA101_16X16_FORMAT_PRINT("of your incompetence. A few slick", 161, 216);
		VESA101_16X16_FORMAT_PRINT("turns of the wheel, but no, nope!", 161, 232);
		VESA101_16X16_FORMAT_PRINT("I'm not happy, and when I'm not", 161, 248);
		VESA101_16X16_FORMAT_PRINT("happy I am mad, and when I am", 161, 264);
		VESA101_16X16_FORMAT_PRINT("mad [bad things happen - to you!", 161, 280);
		VESA101_16X16_FORMAT_PRINT("", 161, 296);
		VESA101_16X16_FORMAT_PRINT("", 161, 312);

		if((int)player_racer->money < penalty){

			result = player_penalty_apply();
		}
		else {

			player_racer->money -= penalty;
		}
	}
	else {

		if(job_steroids_result == 1) player_racer->money += 12000;
		if(job_steroids_result == 2) player_racer->money += 8000;
		if(job_steroids_result == 3) player_racer->money += 6000;
		if(job_steroids_result == 4) player_racer->money += 4000;
		if(job_steroids_result == 5) player_racer->money += 2000;
		if(job_steroids_result == 6) player_racer->money += 1000;

		VESA101_16X16_FORMAT_PRINT("[What motorized steroid peddling!", 161, 168);
		VESA101_16X16_FORMAT_PRINT("", 161, 184);
		VESA101_16X16_FORMAT_PRINT("Wow, my main man. I didn't know", 161, 200);
		VESA101_16X16_FORMAT_PRINT("there was that much smoke in the", 161, 216);
		VESA101_16X16_FORMAT_PRINT("whole burning hell, and through", 161, 232);
		VESA101_16X16_FORMAT_PRINT("it all, bearing gifts like some", 161, 248);
		VESA101_16X16_FORMAT_PRINT("blessed beast, you came. And [this", 161, 264);
		VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(reward_text, "[here is prime stuff! $"), rewards[job_steroids_result-1]), ", to you."), 161, 280);
		VESA101_16X16_FORMAT_PRINT("", 161, 296);
		VESA101_16X16_FORMAT_PRINT("", 161, 312);
	}

	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);

	return result;
}
