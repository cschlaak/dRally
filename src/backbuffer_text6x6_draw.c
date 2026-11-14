#include "drally.h"


// Text in the race's native 6x6 font (font_6x6_glyphs_native, RS_X(6) x RS_Y(6) glyphs,
// colour 0 transparent) into a buffer of the given row stride, from dst on: the
// HUD panel's driver names, pickup popups, the race messages, the F1 info screen.
void race_text6x6_draw(__BYTE__ * dst, int stride, const char * text){

	int 		n, i, j;
	__BYTE__ 	px;
	__BYTE__ * 	glyph;

	n = -1;
	while(text[++n]){

		glyph = &font_6x6_glyphs_native[RS2(0x24)*(text[n]-0x20)];

		j = -1;
		while(++j < RS_Y(6)){

			i = -1;
			while(++i < RS_X(6)) if((px = glyph[RS_X(6)*j+i]) != 0) dst[stride*j+RS_X(6)*n+i] = px;
		}
	}
}

// x/y are native pixel coordinates in the BACKBUFFER.
void backbuffer_text6x6_native_draw_xy(const char * s, int x, int y){ race_text6x6_draw(BACKBUFFER+RACE_BB_STRIDE*y+x, RACE_BB_STRIDE, s); }
