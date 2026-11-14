#include "drally.h"
#include "drally_fonts.h"


void menu_box_draw(__DWORD__ menu_idx, __DWORD__ draw_active){

	int 			row, icon_y, icon_x;
	__BYTE__ 		icon_px;
	menubox_t * 	menu_box;
	__BYTE__ *		row_enabled;
	char(*row_text)[50];

	menu_box = &menu_boxes[menu_idx];
	row_text = menu_row_labels[menu_idx];
	row_enabled = menu_row_enabled[menu_idx];

	ui_dialog_frame_draw(menu_box->x, menu_box->y, menu_box->w, menu_box->h, draw_active);

	row = -1;
	while(++row < (int)menu_box->row_n){

		if(row != menu_box->row_i){

			if((row_enabled[row] != 1)||(draw_active == 0)){

				font_print_at_xy(FONT_BIG3D, row_text[row], menu_box->x+32, menu_box->y+row*menu_box->row_h+5);
			}
			else {

				font_print_at_xy(FONT_BIG3B, row_text[row], menu_box->x+32, menu_box->y+row*menu_box->row_h+5);
			}
		}
		else {

			if(draw_active == 0){

				font_print_at_xy(FONT_BIG3D, row_text[row], menu_box->x+32, menu_box->y+row*menu_box->row_h+5);
			}
			else {

				/* Draw the animated 20x20 selector icon for the active row. */
				icon_y = -1;
				while(++icon_y < 0x14){

					icon_x = -1;
					while(++icon_x < 0x14){

						icon_px = bpk_cursor[(int)cursor_anim_frame*0x190+0x14*icon_y+icon_x];
						if(icon_px) VESA101_ACTIVESCREEN_PTR[MENU_XY(menu_box->x+icon_x+9, menu_box->y+row*menu_box->row_h+icon_y+11)] = icon_px;
					}
				}

				font_print_at_xy(FONT_BIG3A, row_text[row], menu_box->x+32, menu_box->y+row*menu_box->row_h+5);
			}
		}
	}
}