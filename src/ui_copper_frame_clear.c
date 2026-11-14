#include "drally.h"


// SHOP, MARKET, RACE SIGNUP REMOVE COPPER FRAME
void ui_copper_frame_clear(__DWORD__ x, __DWORD__ y, __DWORD__ width, __DWORD__ height){

	const int border_thickness = 5;
	const int screen_row_stride = MENU_W;
	__BYTE__ * active_screen;
	__BYTE__ * background_screen;

	active_screen = VESA101_ACTIVESCREEN_PTR;
	background_screen = VESA101_BACKGROUND;

	// Restore top border strip (5 rows).
	for(int row_index = 0; row_index < border_thickness; row_index++){
		memcpy(active_screen+screen_row_stride*(y+row_index)+x, background_screen+screen_row_stride*(y+row_index)+x, width);
	}

	// Restore bottom border strip (5 rows).
	for(int row_index = 0; row_index < border_thickness; row_index++){
		memcpy(active_screen+screen_row_stride*(y+height-border_thickness+row_index)+x, background_screen+screen_row_stride*(y+height-border_thickness+row_index)+x, width);
	}

	if(height <= 0) return;

	// Restore left border strip (5 columns) excluding already-restored corners.
	for(int row_index = border_thickness; row_index < (int)height-border_thickness; row_index++){
		memcpy(active_screen+screen_row_stride*(y+row_index)+x, background_screen+screen_row_stride*(y+row_index)+x, border_thickness);
	}

	// Restore right border strip (5 columns) excluding already-restored corners.
	for(int row_index = border_thickness; row_index < (int)height-border_thickness; row_index++){
		memcpy(active_screen+screen_row_stride*(y+row_index)+x+width-border_thickness, background_screen+screen_row_stride*(y+row_index)+x+width-border_thickness, border_thickness);
	}
}
