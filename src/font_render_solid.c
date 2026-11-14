#include "drally.h"
#include "drally_fonts.h"


static int c_index(int ch){ return ((ch &= 0xff) == '$') ? 0 : ch-0x2f; }
static __BYTE__ c_width(int ch){ return font_props_solid.props[c_index(ch)]; }

void font_render_solid(const char * text, __DWORD__ dst_offset){

	int 	pixel_x, pixel_y, glyph_width, glyph_height, char_index, glyph_dst_offset, glyph_src_offset;


	glyph_dst_offset = dst_offset;
	glyph_width = font_props_solid.w;
	glyph_height = font_props_solid.h;

	char_index = -1;
	while(text[++char_index]){

		glyph_src_offset = c_index(text[char_index])*glyph_width*glyph_height;

		pixel_y = -1;
		while(++pixel_y < glyph_height){

			pixel_x = -1;
			while(++pixel_x < glyph_width) VESA101_ACTIVESCREEN_PTR[MENU_XY(glyph_dst_offset+pixel_x, pixel_y)] = bpk_f_sma3f[glyph_src_offset+glyph_width*pixel_y+pixel_x];
		}

		glyph_dst_offset += c_width(text[char_index]);
	}
}

int font_text_width_solid(const char * s){

	return (0x60-getTextWidth(FONTPROPS04, s))/2;
}
