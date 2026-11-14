#include "drally.h"



void panel_background_with_bars_draw(__DWORD__ panel_x, __DWORD__ panel_y, __DWORD__ panel_w, __DWORD__ panel_h){

	int 	bar_row, row_offset, column_index;

	row_offset = -1;
	while(++row_offset < (int)panel_h){

		memcpy(&VESA101_ACTIVESCREEN_PTR[MENU_XY(panel_x+2,row_offset+panel_y-4)], &VESA101_BACKGROUND[MENU_XY(panel_x+2,row_offset+panel_y-4)], panel_w-6);
	}

	bar_row = -1;
	while(++bar_row < 0xa){

		column_index = -1;
		while(++column_index < MENU_W){

			if(bpk_chatlin1[MENU_XY(column_index,bar_row)]){
				
				VESA101_ACTIVESCREEN_PTR[MENU_XY(column_index,bar_row+panel_y+1)] = bpk_chatlin1[MENU_XY(column_index,bar_row)];
				VESA101_ACTIVESCREEN_PTR[MENU_XY(column_index,bar_row+panel_y+panel_h-9)] = bpk_chatlin1[MENU_XY(column_index,bar_row)];
			}
		}
	}
}
