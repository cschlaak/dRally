#include "drally.h"
#include "watcom106.h"
#include "drally_keyboard.h"
#include "sfx.h"
#include "drally_fonts.h"


static int volume_level_from_mix_value(int mix_value){

	if(mix_value < 0) mix_value += 0x1ff;

	return mix_value>>9;
}

static int volume_slider_adjust(const char * label, int volume_level, void (*apply_volume)(__DWORD__)){

	int 		i, j;
	__BYTE__ 	px, scankey;
	int 		text_width;
	char 		percent_text[0xc];

	menu_box_draw(3, 0);
	ui_dialog_frame_draw(0xd6, 0xda, 0x14a, 0x46, 1);
	font_render_text(bpk_f_sma3a, &font_props_small, label, MENU_XY(224, 226));

	j = -1;
	while(++j < 0x18){

		i = -1;
		while(++i < 0xac){

			if((px = bpk_slidmus2[0xac*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+314, j+250)] = px;
		}
	}

	VESA101_PRESENTSCREEN();

	scankey = 0;
	while(1){

		if((scankey == DR_SCAN_KP_ENTER)||(scankey == DR_SCAN_ESCAPE)||(multiplayer_in_game != 0)) break;
		scankey = input_poll_key();
		
		if((scankey == DR_SCAN_LEFT)&&(volume_level > 0)) volume_level -= 2;
		if((scankey == DR_SCAN_KP_4)&&(volume_level > 0)) volume_level -= 2;
		if((scankey == DR_SCAN_RIGHT)&&(volume_level < 128)) volume_level += 2;
		if((scankey == DR_SCAN_KP_6)&&(volume_level < 128)) volume_level += 2;

#if defined(DR_MULTIPLAYER)
		if((scankey == DR_SCAN_F1)&&(MULTIPLAYER_ACTIVE != 0)) chatbox_window_refresh();
#endif // DR_MULTIPLAYER

		j = -1;
		while(++j < 30) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(220, j+246), 0xc4, 275);

		j = -1;
		while(++j < 24){

			i = -1;
			while(++i < 172){

				if((px = bpk_slidmus2[172*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+314, j+250)] = px;
			}
		}

		j = -1;
		while(++j < 24){

			i = -1;
			while(++i < 10){

				if((px = bpk_volcur2[10*j+i]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(volume_level+i+329, j+250)] = px;
			}
		}

		VESA101_PRESENTRECTANGLE(MENU_XY(volume_level+327, 250), VESA101_ACTIVESCREEN_PTR+volume_level+160327, 14, 24);
		text_width = font_text_width_ui(strcat(itoa_watcom106(100*volume_level/128, percent_text, 10), "%"));
		font_render_text(bpk_f_big3a, &font_props_big, percent_text, MENU_XY(309-text_width, 245));
		VESA101_PRESENTRECTANGLE(MENU_XY(224, 245), VESA101_ACTIVESCREEN_PTR+MENU_XY(224, 245), 120, 32);
		apply_volume(0x200*volume_level);
		frame_tasks_and_multiplayer_poll();
	
		if(scankey == DR_SCAN_ENTER) break;
	}

	return volume_level;
}

// CONFIGURE
void menu_configure_show(void){

	int		opt, msx_vol, sfx_vol;


	msx_vol = volume_level_from_mix_value(msx_volume);
	sfx_vol = volume_level_from_mix_value(sfx_volume);

	while(1){

		if(multiplayer_in_game != 0) break;

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);
		menu_box_draw(0, 0);
		menu_box_draw(3, 1);
		VESA101_PRESENTSCREEN();

		switch((opt = menu_selection_loop_run(3))){
		case 0: // MUSIC VOLUME
			msx_volume = 0x200*(msx_vol = volume_slider_adjust("Adjust music volume:", msx_vol, &dRally_Sound_setMusicVolume));
			dRally_Sound_pushEffect(1, SFX_CLICK_1, 0, sfx_volume, 0x28000, 0x8000);
			break;
		case 1: // EFFECT VOLUME
			sfx_volume = 0x200*(sfx_vol = volume_slider_adjust("Adjust effect volume:", sfx_vol, &dRally_Sound_setEffectsVolume));
			dRally_Sound_pushEffect(1, SFX_CLICK_1, 0, sfx_volume, 0x28000, 0x8000);
			break;
		case 2: // DEFINE KEYBOARD
			menu_keyboard_bindings_show();
			break;
		case 3: // PREVIOUS MENU
			opt = -1;
			menu_boxes[3].row_i = 0;

			while(menu_row_enabled[3][menu_boxes[3].row_i] == 0){

				if((int)menu_boxes[3].row_i >= (int)(menu_boxes[3].row_n-1)){

					menu_boxes[3].row_i = 0;
				}
				else {

					menu_boxes[3].row_i++;
				}
			}
			break;
		default:
			break;
		}

		if(opt == -1) break;
	}

	CONFIG_WRITE();
}
