#include "drally.h"
#include "watcom106.h"
#include "drally_structs_fixed.h"
#include "drally_keyboard.h"
#include "sfx.h"
#include "drally_fonts.h"


// HALL OF FAME
void menu_hall_of_fame_show(void){

	char 		text[0x40];
	__BYTE__ 	px, key;
	int 		i, j, n, track_idx, done;
	__DWORD__ 	text_off;


	memcpy(VESA101_DefaultScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 105), VESA101_BACKGROUND+MENU_XY(0, 105), MENU_W*262);

	j = -1;
	while(++j < 0x36){

		i = -1;
		while(++i < MENU_W){

			if((px = bpk_fametxt[MENU_XY(i, j)]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i, j+84)] = px;
		}
	}

	
	n = -1;
	while(++n < 0xa){

		itoa_watcom106(n+1, text, 0xa);
		strcat(text, ".");
		text_off = MENU_W*(0x16*n+0x90);
		text_off += (n != 9) ? 0x24 : 0x1c;
		font_render_text(bpk_f_med1a, &font_props_medium, text, text_off);
		strcpy(text, hall_of_fame[n].name);
		strupr_watcom106(text);
		font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(137, 22*n+144));
		itoa_watcom106(hall_of_fame[n].races, text, 0xa);

		if(((int)hall_of_fame[n].races >= 0)&&((int)hall_of_fame[n].races < 0xa)){
		
			font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(344, 0x16*n+144));
		}

		if(((int)hall_of_fame[n].races >= 0xa)&&((int)hall_of_fame[n].races < 0x64)){
		
			font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(336, 22*n+144));
		}

		if((int)hall_of_fame[n].races >= 0x64){
				
			font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(328, 22*n+144));
		}

		strcpy(text, difficulty_names[hall_of_fame[n].difficulty]);
		font_render_text(bpk_f_med1a, &font_props_medium, strupr_watcom106(text), MENU_XY(429, 22*n+144));
	}

	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
	screen_transition_narrow(-1);
	sound_pos_cache = dRally_Sound_getPosition()&0xff00;
	dRally_Sound_setPosition(0x5100);
	dRally_Sound_setMasterVolume(0x10000);
	input_poll_key();
	input_poll_char();

	while(1){

		frame_tasks_and_multiplayer_poll();
		key = input_poll_key();
		
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE != 0){

			// F1: multiplayer chat (the decompiled original tested a byte that was
			// never written here, so F1 didn't reliably open the chat)
			if(key == 0x3b){

				chatbox_window_refresh();
				key = 0;
			}
		}
#endif // DR_MULTIPLAYER

		if(key != 0) break;
	}

	input_poll_key();
	input_poll_char();
	memcpy(VESA101_DefaultScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);

	j = -1;
	while(++j < 0x10){

		i = -1;
		while(++i < MENU_W){

			if((px = bpk_recotxt[MENU_XY(i, j)]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i, j+92)] = px;
		}
	}

	records_screen_draw_page(track_order[0]);

	j = -1;
	while(++j < 0x62){

		i = -1;
		while(++i < 0x80){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+40, j+214)] = bpk_trsnap_frames[track_order[0]][0x80*j+i];
		}
	}

	j = -1;
	while(++j < 0x54){

		i = -1;
		while(++i < 0x10){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+24, j+228)] = bpk_trarr1[0x10*j+i];
		}
	}

	j = -1;
	while(++j < 0x54){

		i = -1;
		while(++i < 0x10){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+168, j+228)] = bpk_trarr1[0x540+0x10*j+i];
		}
	}

	ui_copper_frame_draw(0xf, 0xcc, 0xb2, 0x75);
	screen_transition_reset_and_present(1);

	track_idx = 0;
	done = 0;
	while(1){

		frame_tasks_and_multiplayer_poll();
		key = input_poll_key();

		switch(key){
		case DR_SCAN_ESCAPE:
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			done = -1;
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
					if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;		
		case DR_SCAN_KP_4:
		case DR_SCAN_LEFT:
			if(track_idx <= 0){

				track_idx = 0x11;
			}
			else {

				track_idx--;
			}

			dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
			
			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+24, j+228)] = bpk_trarr1[0xa80+0x10*j+i];
			}

			j = -1;
			while(++j < 0x62){

				i = -1;
				while(++i < 0x80) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+40, j+214)] = bpk_trsnap_frames[track_order[track_idx]][0x80*j+i];
			}

			records_screen_draw_page(track_order[track_idx]);
			VESA101_PRESENTSCREEN();

			n = -1;
			while(++n < 8) frame_tasks_and_multiplayer_poll();

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+24, j+228)] = bpk_trarr1[0x10*j+i];
			}

			VESA101_PRESENTSCREEN();
			break;
		case DR_SCAN_KP_6:
		case DR_SCAN_RIGHT:
			if(track_idx >= 0x11){

				track_idx = 0;
			}
			else {
			
				track_idx++;
			}

			dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+168, j+228)] = bpk_trarr1[0xfc0+0x10*j+i];
			}

			j = -1;
			while(++j < 0x62){

				i = -1;
				while(++i < 0x80) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+40, j+214)] = bpk_trsnap_frames[track_order[track_idx]][0x80*j+i];
			}

			records_screen_draw_page(track_order[track_idx]);
			VESA101_PRESENTSCREEN();

			n = -1;
			while(++n < 8) frame_tasks_and_multiplayer_poll();

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+168, j+228)] = bpk_trarr1[0x540+0x10*j+i];
			}

			VESA101_PRESENTSCREEN();
			break;
		default:
			break;
		}

		if(done != 0) break;
	}

	memcpy(VESA101_DefaultScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
}
