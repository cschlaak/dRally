#include "drally.h"
#include "drally_fonts.h"

void chatbox_render_minimized(void){

	int 	row_index, font_id;
	char * 	chat_line;

	row_index = -1;
	while(++row_index < 0x59){

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, row_index+380), VESA101_BACKGROUND+MENU_XY(0, row_index+380), MENU_W*1);
	}

	row_index = -1;
	while(++row_index < 6){

		font_id = dRChatbox_getFont(row_index+0x10);
		chat_line = dRChatbox_getLine(row_index+0x10);

		if(font_id == 0) font_render_text(bpk_f_sma3a, &font_props_small, chat_line, MENU_XY(12, 15*row_index+378));
		if(font_id == 1) font_render_text(bpk_f_sma3b, &font_props_small, chat_line, MENU_XY(12, 15*row_index+378));
		if(font_id == 2) font_render_text(bpk_f_sma3c, &font_props_small, chat_line, MENU_XY(12, 15*row_index+378));
	}
}
