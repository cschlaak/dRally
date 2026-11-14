#include "drally.h"
#include "drmemory.h"
#include "bpk.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"
#include "sfx.h"
#include "watcom106.h"


enum e_difficulty {
    SPEED_MAKES_ME_DIZZY,
    I_LIVE_TO_RIDE,
    PETROL_IN_MY_VEINS
};


__DWORD__ player_profile_setup_dialog_run(__DWORD__ show_confirmation){

	__DWORD__ 		name_len;
	__DWORD__ 		dlg_x, dlg_y, licence_rows, selected_difficulty;
	char 			saved_name[0xc], price_text[0xc], price_digits[0xc];
	__BYTE__ 		result, key, changed;
	__BYTE__ 		px;
	int 			i, j, n;
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	int 			player_idx;
	const cardata_t * 	cdp;
	__POINTER__ encoded;
	size_t encoded_size;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	cdp = car_data_table;

	dlg_y = 0x70;
	encoded = bpa_read_entry_alloc("MENU.BPA", "licence3.bpk", &encoded_size);
	bpk_decode2_safe(bpk_entry_temp_buf, 0x54b57 /* sizeof(bpk_entry_temp_buf) */, encoded, encoded_size);
	dRMemory_free(encoded);
	result = 1;
	car_anim_frame = 0;
	player_racer->color = 0;
	panel_background_with_bars_draw(0, 371, 639, 109);
	chatbox_render_minimized();
	palette_gradient_apply(pal_copper[0x180], pal_copper[0x181], pal_copper[0x182]);

	dlg_x = 0x3f;
	licence_rows = (show_confirmation == 0)?178:249;

	j = -1;
	while(++j < (int)licence_rows){

		i = -1;
		while(++i < 0x212){

			if((px = bpk_entry_temp_buf[0x212*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+63, j+112)] = px;
		}
	}

	j = -1;
	while(++j < 0x66){

		i = -1;
		while(++i < 0x44){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+25, dlg_y+j+60)] = bpk_facesel1[0x44*j+i];
		}
	}

	j = -1;
	while(++j < 0x40){

		i = -1;
		while(++i < 0x40){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+27, dlg_y+j+79)] = bpk_faces[0][0x40*j+i];
		}
	}

	if(show_confirmation != 0){
			
		font_print_at_xy(FONT_BIG3B, "yes", dlg_x+0xa0,  dlg_y+0xcc);
		font_print_at_xy(FONT_BIG3B, "no",  dlg_x+0x14a, dlg_y+0xcc);

		j = -1;
		while(++j < 0x45){

			i = j%2;
			while(i < 0x212){

				VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i, dlg_y+j+179)] = 0xc4;
				i += 2;
			}
		}
	}

	j = -1;
	while(++j < 0x60){

		i = -1;
		while(++i < 0x60){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+416, dlg_y+j+64)] = bpk_carbas2[0x60*j+i];
		}
	}

	j = -1;
	while(++j < 0x10){

		i = -1;
		while(++i < 0x60){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+416, dlg_y+j+64)] = bpk_carname[0x600*player_racer->car+0x60*j+i];
		}
	}

	itoa_watcom106(cdp[player_racer->car].price, price_digits, 0xa);
	strcat(strcpy(price_text, "$"), price_digits);
	font_render_solid(price_text, MENU_XY(font_text_width_solid(price_text)+dlg_x+416, dlg_y+146));
	frame96_blit(dlg_x+0x1a0, dlg_y+0x50, car_anim_frame, bpk_car_frames[player_racer->car]);
	VESA101_PRESENTRECTANGLE(MENU_XY(dlg_x+416, dlg_y+80), VESA101_ACTIVESCREEN_PTR+MENU_XY(dlg_x+416, dlg_y+80), 0x60, 0x40);
	car_anim_frame++;

	if((int)car_anim_frame > 0x3f) car_anim_frame = 0;

	j = -1;
	while(++j < 0x10){

		i = -1;
		while(++i < 0x126){

			if((px = bpk_slidcop2[0x126*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+107, dlg_y+j+143)] = px;
		}
	}

	j = -1;
	while(++j < 0x18){

		i = -1;
		while(++i < 0xa){

			if((px = bpk_slidcur3[0xa*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+249, dlg_y+j+139)] = px;
		}
	}

	VESA101_PRESENTSCREEN();
	input_poll_key();
	input_poll_char();
	strcpy(saved_name, player_racer->name);
	strcpy(player_racer->name, "");

	if(ui_text_input_dialog(player_racer->name, dlg_x+0x6e, dlg_y+0x60, text_input_allowed_chars, 0xa, 0x12c, 0, 1, 1) == 0){

		dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
		strcpy(player_racer->name, saved_name);
		result = 0;
	}
	else {

		dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);

		if(player_racer->face == 2) dRally_Sound_pushEffect(5, SFX_LETS_ROCK, 0, sfx_volume, 0x24000, 0x8000);

		if(show_confirmation != 0){

			j = -1;
			while(++j < 0xf9){

				i = -1;
				while(++i < 0x212){

					if((px = bpk_entry_temp_buf[0x212*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i, dlg_y+j)] = px;
				}
			}

			font_print_at_xy(FONT_BIG3A, player_racer->name, dlg_x+0x6e, dlg_y+0x60);

			j = -1;
			while(++j < 0x66){

				i = -1;
				while(++i < 0x44){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+25, dlg_y+j+60)] = bpk_facesel1[0x44*j+i];
				}
			}

			j = -1;
			while(++j < 0x40){

				i = -1;
				while(++i < 0x40){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+27, dlg_y+j+79)] = bpk_faces[player_racer->face][0x40*j+i];
				}
			}

			j = -1;
			while(++j < 0x60){

				i = -1;
				while(++i < 0x60){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+416, dlg_y+j+64)] = bpk_carbas2[0x60*j+i];
				}
			}

			j = -1;
			while(++j < 0x10){

				i = -1;
				while(++i < 0x60){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+416, dlg_y+j+64)] = bpk_carname[0x600*player_racer->car+0x60*j+i];
				}
			}

			itoa_watcom106(cdp[player_racer->car].price, price_digits, 0xa);
			strcat(strcpy(price_text, "$"), price_digits);
			font_render_solid(price_text, MENU_XY(font_text_width_solid(price_text)+dlg_x+416, dlg_y+146));
			frame96_blit(dlg_x+0x1a0, dlg_y+0x50, car_anim_frame, bpk_car_frames[player_racer->car]);
			VESA101_PRESENTRECTANGLE(MENU_XY(dlg_x+416, dlg_y+80), VESA101_ACTIVESCREEN_PTR+MENU_XY(dlg_x+416, dlg_y+80), 0x60, 0x40);
			car_anim_frame++;
			
			if((int)car_anim_frame > 0x3f) car_anim_frame = 0;

			j = -1;
			while(++j < 0x10){

				i = -1;
				while(++i < 0x126){

					if((px = bpk_slidcop2[0x126*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i+107, dlg_y+j+143)] = px;
				}
			}

			j = -1;
			while(++j < 0x18){

				i = -1;
				while(++i < 0xa){

					if((px = bpk_slidcur3[0xa*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+player_racer->color+i+121, dlg_y+j+139)] = px;
				}
			}

			j = -1;
			while(++j < 0xb2){

				i = j%2;
				while(i < 0x212){

					VESA101_ACTIVESCREEN_PTR[MENU_XY(dlg_x+i, dlg_y+j)] = 0xc4;
					i += 2;
				}
			}

			UseWeapons = 1;
			if((menu_yes_no_prompt_run(dlg_x+0x82, dlg_y+0xd3, 1, (int *)&UseWeapons)&0xff) != 0){

				dlg_x += 0x1e;
				dlg_y += 0x1e;
				memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);
				menu_box_draw(0, 0);
				ui_dialog_frame_draw(dlg_x, dlg_y, 0x1b8, 0x0ba, 1);
				font_print_at_xy(FONT_BIG3A, "Select difficulty:", dlg_x+0x50, dlg_y+0x12);
				cursor_animate_present(dlg_x+0x16, dlg_y+0x4f+0x1c*difficulty);

				selected_difficulty = difficulty;

				font_print_at_xy((selected_difficulty != 0)?FONT_BIG3B:FONT_BIG3A, "speed makes me dizzy", dlg_x+0x2e, dlg_y+0x4a);
				font_print_at_xy((selected_difficulty != 1)?FONT_BIG3B:FONT_BIG3A, "i live to ride",       dlg_x+0x2e, dlg_y+0x66);
				font_print_at_xy((selected_difficulty != 2)?FONT_BIG3B:FONT_BIG3A, "petrol in my veins",   dlg_x+0x2e, dlg_y+0x82);

				VESA101_PRESENTSCREEN();

				while(1){

					key = input_poll_key();
					frame_tasks_and_multiplayer_poll();
					frame_tasks_and_multiplayer_poll();
					cursor_animate_present(dlg_x+0x16, 0x1c*selected_difficulty+dlg_y+0x4f);
					changed = 0;

					if(((int)selected_difficulty > 0)&&((key == DR_SCAN_UP)||(key == DR_SCAN_KP_8))){

						changed = 1;
						selected_difficulty--;
					}

					if(((int)selected_difficulty < 2)&&((key == DR_SCAN_DOWN)||(key == DR_SCAN_KP_2))){

						changed = 1;
						selected_difficulty++;
					}

					if(changed != 0){

						n = -1;
						while(++n < 84) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(dlg_x+22, n+dlg_y+74), 0xc4, 0x163);

						font_print_at_xy((selected_difficulty != 0)?FONT_BIG3B:FONT_BIG3A, "speed makes me dizzy", dlg_x+0x2e, dlg_y+0x4a);
						font_print_at_xy((selected_difficulty != 1)?FONT_BIG3B:FONT_BIG3A, "i live to ride",       dlg_x+0x2e, dlg_y+0x66);
						font_print_at_xy((selected_difficulty != 2)?FONT_BIG3B:FONT_BIG3A, "petrol in my veins",   dlg_x+0x2e, dlg_y+0x82);

						VESA101_PRESENTRECTANGLE(MENU_XY(dlg_x+22, dlg_y+74), VESA101_ACTIVESCREEN_PTR+MENU_XY(dlg_x+22, dlg_y+74), 0x190, 0x54);
						dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
					}

					if((key == DR_SCAN_ENTER)||(key == DR_SCAN_KP_ENTER)||(key == DR_SCAN_SPACE)){

						difficulty = selected_difficulty;

						switch(difficulty&3){
						case SPEED_MAKES_ME_DIZZY:
							dRally_Sound_pushEffect(5, SFX_SPEED_MAKES_ME_DIZZY, 0, sfx_volume, 0x24000, 0x8000);
							break;
						case I_LIVE_TO_RIDE:
							dRally_Sound_pushEffect(5, SFX_I_LIVE_TO_RIDE, 0, sfx_volume, 0x24000, 0x8000);
							break;
						case PETROL_IN_MY_VEINS:
							dRally_Sound_pushEffect(5, SFX_PETROL_IN_MY_VEINS, 0, sfx_volume, 0x24000, 0x8000);
							break;
						default:
							break;
						}
					}

					if(key == DR_SCAN_ESCAPE){

						result = 0;
						dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
					}

					if((key == DR_SCAN_ENTER)||(key == DR_SCAN_KP_ENTER)||(key == DR_SCAN_ESCAPE)) break;
				}
			}
			else {

				dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
				result = 0;
			}
		}

		strlwr_watcom106(player_racer->name);
		if((player_racer->name[0] > 0x60)&&(player_racer->name[0] < 0x7b)) player_racer->name[0] -= 0x20;

		player_name_pixel_width = 0;
		name_len = (__DWORD__)strlen(player_racer->name);

		n = -1;
		while(++n < (int)name_len) player_name_pixel_width += font_props_small.props[player_racer->name[n]-0x20];

		palette_gradient_apply(
			pal_copper[3*player_racer->color+0],
			pal_copper[3*player_racer->color+1],
			pal_copper[3*player_racer->color+2]);
	}

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
		font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
	}
#endif // DR_MULTIPLAYER

	chatbox_render_minimized();
	VESA101_PRESENTSCREEN();
	car_anim_frame = 0;

	return result;
}
