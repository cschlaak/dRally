#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"



// the characters the starting-money input accepts: the digits
static __BYTE__ money_input_chars[0x100] = {
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

// Multiplayer Initialize A New Game
void multiplayer_new_game_setup_show(int menu_action){

#if defined(DR_MULTIPLAYER)
	__DWORD__ 	started;
	__BYTE__ 	money_text[0xc];
	int 	n;


	if(menu_action != -1){

		while(1){

			memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);
			strcpy(menu_row_labels[4][2], (UseWeapons == 0)?"Weapons Off":"Weapons On");

			menu_box_draw(0, 0);
			menu_box_draw(2, 0);
			menu_box_draw(4, 1);
			screen_transition_reset_and_present(0);

			n = menu_selection_loop_run(4);
			switch(n){
			case 0:	// SELECT TRACKS
				multiplayer_track_selection_setup();
				multiplayer_race_active = 1;
				break;
			case 1:	// ENTER MONEY
				menu_box_draw(4, 0);
				ui_dialog_frame_draw(0x69, 0x10e, 0x1ae, 0x4f, 1);
				font_print_at_xy(FONT_SMA3A, "Enter the sum available to each player?", 130, 282);
				font_print_at_xy(FONT_BIG3B, "$", 130, 298);
				VESA101_PRESENTSCREEN();
				itoa_watcom106(MP_MONEY, money_text, 0xa);
				ui_text_input_dialog(money_text, 0x96, 0x12a, money_input_chars, 5, 0x96, 1, 1, 0);
				MP_MONEY = atoi(money_text);

				if((int)MP_MONEY < 0x64){

					while(1){

						ui_dialog_frame_draw(0x69, 0x10e, 0x1ae, 0x4f, 1);
						font_print_at_xy(FONT_SMA3A, "Enter the sum available to each player?", 130, 282);
						font_print_at_xy(FONT_BIG3B, "$", 130, 298);
						VESA101_PRESENTSCREEN();
						itoa_watcom106(100, money_text, 0xa);
						ui_text_input_dialog(money_text, 0x96, 0x12a, money_input_chars, 5, 0x96, 1, 1, 0);
						MP_MONEY = atoi(money_text);
						if((int)MP_MONEY >= 100) break;
					}
				}
				break;
			case 2:	// WEAPONS ON/OFF
				if(UseWeapons == 0){

					UseWeapons = 1;
					strcpy(menu_row_labels[4][2], "Weapons On");
				}
				else {

					UseWeapons = 0;
					strcpy(menu_row_labels[4][2], "Weapons Off");
				}
				break;
			case 3:	// INITIALIZE GAME
				started = multiplayer_get_player_count();	// Network Initialize Game

				if(started != 0) n = -1;
				break;
			case 4:	// PREVIOUS MENU
				n = -1;
				menu_boxes[4].row_i = 0;

				while(1){

					if(menu_row_enabled[4][menu_boxes[4].row_i] != 0) break;
						
					if((int)menu_boxes[4].row_i >= (int)(menu_boxes[4].row_n-1)){

						menu_boxes[4].row_i = 0;
					}
					else {
					
						menu_boxes[4].row_i++;
					}
				}
				break;
			default:
				break;
			}

			if(n == -1) break;
		}
	}
#endif
}
