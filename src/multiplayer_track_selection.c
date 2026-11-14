#include "drally.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "sfx.h"

static const __DWORD__ track_panel_positions[9] = {
    [0] = 0x24410,
    [1] = 0x244a0,
    [2] = 0x24530,
    [3] = 0x26c38,
    [4] = 0x26cc8,
    [5] = 0x26d58,
    [6] = 0x29460,
    [7] = 0x294f0,
    [8] = 0x29580
};


// SELECT TRACKS
void multiplayer_track_selection_setup(void){

	__DWORD__ 	track;
	__DWORD__ 	exit_code;
	__BYTE__ 	px;
	int 		i, j, n;

	
	track_selection_cursor = 0;
	memcpy(VESA101_DefaultScreenBufferA, VESA101_BACKGROUND, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	panel_background_with_bars_draw(0, 371, 639, 109);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
		font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
	}
#endif // DR_MULTIPLAYER

	chatbox_render_minimized();
	memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*267);
	panel_player_status_draw();

// MULTIPLAYER TRACK SELECTION
	j = -1;
	while(++j < 0x10){
	
		i = -1;
		while(++i < MENU_W){

			if((px = bpk_mseletx1[MENU_XY(i, j)]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i, j+84)] = px;
		}
	}

// SELECT CONTROL
	track = track_order[track_selection_cursor];

	j = -1;
	while(++j < 0x62){

		i = -1;
		while(++i < 0x80){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+32, j+120)] = bpk_trsnap_frames[track][0x80*j+i];
		}
	}

// CONTROL LEFT
	j = -1;
	while(++j < 0x54){

		i = -1;
		while(++i < 0x10){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+16, j+134)] = bpk_trarr1[0x10*j+i];
		}
	}

// CONTROL RIGHT
	j = -1;
	while(++j < 0x54){

		i = -1;
		while(++i < 0x10){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+160, j+134)] = bpk_trarr1[0x10*(84+j)+i];
		}
	}

	ui_copper_frame_draw(7, 0x6e, 0xb2, 0x75);
	track_selection_info_draw();

