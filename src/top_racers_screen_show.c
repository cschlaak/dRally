#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"


void top_racers_screen_show(void){

	char 		text[0x2c];
	int 		i, j, n, x, y, rank, label_pos, row_pos;
	__BYTE__ 	px, key;
	racer_t * 	racer_list;
	racer_t * 	player_racer;


	racer_list = racers_table;
	player_racer = &racer_list[player_racer_idx];
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
	panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
	victory_story_push_all();
	chatbox_render_minimized();

	j = -1;
	while(++j < 0x36){

		i = -1;
		while(++i < MENU_W){

			if((px = bpk_fametxt[MENU_XY(i, j)]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i, j+84)] = px;
		}
	}

	// first hall of fame slot (of 10, 0x14 bytes each) with more races than the player
	n = player_racer->races;
	rank = -1;
	i = -1;
	while(++i < 0xa){

		if(n < (int)hall_of_fame[i].races){

			rank = i;
			break;
		}
	}

	if(rank >= 0){

		n = 0xa;
		while(--n > rank) hall_of_fame[n] = hall_of_fame[n-1];

		strcpy(hall_of_fame[rank].name, player_racer->name);
		strupr_watcom106(hall_of_fame[rank].name);
		hall_of_fame[rank].races = player_racer->races;
		hall_of_fame[rank].difficulty = difficulty;
		gameover_hall_of_fame_border_draw(0x11, 0x16*rank+0x8a, 0x25b, 0x18);
		CONFIG_WRITE();
	}

	n = -1;
	while(++n < 0xa){

		itoa_watcom106(n+1, text, 10);
		strcat(text, ".");
		label_pos = MENU_XY(36, 0x16*n+144);
		if(n == 9) label_pos -= 8;
		font_print_at_xy(FONT_MED1A, text, label_pos%MENU_W, label_pos/MENU_W);
		strcpy(text, hall_of_fame[n].name);
		strupr_watcom106(text);
		row_pos = MENU_W*(0x16*n+0x90);

		x = 7817+0x3700*(n+6);
		y = x/MENU_W;
		x = x%MENU_W;
		font_print_at_xy(FONT_MED1A, text, x, y);
		itoa_watcom106(hall_of_fame[n].races, text, 10);

		if(((int)hall_of_fame[n].races >= 0)&&((int)hall_of_fame[n].races < 0xa)){
				
			x = row_pos+0x158;
			y = x/MENU_W;
			x = x%MENU_W;
			font_print_at_xy(FONT_MED1A, text, x, y);
		}

		if(((int)hall_of_fame[n].races >= 0xa)&&((int)hall_of_fame[n].races < 0x64)){

			x = 8016+0x3700*(n+6);
			y = x/MENU_W;
			x = x%MENU_W;
			font_print_at_xy(FONT_MED1A, text, x, y);
		}

		if((int)hall_of_fame[n].races >= 0x64){
				
			x = 8008+0x3700*(n+6);
			y = x/MENU_W;
			x = x%MENU_W;
			font_print_at_xy(FONT_MED1A, text, x, y);
		}

		strcpy(text, difficulty_names[hall_of_fame[n].difficulty]);
		x = 8109+0x3700*(n+6);
		y = x/MENU_W;
		x = x%MENU_W;
		font_print_at_xy(FONT_MED1A, strupr_watcom106(text), x, y);
	}

	VESA101_PRESENTSCREEN();
	player_palette_apply();
	palette_fade_in();

	input_poll_key();
	input_poll_char();

	while(1){

		frame_tasks_and_multiplayer_poll();
		key = input_poll_key();
		
#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE != 0)&&(key == 0x3b)){
		
			chatbox_window_refresh();
			key = 0;
		}
#endif // DR_MULTIPLAYER

		if(key != 0) break;
	}
	
	input_poll_key();
	input_poll_char();
}
