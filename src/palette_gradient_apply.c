#include "drally.h"


void palette_gradient_apply(__DWORD__ color_r, __DWORD__ color_g, __DWORD__ color_b){

	__DWORD__ 	color_index;

	color_index = -1;
	while(++color_index < 0x10){

		__DISPLAY_SET_PALETTE_COLOR(color_b*(9*color_index+16)/160, color_g*(9*color_index+16)/160, color_r*(9*color_index+16)/160, 0x40+color_index);
		__DISPLAY_SET_PALETTE_COLOR(color_b+color_index*(63-color_b)/16, color_g+color_index*(63-color_g)/16, color_r+color_index*(63-color_r)/16, 0x50+color_index);
	}
}
