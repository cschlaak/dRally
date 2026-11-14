#include "drally.h"
#include "drally_keyboard.h"
#include "drally_fonts.h"
#include "sfx.h"


static void yes_no_prompt_draw_yes_selected(int x, int y){

	font_print_at_xy(FONT_BIG3A, "yes", x+30, y-7);
	font_print_at_xy(FONT_BIG3B, "no", x+200, y-7);
}

static void yes_no_prompt_draw_no_selected(int x, int y){

	font_print_at_xy(FONT_BIG3B, "yes", x+30, y-7);
	font_print_at_xy(FONT_BIG3A, "no", x+200, y-7);
}

static void yes_no_prompt_draw_choice(int x, int y, __BOOL__ is_yes_selected){ (is_yes_selected == 1)?yes_no_prompt_draw_yes_selected(x, y):yes_no_prompt_draw_no_selected(x, y); }

int menu_yes_no_prompt_run(int x, int y, __DWORD__ allow_escape_cancel, __BOOL__ * is_yes_selected){

	int 	n, i, j, status;
	__BYTE__ 	tmp;


	yes_no_prompt_draw_choice(x, y, *is_yes_selected);
	VESA101_PRESENTSCREEN();

	status = 0;
	while(!status){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();

		n = -1;
		while(++n < 0x14) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(x+7+0xaa*!*is_yes_selected, y+n), 0xc4, 0x14);

		j = -1;
		while(++j < 0x14){

			i = -1;
			while(++i < 0x14){
				
				tmp = bpk_cursor[0x190*cursor_anim_frame+0x14*j+i];
				if(tmp) VESA101_ACTIVESCREEN_PTR[MENU_XY(x+i+7+0xaa*!*is_yes_selected, y+j)] = tmp;
			}
		}

		VESA101_PRESENTRECTANGLE(MENU_XY(x+2, y), VESA101_ACTIVESCREEN_PTR+MENU_XY(x+2, y), 0xf0, 0x1c);
		cursor_anim_frame++;

		if(cursor_anim_frame > 0x31) cursor_anim_frame = 0;

		switch(input_poll_key()){
		case DR_SCAN_ESCAPE:
			if(allow_escape_cancel != 0){
			
				status = -2;
				*is_yes_selected = 0;
			}
			break;
		case DR_SCAN_Y:
		case DR_SCAN_LEFT:
		case DR_SCAN_KP_4:
			if(*is_yes_selected == 0) dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);

			n = -1;
			while(++n < 0x19) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(x+2, y+n), 0xc4, 0xf0);

			yes_no_prompt_draw_choice(x, y, (*is_yes_selected = 1));
			break;
		case DR_SCAN_N:
		case DR_SCAN_RIGHT:
		case DR_SCAN_KP_6:
			if(*is_yes_selected == 1) dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
			
			n = -1;
			while(++n < 0x19) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(x+2, y+n), 0xc4, 0xf0);

			yes_no_prompt_draw_choice(x, y, (*is_yes_selected = 0));
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			status = -1;
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif
			break;
		default:
			break;
		}
	}

	dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);

	return !!(status != -2);
}