// DEFAULT SELECTION
	n = -1;
	while(++n < (int)num_selected_tracks){

		j = -1;
		while(++j < 0x62){

			i = -1;
			while(++i < 0x80){

				VESA101_ACTIVESCREEN_PTR[MENU_XY(track_panel_positions[n]+i, j)] = bpk_trsnap_frames[mp_track_list[n+1]][0x80*j+i];
			}
		}
	}

	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
	screen_transition_wide(0);
	VESA101_PRESENTSCREEN();

	exit_code = 0;
	while(1){

		frame_tasks_and_multiplayer_poll();

		switch(input_poll_key()){
		case DR_SCAN_ESCAPE:
			exit_code = -1;
			break;
		case DR_SCAN_KP_ENTER:
		case DR_SCAN_ENTER:
			dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);

			if(track_selection_cursor == 0x12){
					
				if((int)num_selected_tracks <= 0){

					dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
				}
				else {

					mp_track_list[num_selected_tracks+1] = 0;

					if((int)num_selected_tracks > 0) num_selected_tracks--;

					n = -1;
					while(++n < 135){

						memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, n+230), VESA101_BACKGROUND+MENU_XY(0, n+230), 515);
					}

					n = -1;
					while(++n < (int)num_selected_tracks){

						j = -1;
						while(++j < 0x62){

							i = -1;
							while(++i < 0x80){

								VESA101_ACTIVESCREEN_PTR[MENU_XY(track_panel_positions[n]+i, j)] = bpk_trsnap_frames[mp_track_list[n+1]][0x80*j+i];
							}
						}
					}
				}
			}

			if(track_selection_cursor == 0x13) exit_code = -1;

			if((int)track_selection_cursor < 0x12){
				
				if((int)num_selected_tracks >= 9){

					exit_code = -2;
				}
				else {

					j = -1;
					while(++j < 0x62){

						i = -1;
						while(++i < 0x80){

							VESA101_ACTIVESCREEN_PTR[MENU_XY(track_panel_positions[num_selected_tracks]+i, j)] = bpk_trsnap_frames[track_order[track_selection_cursor]][0x80*j+i];
						}
					}

					num_selected_tracks++;
					mp_track_list[num_selected_tracks] = track_order[track_selection_cursor];
				}
			}

			track_selection_info_draw();
			VESA101_PRESENTSCREEN();
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_KP_4:
		case DR_SCAN_LEFT:
			if((int)track_selection_cursor <= 0){

				track_selection_cursor = 0x13;
			}
			else {

				track_selection_cursor--;
			}

			dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(i+16, j+134)] = bpk_trarr1[0x10*(168+j)+i];
				}
			}

			if(track_selection_cursor == 0x12){

				j = -1;
				while(++j < 0x62){

					i = -1;
					while(++i < 0x80){

						VESA101_ACTIVESCREEN_PTR[MENU_XY(i+32, j+120)] = bpk_trsnap_ptr1[0x80*j+i];
					}
				}
			}

			if(track_selection_cursor == 0x13){

				j = -1;
				while(++j < 0x62){

					i = -1;
					while(++i < 0x80){

						VESA101_ACTIVESCREEN_PTR[MENU_XY(i+32, j+120)] = bpk_trsnap_ptr2[0x80*j+i];
					}
				}
			}

			if((int)track_selection_cursor < 0x12){

				j = -1;
				while(++j < 0x62){

					i = -1;
					while(++i < 0x80){

						VESA101_ACTIVESCREEN_PTR[MENU_XY(i+32, j+120)] = bpk_trsnap_frames[track_order[track_selection_cursor]][0x80*j+i];
					}
				}
			}

			track_selection_info_draw();
			VESA101_PRESENTSCREEN();

			n = -1;
			while(++n < 8) frame_tasks_and_multiplayer_poll();

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(i+16, j+134)] = bpk_trarr1[0x10*j+i];
				}
			}

			VESA101_PRESENTSCREEN();
			break;
		case DR_SCAN_KP_6:
		case DR_SCAN_RIGHT:
			if((int)track_selection_cursor >= 0x13){

				track_selection_cursor = 0;
			}
			else {
			
				track_selection_cursor++;
			}

			dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(i+160, j+134)] = bpk_trarr1[0x10*(252+j)+i];
				}
			}

			if(track_selection_cursor == 0x12){

				j = -1;
				while(++j < 0x62){

					i = -1;
					while(++i < 0x80){

						VESA101_ACTIVESCREEN_PTR[MENU_XY(i+32, j+120)] = bpk_trsnap_ptr1[0x80*j+i];
					}
				}
			}

			if(track_selection_cursor == 0x13){

				j = -1;
				while(++j < 0x62){

					i = -1;
					while(++i < 0x80){

						VESA101_ACTIVESCREEN_PTR[MENU_XY(i+32, j+120)] = bpk_trsnap_ptr2[0x80*j+i];
					}
				}
			}

			if((int)track_selection_cursor < 0x12){

				j = -1;
				while(++j < 0x62){

					i = -1;
					while(++i < 0x80){

						D(VESA101_ACTIVESCREEN_PTR+MENU_XY(i+32, j+120)) = D(bpk_trsnap_frames[track_order[track_selection_cursor]]+0x80*j+i);
					}
				}
			}

			track_selection_info_draw();
			VESA101_PRESENTSCREEN();

			n = -1;
			while(++n < 8) frame_tasks_and_multiplayer_poll();

			j = -1;
			while(++j < 0x54){

				i = -1;
				while(++i < 0x10){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(i+160, j+134)] = bpk_trarr1[0x10*(84+j)+i];
				}
			}

			VESA101_PRESENTSCREEN();
			break;
		default:
			break;
		}

		if(exit_code != 0) break;
	}

	if(num_selected_tracks == 0){
		
		num_selected_tracks = 1;
		mp_track_list[1] = 0;
	}

	memcpy(VESA101_DefaultScreenBufferA, VESA101_BACKGROUND, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	panel_background_with_bars_draw(0, 371, 639, 109);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
		font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
	}
#endif // DR_MULTIPLAYER

	chatbox_render_minimized();
}
