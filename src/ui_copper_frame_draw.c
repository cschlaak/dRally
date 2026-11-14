#include "drally.h"


// SHOP, UNDERGROUND, RACE SIGNUP COPPER FRAME
void ui_copper_frame_draw(__DWORD__ x, __DWORD__ y, __DWORD__ width, __DWORD__ height){

	const int corner_size = 0x18;
	const int edge_margin = 0x30;
	const int screen_row_stride = MENU_W;
	int 		horizontal_span;
	int 		vertical_span;
	__BYTE__ 	pixel;


	// Draw four 24x24 corner sprites of the copper frame.
	for(int row_index = 0; row_index < corner_size; row_index++){

		for(int col_index = 0; col_index < corner_size; col_index++){

			pixel = bpk_choo2[corner_size*row_index+col_index];
			if(pixel != 0) VESA101_ACTIVESCREEN_PTR[screen_row_stride*y+x+screen_row_stride*row_index+col_index] = pixel;

			pixel = bpk_choo2[0x240+corner_size*row_index+col_index];
			if(pixel != 0) VESA101_ACTIVESCREEN_PTR[screen_row_stride*y+x+width-corner_size+screen_row_stride*row_index+col_index] = pixel;

			pixel = bpk_choo2[0x480+corner_size*row_index+col_index];
			if(pixel != 0) VESA101_ACTIVESCREEN_PTR[screen_row_stride*(y+height-corner_size)+x+screen_row_stride*row_index+col_index] = pixel;

			pixel = bpk_choo2[0x6c0+corner_size*row_index+col_index];
			if(pixel != 0) VESA101_ACTIVESCREEN_PTR[screen_row_stride*(y+height-corner_size)+x+width-corner_size+screen_row_stride*row_index+col_index] = pixel;
		}
	}

	// Draw the top and bottom horizontal edges.
	horizontal_span = width-edge_margin;
	for(int col_index = 0; col_index < horizontal_span; col_index++){
		
		VESA101_ACTIVESCREEN_PTR[screen_row_stride*(y+0x2)+x+col_index+corner_size] = 0x16;
		VESA101_ACTIVESCREEN_PTR[screen_row_stride*(y+height-0x3)+x+col_index+corner_size] = 0x16;
	}

	// Draw the left and right vertical edges.
	vertical_span = height-edge_margin;
	for(int row_index = 0; row_index < vertical_span; row_index++){
		
		VESA101_ACTIVESCREEN_PTR[screen_row_stride*y+0x3c00+screen_row_stride*row_index+x+0x2] = 0x16;
		VESA101_ACTIVESCREEN_PTR[screen_row_stride*y+0x3c00+screen_row_stride*row_index+x+width-0x3] = 0x16;
	}
}
