#include "drally.h"

#define LOC43	43

#define COOUV(u,v) (0xf*(v)+(u))



static void transition_volume_update(int fade_direction, int progress_step){

	if(fade_direction == -1) dRally_Sound_setMasterVolume((0x10000/LOC43)*(LOC43-progress_step));
	if(fade_direction == 1) dRally_Sound_setMasterVolume((0x10000/LOC43)*progress_step);
}

static void transition_blocks_draw_step(int block_mode, int level_count, int offset){

	int 	tile_x, tile_y, block_row, block_index, screen_offset;

	frame_palette_cycle_and_hotkeys();

	block_index = -1;
	while(++block_index < level_count){

		block_row = -1;
		while(++block_row < 10){
			
			tile_y = -1;
			while(++tile_y < 15){

				tile_x = -1;
				while(++tile_x < 15){

					if(bpk_15x150[COOUV(tile_x, COOUV(tile_y, block_row))] != 0){
						
						screen_offset = MENU_XY(COOUV(tile_x, block_mode+block_row), COOUV(tile_y, block_index+5)-2+offset);
						VESA101_ACTIVESCREEN_PTR[screen_offset] = VESA101_ScreenBufferA[screen_offset];
					}
				}
			}
		}
	}

	screen_offset = MENU_XY(15*block_mode, 15*5-2+offset);
	VESA101_PRESENTRECTANGLE(screen_offset, VESA101_ACTIVESCREEN_PTR+screen_offset, 15*10, 15*level_count);
}

static void transition_blocks_animate(int fade_direction, int level_count, int y_offset, int update_volume){

	int		n;

	n = -1;
	while(++n < LOC43){

		transition_blocks_draw_step(n, level_count, y_offset);
		if(update_volume) transition_volume_update(fade_direction, n);
	}

	input_poll_key();
	input_poll_char();
}

void screen_transition_reset_and_present(int v){


	if((v != 0)||(multiplayer_race_active != 0)){

		VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
		transition_blocks_animate(0, 22, 2, 0);

		if((v == 0)&&(multiplayer_race_active != 0)) multiplayer_race_active = 0;
	}

	VESA101_PRESENTSCREEN();
}

// GOING TO PREPARE TO RACE 
void screen_transition_wide(int fade_direction){ transition_blocks_animate(fade_direction, 27, 0, 1); }
void screen_transition_narrow(int fade_direction){ transition_blocks_animate(fade_direction, 22, 2, 1); }
