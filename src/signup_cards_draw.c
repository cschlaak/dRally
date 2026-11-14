#include "drally.h"
#include "drally_fonts.h"

#define COO80UV(u,v) (0x80*(v)+(u))



void signup_cards_draw(void){

	__DWORD__ 	i, j;

	memcpy(&VESA101_ACTIVESCREEN_PTR[MENU_XY(0, 0x16f)], &VESA101_BACKGROUND[MENU_XY(0, 0x16f)], MENU_W*16);
	panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
	chatbox_render_minimized();

	j = -1;
	while(++j < 0x70){

		i = -1;
		while(++i < 0x80){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(0x20+i, 0x80+j)] = bpk_trsnap_frames[race_schedule[0]][COO80UV(i, j)];
			VESA101_ACTIVESCREEN_PTR[MENU_XY(0xc0+i, 0x80+j)] = bpk_trsnap_frames[race_schedule[1]][COO80UV(i, j)];
			VESA101_ACTIVESCREEN_PTR[MENU_XY(0x160+i, 0x80+j)] = bpk_trsnap_frames[race_schedule[2]][COO80UV(i, j)];
		}
	}

	font_print_at_xy(FONT_SMA3A, "$750", 0x49, 0xe0);
	font_print_at_xy(FONT_SMA3A, "$3000", 0xe2, 0xe0);
	font_print_at_xy(FONT_SMA3A, "$12000", 0x17f, 0xe0);
	ui_dialog_frame_draw(0x16, 0x100, 0x94, 0x69, 1);
	ui_dialog_frame_draw(0xb6, 0x100, 0x94, 0x69, 1);
	ui_dialog_frame_draw(0x156, 0x100, 0x94, 0x69, 1);

	j = -1;
	while(++j < 0x20){

		i = -1;
		while(++i < MENU_W){

			if(bpk_entertx2[MENU_XY(i, j)] != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i, 0x50+j)] = bpk_entertx2[MENU_XY(i, j)];
		}
	}

	panel_player_status_draw();
}
