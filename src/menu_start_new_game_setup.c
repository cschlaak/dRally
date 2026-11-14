#include "drally.h"



void menu_start_new_game_setup_reset(void){

	menu_row_enabled[0][1] = 1;
	menu_row_enabled[1][1] = 0;
	menu_row_enabled[1][2] = 0;
	strcpy(menu_row_labels[1][0], "Start A New Game");
	menu_row_enabled[1][4] = 0;
	signup_tier2_offered = 0;
	signup_tier1_offered = 0;
	underground_market_open = 0;
	career_first_run = 0;
	strcpy(menu_row_labels[0][0], "Start Racing");
	racers_roster_initialize();
	menu_boxes[1].row_i = 0;
	new_game_first_race = 1;
}
