#include "drally.h"
#include "drally_fonts.h"



void message_box_wait_for_key(const char * message){

	int 	x, y;

	ui_dialog_frame_draw(0x6e, 0xd2, 0x1ac, 0x5a, 1);
	x = 0x24044-font_text_half_width_ui(message);
	y = x/MENU_W;
	x = x%MENU_W;
	font_print_at_xy(FONT_BIG3A, message, x, y);
	font_print_at_xy(FONT_SMA3A, "Press any key to continue.", 208, 271);
	VESA101_PRESENTSCREEN();
	input_poll_key();
	input_poll_char();
	
	while(1){

		if(input_poll_key()) break;
		frame_tasks_and_multiplayer_poll();
	}

	kmap[0x3c] = 0;
	kmap[0x3d] = 0;
	input_poll_key();
	input_poll_char();
}
