#include "drally.h"
#include "drally_structs_free.h"


// One 6-bit channel scaled by a 16.16 factor (0x640000 = the palette as is, i.e. x100/100), rounded.
__BYTE__ palette_color_scale(__DWORD__ color_value, __DWORD__ scale_factor){

        color_value = scale_factor / 0x10000 * color_value;
        color_value += 0x8000;
        color_value = (int)color_value>>0x10;

        return color_value&0xff;
}


// Sets the colours first..end-1 of the display palette to pal's, scaled (palette_color_scale()).
void palette_scaled_set(const palette_rgb_t * pal, int first, int end, __DWORD__ scale){

	int 	n;

	n = first-1;
	while(++n < end) __DISPLAY_SET_PALETTE_COLOR(palette_color_scale(pal[n].b, scale), palette_color_scale(pal[n].g, scale), palette_color_scale(pal[n].r, scale), n);
}

void palette_upload_full(void){

	palette_scaled_set(palette_active, 0, 0x100, 0x640000);
}
