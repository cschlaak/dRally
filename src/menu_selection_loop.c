#include "drally.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "sfx.h"


static int menu_row_change_wrap(menubox_t * menu_box, int step){ return (menu_box->row_i = (menu_box->row_n+menu_box->row_i+step)%menu_box->row_n); }

static void menu_row_highlight_draw(menubox_t * menu_box, __POINTER__ font, int menu_index){

	int 	n, box_x, box_y;

	box_x = menu_box->x+7;
	box_y = menu_box->y+menu_box->row_h*menu_box->row_i+5;

	n = -1;
	while(++n < 22) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+2, box_y+n+5), 0xc4, menu_box->w-20);

	font_render_text(font, &font_props_big, menu_row_labels[menu_index][menu_box->row_i], MENU_XY(box_x+25, box_y));
	VESA101_PRESENTRECTANGLE(MENU_XY(box_x, box_y+1), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x, box_y+1), menu_box->w-10, 0x20);
}

static void menu_tire_icon_draw(__DWORD__ menu_index){

	int 			i, j, box_x, box_y;
	__BYTE__ 		px;
	menubox_t *		menu_box;

	
	menu_box = &menu_boxes[menu_index];
	box_x = menu_box->x+9;
	box_y = menu_box->y+menu_box->row_h*menu_box->row_i+11;

	j = -1;
	while(++j < 20){

		i = -1;
		while(++i < 20){

			px = bpk_cursor[400*cursor_anim_frame+20*j+i];
			VESA101_ACTIVESCREEN_PTR[MENU_XY(box_x+i, box_y+j)] = (px != 0)?px:0xc4;
		}
	}

	VESA101_PRESENTRECTANGLE(MENU_XY(box_x, box_y), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x, box_y), 20, 20);
}

// MENU UP (-1) / DOWN (+1): the highlight moves to the next enabled row, wrapping around.
static void menu_selection_move(__DWORD__ menu_index, int step){

	menu_row_highlight_draw(&menu_boxes[menu_index], bpk_f_big3b, menu_index);
	while(!menu_row_enabled[menu_index][menu_row_change_wrap(&menu_boxes[menu_index], step)]);
	menu_row_highlight_draw(&menu_boxes[menu_index], bpk_f_big3a, menu_index);
	menu_tire_icon_draw(menu_index);
}

// MENU LAST ITEM
static void menu_selection_last(__DWORD__ menu_index){

	menu_row_highlight_draw(&menu_boxes[menu_index], bpk_f_big3b, menu_index);
	menu_boxes[menu_index].row_i = menu_boxes[menu_index].row_n-1;
	menu_row_highlight_draw(&menu_boxes[menu_index], bpk_f_big3a, menu_index);
	menu_tire_icon_draw(menu_index);
}

// SPINNING TIRE ICON
void menu_tire_icon_spin_update(__DWORD__ menu_index){

	menu_tire_icon_draw(menu_index);
	cursor_anim_frame = (cursor_anim_frame+1)%50;
}

int menu_selection_loop_run(__DWORD__ menu_index){

	int 		rslt, n;
	__BYTE__ 	LastScan;

	rslt = -2;
	n = 0;
	while((multiplayer_in_game == 0)&&(rslt == -2)){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		menu_tire_icon_spin_update(menu_index);	// SPINNING TIRE ICON
		LastScan = input_poll_key();

		if(menu_index == 0){
 
			if(LastScan) n = 0;
			else if(++n > 1800){
			
				menu_attract_mode_run();
				n = 0;
			}
		}

		switch(LastScan){
		case DR_SCAN_ESCAPE:
			if(menu_index){

				rslt = -1;
				dRally_Sound_pushEffect(1, SFX_CLICK_1, 0, sfx_volume, 0x28000, 0x8000);
			}
			else {

				if(menu_boxes[menu_index].row_i == (menu_boxes[menu_index].row_n-1)) break;
				menu_selection_last(menu_index); // MENU LAST ITEM
				dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
			}
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_SPACE:
		case DR_SCAN_KP_ENTER:
			rslt = (int)menu_boxes[menu_index].row_i;
			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_UP:
		case DR_SCAN_KP_8:
			menu_selection_move(menu_index, -1);	// MENU UP
			dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
			break;
		case DR_SCAN_DOWN:
		case DR_SCAN_KP_2:
			menu_selection_move(menu_index, 1);	// MENU DOWN
			dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
			break;
		default:
			break;
		}
	}

	if(multiplayer_in_game != 0) rslt = -1;

	return rslt;
}
