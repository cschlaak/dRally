#include "drally.h"
#include "drally_fonts.h"




void chatbox_render_maximized(void){

	int 	n, font;
	char * 	line;

	n = -1;
	while(++n < 0x14c){

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(12, n+120), VESA101_BACKGROUND+MENU_XY(12, n+120), 0x276);
	}

	n = -1;
	while(++n < 0x16){

		font = dRChatbox_getFont(n);
		line = dRChatbox_getLine(n);

		if(font == 0) font_render_text(bpk_f_sma3a, &font_props_small, line, MENU_XY(12, 15*n+119));
		if(font == 1) font_render_text(bpk_f_sma3b, &font_props_small, line, MENU_XY(12, 15*n+119));
		if(font == 2) font_render_text(bpk_f_sma3c, &font_props_small, line, MENU_XY(12, 15*n+119));
	}
}
