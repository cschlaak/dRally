#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"

// Restore 16 rows of the input line from the background, starting x_ofs
// pixels into it.
static void chat_input_restore(__DWORD__ x_ofs, __DWORD__ width){

	__DWORD__ 	row_ofs;

	row_ofs = 0x46500;
	while(1){

		memcpy(VESA101_ACTIVESCREEN_PTR+row_ofs+0xc+x_ofs, VESA101_BACKGROUND+row_ofs+0xc+x_ofs, width);
		row_ofs += MENU_W;
		if(row_ofs == 0x48d00) break;
	}
}

static __DWORD__ chat_char_width(__BYTE__ c){

	return font_props_small.props[c-0x20];
}

void chatbox_window_refresh(void){

	char 		input[0x98];		// line being typed
	char 		spill[0x98];		// wrapped-off text / scratch
	char 		typed[2];			// last typed char as a string
	__DWORD__ 	cursor_x;			// pixel width of input
	__DWORD__ 	blink, done, saved_new_message, n_char, len;
	char 		buffer[0x96];
	int 		n, font;
	char * 		line;
	racer_t *	racer_list;
	racer_t *	player_racer;
	int 		player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	typed[1] = 0;
	ChatMaximized = 1;
	saved_new_message = !(chat_new_message_flag == 0);
	chat_new_message_flag = 0;
	memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*386);
	panel_background_with_bars_draw(0, 0x6f, 0x27f, 0x171);
	font_render_text(bpk_f_sma3b, &font_props_small, "press   to minimize chat window", MENU_XY(35, 106));
	font_render_text(bpk_f_sma3a, &font_props_small, "F1", MENU_XY(89, 106));

	n = -1;
	while(++n < 0x16){

		font = dRChatbox_getFont(n);
		line = dRChatbox_getLine(n);

		if(font == 0) font_render_text(bpk_f_sma3a, &font_props_small, line, MENU_XY(12, 15*n+119));
		if(font == 1) font_render_text(bpk_f_sma3b, &font_props_small, line, MENU_XY(12, 15*n+119));
		if(font == 2) font_render_text(bpk_f_sma3c, &font_props_small, line, MENU_XY(12, 15*n+119));
	}

	VESA101_PRESENTSCREEN();
	cursor_x = 0;
	input[0] = 0;
	done = 0;
	blink = 0;

	while(1){

		frame_tasks_and_multiplayer_poll();
		blink++;

		if((int)blink <= 0xa){

			font_render_text(bpk_f_sma3c, &font_props_small, "\x7f", MENU_XY(cursor_x+12, 450));
		}
		else {

			chat_input_restore(cursor_x, 0x10);
		}

		if((int)blink > 0x14) blink = 0;

		VESA101_PRESENTRECTANGLE(MENU_XY(cursor_x+12, 450), VESA101_ACTIVESCREEN_PTR+MENU_XY(12, 450)+cursor_x, font_props_small.props[0x5f], 0xf);
		typed[0] = input_poll_char();

		switch((__BYTE__)typed[0]){
		case 8:		// backspace
			if(strlen(input) > 0){

				cursor_x -= chat_char_width(input[strlen(input)-1]);
				chat_input_restore(cursor_x, 0x20);
				VESA101_PRESENTRECTANGLE(MENU_XY(cursor_x+12, 450), VESA101_ACTIVESCREEN_PTR+MENU_XY(12, 450)+cursor_x, 0x20, 0x10);
				input[strlen(input)-1] = 0;
			}
			break;
		case 0xd:	// enter
			if(strlen(input) > 0){

				cursor_x = 0;
				chat_input_restore(0, 0x262);

				if(strcmp(input, "/memavail") == 0){

					itoa_watcom106(DPMI_GET_FREE_MEMORY_INFORMATION(), spill, 0xa);
					strcpy(buffer, "-- Memory available: ");
					strcat(buffer, spill);
					dRChatbox_push(buffer, 0);
				}
				else {

					strcpy(buffer, "<");
					strcat(buffer, player_racer->name);
					strcat(buffer, "> ");
					strcat(buffer, input);
					dRChatbox_push(buffer, 2);
					netpage_packet_write(buffer, (__BYTE__)(strlen(buffer)+1), 1);
				}

				chatbox_lines_redraw();
				strcpy(input, "");
				VESA101_PRESENTSCREEN();
			}
			break;
		case 0x1b:	// escape
			done = -1;
			break;
		default:
			if((int)cursor_x >= (int)(0x243-player_name_pixel_width)){

				// line full: send it up to the last space and carry the
				// rest over (the typed char, even a 0, is appended to it)
				cursor_x = (__DWORD__)strlen(input);
				n_char = (__DWORD__)strlen(input);

				if((int)n_char >= 0){

					while(1){

						if(input[n_char] != 0x20){

							n_char--;
							if((int)n_char < 0) break;
						}
						else {

							cursor_x = n_char;
							break;
						}
					}
				}

				strcpy(spill, input);
				input[cursor_x] = 0;
				chat_input_restore(0, 0x262);

				strcpy(buffer, "<");
				strcat(buffer, player_racer->name);
				strcat(buffer, "> ");
				strcat(buffer, input);
				dRChatbox_push(buffer, 2);
				netpage_packet_write(buffer, (__BYTE__)(strlen(buffer)+1), 1);
				chatbox_lines_redraw();
				strcpy(input, "");

				if(cursor_x != strlen(spill)) strcpy(input, spill+cursor_x+1);

				strcat(input, typed);
				font_render_text(bpk_f_sma3c, &font_props_small, input, MENU_XY(12, 450));

				cursor_x = 0;
				len = 0;
				if(len < strlen(input)){

					while(1){

						cursor_x += chat_char_width(input[len]);
						len++;
						if(len >= strlen(input)) break;
					}
				}

				VESA101_PRESENTSCREEN();
			}
			else {

				if(((__BYTE__)typed[0] >= 0x20)&&((__BYTE__)typed[0] <= 0x7e)){

					strcat(input, typed);
					chat_input_restore(cursor_x, 0x10);
					font_render_text(bpk_f_sma3c, &font_props_small, typed, MENU_XY(cursor_x+12, 450));
					VESA101_PRESENTRECTANGLE(MENU_XY(cursor_x+12, 450), VESA101_ACTIVESCREEN_PTR+MENU_XY(12, 450)+cursor_x, chat_char_width(typed[0]), 0xf);
					cursor_x += chat_char_width(typed[0]);
				}
			}
			break;
		}

		if(input_poll_key() == DR_SCAN_F1) done = -1;

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE != 0){

			if(multiplayer_in_game != 0) done = -1;
		}
#endif // DR_MULTIPLAYER

		if(done != 0) break;
	}

	ChatMaximized = 0;
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_ScreenBufferA, MENU_W*MENU_H);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		if(multiplayer_in_game == 0){

			chatbox_render_minimized();
			VESA101_PRESENTSCREEN();
		}
	}
#endif // DR_MULTIPLAYER

	chat_new_message_flag = saved_new_message;
}
