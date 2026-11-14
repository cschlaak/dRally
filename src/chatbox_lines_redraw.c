#include "drally.h"
#include "drally_fonts.h"




void chatbox_lines_redraw(void){

	int 	line_i, font_id;
	char * 	line_text;

	const int chat_area_top = 120;
	const int chat_area_h = 350;
	const int chat_area_x = 0xc;
	const int chat_area_w = 0x276;
	const int chat_line_count = 0x16;
	
	
	line_i = -1;
	while(++line_i < chat_area_h){

		memcpy(
			VESA101_ACTIVESCREEN_PTR+MENU_XY(chat_area_x, line_i+chat_area_top),
			VESA101_BACKGROUND+MENU_XY(chat_area_x, line_i+chat_area_top),
			chat_area_w);
	}

	line_i = -1;
	while(++line_i < chat_line_count){

		font_id = dRChatbox_getFont(line_i);
		line_text = dRChatbox_getLine(line_i);

		if(font_id == 0) font_render_text(bpk_f_sma3a, &font_props_small, line_text, MENU_XY(12, 15*line_i+119));
		if(font_id == 1) font_render_text(bpk_f_sma3b, &font_props_small, line_text, MENU_XY(12, 15*line_i+119));
		if(font_id == 2) font_render_text(bpk_f_sma3c, &font_props_small, line_text, MENU_XY(12, 15*line_i+119));
	}
}
