#include "drally.h"
#include "drally_fonts.h"




void font_render_text(__BYTE__ * font_bitmap, const font_props_t * font_props, const char * text, __DWORD__ dst_off){

	__DWORD__ 	char_index, glyph_index, pixel_x, pixel_y;
	__BYTE__ * 	glyph_src;
	__BYTE__ *	dst;

	dst = VESA101_ACTIVESCREEN_PTR+dst_off;
	char_index = -1;
	while(text[++char_index]){

		if(text[char_index] != (char)0xfa){

			glyph_index = text[char_index]-0x20;
			glyph_src = font_bitmap+font_props->w*font_props->h*glyph_index;

			pixel_y = -1;
			while(++pixel_y < font_props->h){

				pixel_x = -1;
				while(++pixel_x < font_props->w){

					if(glyph_src[pixel_x] != 0) dst[MENU_XY(pixel_x, pixel_y)] = glyph_src[pixel_x];
				}
				glyph_src += font_props->w;
			}

			dst += font_props->props[glyph_index];
		}
		else {
		
			dst++;
		}
	}
}


void font_render_text_xy(__POINTER__ font, const font_props_t * font_props, const char * str, int x, int y){

	font_render_text(font, font_props, str, MENU_XY(x, y));
}


void font_print_at_xy(int code, const char * str, int x, int y){

	switch(code){
	case FONT_BIG3D:
		font_render_text_xy(bpk_f_big3d, &font_props_big, str, x, y);
		break;
	case FONT_BIG3B:
		font_render_text_xy(bpk_f_big3b, &font_props_big, str, x, y);
		break;
	case FONT_BIG3A:
		font_render_text_xy(bpk_f_big3a, &font_props_big, str, x, y);
		break;
	case FONT_SMA3A:
		font_render_text_xy(bpk_f_sma3a, &font_props_small, str, x, y);
		break;
	case FONT_MED1A:
		font_render_text_xy(bpk_f_med1a, &font_props_medium, str, x, y);
		break;
	case FONT_SMA3B:
		font_render_text_xy(bpk_f_sma3b, &font_props_small, str, x, y);
		break;
	case FONT_SMA3C:
		font_render_text_xy(bpk_f_sma3c, &font_props_small, str, x, y);
		break;
	default:
		printf("[dRally.Fonts] Unknown font id 0x%04X\n", code);
		break;
	}
}

