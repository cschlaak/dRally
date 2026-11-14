#include "drally.h"

#define COO14UV(u,v) (0x14*(v)+(u))



void cursor_animate_present(__DWORD__ x, __DWORD__ y){

	__DWORD__ 	cursor_x, cursor_y;
	__BYTE__ * 	cursor;
	__BYTE__ 	pixel;

	cursor_y = -1;
	while(++cursor_y < 0x14) memset(&VESA101_ACTIVESCREEN_PTR[MENU_XY(x, y+cursor_y)], 0xc4, 0x14);

	cursor = &bpk_cursor[400*cursor_anim_frame];
	cursor_y = -1;
	while(++cursor_y < 0x14){

		cursor_x = -1;
		while(++cursor_x < 0x14){

			if((pixel = cursor[COO14UV(cursor_x, cursor_y)])) VESA101_ACTIVESCREEN_PTR[MENU_XY(x+cursor_x, y+cursor_y)] = pixel;
		}
	}

	VESA101_PRESENTRECTANGLE(MENU_XY(x, y), &VESA101_ACTIVESCREEN_PTR[MENU_XY(x, y)], 0x14, 0x14);
	if(++cursor_anim_frame > 0x31) cursor_anim_frame = 0;
}
