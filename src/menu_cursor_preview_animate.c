#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"

static __DWORD__ menu_cursor_bounce_dir = 0;
static __DWORD__ menu_cursor_bounce_frame = 0;



void menu_cursor_preview_animate(__DWORD__ cursor_x, __DWORD__ cursor_y, __DWORD__ cursor_x_offset, __DWORD__ show_car_preview, __DWORD__ preview_base_x, __DWORD__ preview_base_y){

	int 	n, x, y;


	frame_tasks_and_multiplayer_poll();
	menu_cursor_bounce_frame++;

	if((int)menu_cursor_bounce_frame <= 0xa){

		x = MENU_XY(cursor_x+cursor_x_offset, cursor_y);
		y = x/MENU_W;
		x = x%MENU_W;
		font_print_at_xy(FONT_BIG3B, "\x7f", x, y);
	}
	else {

		n = -1;
		while(++n < 0x1e) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(cursor_x+cursor_x_offset, cursor_y+n+2), 0xc4, 0x14);
	}
	
	if((int)menu_cursor_bounce_frame > 0x14) menu_cursor_bounce_frame = 0;

	VESA101_PRESENTRECTANGLE(
		MENU_XY(cursor_x+cursor_x_offset, cursor_y),
		VESA101_ACTIVESCREEN_PTR+MENU_XY(cursor_x+cursor_x_offset, cursor_y),
		0x14,
		0x20);

	if(menu_cursor_bounce_dir == 0){

		if(show_car_preview != 0){

			racer_t * racer_list = racers_table;
			racer_t * player_racer = &racer_list[player_racer_idx];

			frame96_blit(preview_base_x+0x1a0, preview_base_y+0x50, car_anim_frame, bpk_car_frames[player_racer->car]);

			VESA101_PRESENTRECTANGLE(
				MENU_XY(preview_base_x+416, preview_base_y+80),
				VESA101_ACTIVESCREEN_PTR+MENU_XY(preview_base_x+416, preview_base_y+80),
				0x60,
				0x40);

			car_anim_frame++;
			if((int)car_anim_frame > 0x3f) car_anim_frame = 0;
		}

		menu_cursor_bounce_dir = 1;
	}
	else {

		menu_cursor_bounce_dir = 0;
	}
}
