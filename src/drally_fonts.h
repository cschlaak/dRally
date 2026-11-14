#ifndef __DRALLY_FONTS_H
#define __DRALLY_FONTS_H

#include "drally.h"

#pragma pack(push,1)
typedef struct font_props_s {
	__BYTE__ 	w;
	__BYTE__ 	h;
	__BYTE__ 	props[];
} font_props_t;
#pragma pack(pop)

// fonts.c: glyph widths per font (props[] from character 0x20 on)
extern const font_props_t font_props_big;
extern const font_props_t font_props_small;
extern const font_props_t font_props_medium;
extern const font_props_t font_props_solid;

#define FONTPROPS01 	0x01	// font_props_big
#define FONTPROPS02 	0x02	// font_props_small
#define FONTPROPS03		0x03	// font_props_medium
#define FONTPROPS04		0x04	// font_props_solid

#define FONTDATA01		0x0100 	// bpk_f_big3d
#define FONTDATA02		0x0200	// bpk_f_big3b
#define FONTDATA03 		0x0300	// bpk_f_big3a
#define FONTDATA04		0x0400	// bpk_f_sma3a
#define FONTDATA05		0x0500	// bpk_f_med1a
#define FONTDATA06 		0x0600	// bpk_f_sma3b
#define FONTDATA07		0x0700	// bpk_f_sma3c

#define FONT_BIG3D (FONTDATA01|FONTPROPS01)
#define FONT_BIG3B (FONTDATA02|FONTPROPS01)
#define FONT_BIG3A (FONTDATA03|FONTPROPS01)
#define FONT_SMA3A (FONTDATA04|FONTPROPS02)
#define FONT_MED1A (FONTDATA05|FONTPROPS03)
#define FONT_SMA3B (FONTDATA06|FONTPROPS02)
#define FONT_SMA3C (FONTDATA07|FONTPROPS02)

void font_render_text(__BYTE__ * font_bitmap, const font_props_t * font_props, const char * text, __DWORD__ dst_off);
void font_render_text_xy(__POINTER__ font, const font_props_t * font_props, const char * str, int x, int y);
int getTextWidth(int props, const char * s);
void font_print_at_xy(int code, const char * str, int x, int y);

void VESA101_16X16_FORMAT_PRINT(const char * str, int x, int y);

#endif // __DRALLY_FONTS_H
