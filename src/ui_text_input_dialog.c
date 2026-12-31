#include "drally.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"
#include "sfx.h"
#include "gamepad.h"

static char scancode_char_map[0x100];


__DWORD__ ui_text_input_dialog(__POINTER__ text_buffer, __DWORD__ panel_x, __DWORD__ panel_y, const __BYTE__ * char_allow_table, __DWORD__ max_length, __DWORD__ max_pixel_width, __DWORD__ allow_f1, __DWORD__ allow_escape, __DWORD__ portrait_mode){

	int 		n, i, j;
	__BYTE__ 	text[0x34];			// edited text
	__BYTE__ 	new_char[2];		// one typed character as a string
	__BYTE__ 	char_w;
	__DWORD__ 	box_x, box_y;		// portrait/color box origin
	__DWORD__ 	text_width, len, key, face, color, done;
	__POINTER__ 	dst;
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	int 			player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	box_x = 0x3f;
	box_y = 0x70;
	memset(scancode_char_map, 0, 0x100);
	scancode_char_map[0x20] = 'D';
	scancode_char_map[0x1e] = 'A';
	scancode_char_map[0x30] = 'B';
	scancode_char_map[0x21] = 'F';
	scancode_char_map[0x12] = 'E';
	scancode_char_map[0x2e] = 'C';
	scancode_char_map[0x22] = 'G';
	scancode_char_map[0x23] = 'H';
	scancode_char_map[0x26] = 'L';
	scancode_char_map[0x17] = 'I';
	scancode_char_map[0x24] = 'J';
	scancode_char_map[0x31] = 'N';
	scancode_char_map[0x32] = 'M';
	scancode_char_map[0x25] = 'K';
	scancode_char_map[0x18] = 'O';
	scancode_char_map[0x19] = 'P';
	scancode_char_map[0x14] = 'T';
	scancode_char_map[0x10] = 'Q';
	scancode_char_map[0x13] = 'R';
	scancode_char_map[0x2f] = 'V';
	scancode_char_map[0x16] = 'U';
	scancode_char_map[0x1f] = 'S';
	scancode_char_map[0x11] = 'W';
	scancode_char_map[0x2d] = 'X';
	scancode_char_map[0x03] = '2';
	scancode_char_map[0x15] = 'Y';
	scancode_char_map[0x2c] = 'Z';
	scancode_char_map[0x05] = '4';
	scancode_char_map[0x04] = '3';
	scancode_char_map[0x02] = '1';
	scancode_char_map[0x06] = '5';
	scancode_char_map[0x07] = '6';
	scancode_char_map[0x0b] = '0';
	scancode_char_map[0x08] = '7';
	scancode_char_map[0x09] = '8';
	scancode_char_map[0x0d] = '=';
	scancode_char_map[0x0c] = '-';
	scancode_char_map[0x0a] = '9';
	scancode_char_map[0x33] = ',';
	scancode_char_map[0x34] = '.';
	scancode_char_map[0x39] = ' ';
	scancode_char_map[0x35] = '/';
	new_char[1] = 0;
	font_render_text(bpk_f_big3b, &font_props_big, strcpy(text, text_buffer), MENU_XY(panel_x, panel_y));
	text_width = 0;
	len = 0;
	while(len < strlen(text)){

		text_width += font_props_big.props[text[len]-0x20];
		len++;
	}

	VESA101_PRESENTRECTANGLE(MENU_XY(panel_x, panel_y), VESA101_ACTIVESCREEN_PTR+MENU_XY(panel_x, panel_y), text_width, 0x20);
	color = 0x80;
	face = 0;
	done = 0;

	while(1){

		menu_cursor_preview_animate(panel_x, panel_y, text_width, portrait_mode, box_x, box_y);
		key = input_poll_key();

		switch(key){
		case DR_SCAN_ESCAPE:
			if(allow_escape != 0) return 0;
			break;
		case DR_SCAN_BACKSPACE:
			if(strlen(text) > 0){

				char_w = font_props_big.props[text[strlen(text)-1]-0x20];
				text_width -= char_w;

				n = -1;
				while(++n < 0x20) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(panel_x+text_width, n+panel_y), 0x0c4, char_w+0x14);

				VESA101_PRESENTRECTANGLE(MENU_XY(panel_x+text_width, panel_y), VESA101_ACTIVESCREEN_PTR+MENU_XY(panel_x+text_width, panel_y), char_w+0x14, 0x20);
				text[strlen(text)-1] = 0;
			}
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			// a gamepad cannot type: an empty name takes a default
			if((strlen(text) == 0)&&(char_allow_table == text_input_allowed_chars)&&gamepad_connected()) strcpy(text, "player");
			if(strlen(text) > 0) done = 0xffffffff;
			if(portrait_mode != 0) player_racer->face = face;
			if(portrait_mode != 0) player_racer->color = color;
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if((allow_f1 != 0)&&(MULTIPLAYER_ACTIVE != 0)) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_UP:
		case DR_SCAN_KP_8:
			if(portrait_mode != 0){

				dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);

				if((int)face <= 0){
				
					face = 0x13;
				}
				else {

					face--;
				}

				// face portrait
				dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+27, box_y+79);

				j = -1;
				while(++j < 0x40){

					i = -1;
					while(++i < 0x40) dst[MENU_XY(i, j)] = bpk_faces[face][0x40*j+i];
				}

				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+27, box_y+79), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+27, box_y+79), 0x40, 0x40);

				n = -1;
				while(++n < 5) menu_cursor_preview_animate(panel_x, panel_y, text_width, portrait_mode, box_x, box_y);

				// up arrow, highlighted
				dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+25, box_y+60);

				j = -1;
				while(++j < 0x10){

					i = -1;
					while(++i < 0x44) dst[MENU_XY(i, j)] = bpk_facearr1[0x880+0x44*j+i];
				}

				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+25, box_y+60), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+25, box_y+60), 0x44, 0x10);

				n = -1;
				while(++n < 5) menu_cursor_preview_animate(panel_x, panel_y, text_width, portrait_mode, box_x, box_y);

				// up arrow, normal
				j = -1;
				while(++j < 0x10){

					i = -1;
					while(++i < 0x44) dst[MENU_XY(i, j)] = bpk_facearr1[0x44*j+i];
				}

				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+25, box_y+60), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+25, box_y+60), 0x44, 0x10);
				key = 0;
				player_racer->face = face;
			}
			break;
		case DR_SCAN_LEFT:
		case DR_SCAN_KP_4:
		case DR_SCAN_RIGHT:
		case DR_SCAN_KP_6:
			if(portrait_mode != 0){

				if((key == DR_SCAN_LEFT)||(key == DR_SCAN_KP_4)){

					if((int)color > 0) color -= 2;
				}
				else {

					if((int)color < 0xfd) color += 2;
				}

				palette_gradient_apply(pal_copper[3*color], pal_copper[3*color+1], pal_copper[3*color+2]);

				n = -1;
				while(++n < 0x18) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+101, box_y+n+139), 0x0c4, 0x126);

				// color slider
				dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+107, box_y+143);

				j = -1;
				while(++j < 0x10){

					i = -1;
					while(++i < 0x126){

						if(bpk_slidcop2[0x126*j+i] != 0) dst[MENU_XY(i, j)] = bpk_slidcop2[0x126*j+i];
					}
				}

				// slider knob
				dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+color+121, box_y+139);

				j = -1;
				while(++j < 0x18){

					i = -1;
					while(++i < 0xa){

						if(bpk_slidcur3[0xa*j+i] != 0) dst[MENU_XY(i, j)] = bpk_slidcur3[0xa*j+i];
					}
				}

				key = 0;
				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+color+119, box_y+139), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+color+119, box_y+139), 0x0e, 0x18);
			}
			break;
		case DR_SCAN_DOWN:
		case DR_SCAN_KP_2:
			if(portrait_mode != 0){

				dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);

				if((int)face >= 0x13){

					face = 0;
				}
				else {

					face++;
				}

				// face portrait
				dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+27, box_y+79);

				j = -1;
				while(++j < 0x40){

					i = -1;
					while(++i < 0x40) dst[MENU_XY(i, j)] = bpk_faces[face][0x40*j+i];
				}

				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+27, box_y+79), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+27, box_y+79), 0x40, 0x40);

				n = -1;
				while(++n < 5) menu_cursor_preview_animate(panel_x, panel_y, text_width, portrait_mode, box_x, box_y);

				// down arrow, highlighted
				dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+25, box_y+146);

				j = -1;
				while(++j < 0x10){

					i = -1;
					while(++i < 0x44) dst[MENU_XY(i, j)] = bpk_facearr1[0xcc0+0x44*j+i];
				}

				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+25, box_y+146), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+25, box_y+146), 0x44, 0x10);

				n = -1;
				while(++n < 5) menu_cursor_preview_animate(panel_x, panel_y, text_width, portrait_mode, box_x, box_y);

				// down arrow, normal
				j = -1;
				while(++j < 0x10){

					i = -1;
					while(++i < 0x44) dst[MENU_XY(i, j)] = bpk_facearr1[0x440+0x44*j+i];
				}

				VESA101_PRESENTRECTANGLE(MENU_XY(box_x+25, box_y+146), VESA101_ACTIVESCREEN_PTR+MENU_XY(box_x+25, box_y+146), 0x44, 0x10);
				key = 0;
				player_racer->face = face;
			}
			break;
		default:
			if(char_allow_table[scancode_char_map[key]] == 1){

				if((strlen(text) < max_length)&&((int)text_width < (int)max_pixel_width)){
						
					new_char[0] = scancode_char_map[key];

					if((new_char[0] > 0x40)&&(new_char[0] < 0x5b)) new_char[0] += 0x20;	// to lower case

					strcat(text, new_char);

					n = -1;
					while(++n < 0x20) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(panel_x+text_width, n+panel_y), 0x0c4, 0x20);

					font_render_text(bpk_f_big3b, &font_props_big, new_char, MENU_XY(panel_x+text_width, panel_y));

					VESA101_PRESENTRECTANGLE(
						MENU_XY(panel_x+text_width, panel_y),
						VESA101_ACTIVESCREEN_PTR+MENU_XY(panel_x+text_width, panel_y),
						font_props_big.props[new_char[0]-0x20],
						0x20);

					text_width += font_props_big.props[new_char[0]-0x20];
				}
			}
			break;
		}

		if(done != 0) break;
	}
	
	if(key != 1) strcpy(text_buffer, text);

	return 1;
}
