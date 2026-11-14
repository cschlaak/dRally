#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "drmemory.h"


__DWORD__ multiplayer_connection_setup(void){

	__BYTE__ 	incomingChatLine[0x68];
	char 		joinMessage[0x96];
	int 		pollAttempt;
	racer_t * 	racers;
	racer_t * 	player_racer;
	int 		player_idx;


	if(CONNECTION_TYPE == 2){

#if defined(DR_MULTIPLAYER)
		if(multiplayer_net_connect() == 0){

			memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 105), VESA101_BACKGROUND+MENU_XY(0, 105), MENU_W*262);
			menu_box_draw(0, 0);
			menu_box_draw(2, 0);
			ui_dialog_frame_draw(0x1c, 0xc6, 0x253, 0x56, 1);
			font_print_at_xy(FONT_BIG3A, "Could not connect to the relay!", 37, 208);
			font_print_at_xy(FONT_BIG3A, "Press any key to continue.", 97, 240);
			VESA101_PRESENTSCREEN();
			
			input_poll_key();
			input_poll_char();
			while(input_poll_key() == 0);
			input_poll_key();
			input_poll_char();

			return 0;
		}

		racers = racers_table;
		player_idx = player_racer_idx;
		player_racer = &racers[player_idx];

		if(multiplayer_net_init() == 0) multiplayer_error_exit();

		MULTIPLAYER_ACTIVE = 1;

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 105), VESA101_BACKGROUND+MENU_XY(0, 105), MENU_W*262);
		menu_box_draw(0, 0);
		menu_box_draw(2, 0);
		ui_dialog_frame_draw(0x4b, 0xc6, 0x1ae, 0x38, 1);
		font_print_at_xy(FONT_BIG3A, "Connection established!", 86, 208);
		VESA101_PRESENTSCREEN();
		dRChatbox_push("", 0);
		dRChatbox_push("-- Connecting to Death Rally multiplayer.", 0);

		mp_recv_buf = allocateMemory(0x64);

		if(CONNECTION_TYPE == 2) netpage_packet_write(mp_recv_buf, 0, 7);

		// Drain queued chat lines while the connection settles.
		pollAttempt = -1;
		while(++pollAttempt < 0x1e){

			timing_wait_one_frame();
			multiplayer_net_receive();

			if(netpage_packet_read(mp_recv_buf, 8) != 0){

				memcpy(incomingChatLine, mp_recv_buf, 0x64);
				dRChatbox_push((char *)incomingChatLine, 0);
			}
		}

		dRMemory_free(mp_recv_buf);
		dRChatbox_push(strcat(strcat(strcpy(joinMessage, "-- "), player_racer->name), " has joined to Death Rally."), 0);
		netpage_packet_write(joinMessage, (__BYTE__)(strlen(joinMessage)+1), 6);
		chatbox_render_minimized();
		VESA101_PRESENTBOTTOMSCREEN();
		menu_row_enabled[0][0] = 0;
		menu_boxes[2].row_i = 0;
		menu_row_enabled[2][0] = 1;	// Initialize A New Game
		menu_row_enabled[2][1] = 1;	// Join An Existing Game

		panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
		font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
		font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
		chatbox_render_minimized();
		VESA101_PRESENTSCREEN();
		input_poll_char();
		input_poll_key();
#endif // DR_MULTIPLAYER

		return 1;
	}

	return 0;
}
