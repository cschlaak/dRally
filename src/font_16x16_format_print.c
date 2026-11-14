#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"


static void font_16x16_format_print(const char * a_str, int a_offset){
// 16x16 fonts

	int 		char_index, glyph_x, glyph_y, pixel_x, pixel_y;
	__BYTE__		pixel;
	let16x16_t *	let16;
	font16x16_t *  	fnt16;

	fnt16 = (font16x16_t *)bpk_f_sma3b;
	char_index = -1;
	while(a_str[++char_index]){

		switch(a_str[char_index]){
		case 0x7b:	// '{'
			fnt16 = (font16x16_t *)bpk_f_sma3b;
			break;
		case 0x7d:	// '}'
			fnt16 = (font16x16_t *)bpk_f_sma3c;
			break;
		case 0x5b:	// '['
			fnt16 = (font16x16_t *)bpk_f_sma3a;
			break;
		default:
			let16 = &(*fnt16)[a_str[char_index]-0x20];
			glyph_x = a_offset%MENU_W;
			glyph_y = a_offset/MENU_W;
			pixel_y = -1;
			while(++pixel_y < font_props_small.h){

				pixel_x = -1;
				while(++pixel_x < font_props_small.w){

					if(pixel = (*let16)[pixel_y][pixel_x]) VESA101_ACTIVESCREEN_PTR[MENU_XY(glyph_x+pixel_x, glyph_y+pixel_y)] = pixel;
				}
			}

			a_offset += font_props_small.props[a_str[char_index]-0x20];
			break;
		}
	}
}

void VESA101_16X16_FORMAT_PRINT(const char * str, int x, int y){

	font_16x16_format_print(str, MENU_XY(x, y));
}
