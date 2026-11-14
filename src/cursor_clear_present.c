#include "drally.h"




void cursor_clear_present(__DWORD__ x, __DWORD__ y){

	__DWORD__ 	row_offset;

	row_offset = -1;
	while(++row_offset < 0x14) memset(&VESA101_ACTIVESCREEN_PTR[MENU_XY(x, y+row_offset)], 0xc4, 0x14);
	
	VESA101_PRESENTSCREEN();	
}
