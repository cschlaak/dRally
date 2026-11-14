#include "drally.h"
#include "drally_structs_free.h"





void menu_attract_mode_run(void){

	__DWORD__ 	fade_scale, has_sanim;
	char 		sanim_path[0x64];
	int 		step;


		strcpy(sanim_path, "");
		strcat(sanim_path, cdrom_drive_path);
		strcat(sanim_path, "sanim.haf");
		has_sanim = !!GET_FILE_SIZE(sanim_path);
		memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
		player_palette_apply();
		fade_scale = 0x640000;

		// fade out: 51 steps, 100% down to 0%
		step = 0x33;
		while(--step >= 0){

			timing_wait_one_frame();
			if(step%2 != 0) menu_tire_icon_spin_update(0);	// SPINNING TIRE ICON

			palette_scaled_set(palette_active, 0, 0x100, fade_scale);

			fade_scale -= 0x20000;
		}

		while(1){

			if(slide_show_with_palette("slide03.pal", "slide03.bpk", 0xa)) break;
			if(slide_show_with_palette("slide04.pal", "slide04.bpk", 0xa)) break;
			if(slide_show_with_palette("slide01.pal", "slide01.bpk", 0xa)) break;
			if(slide_show_with_palette("slide02.pal", "slide02.bpk", 0xa)) break;
			if(slide_show_with_palette("slide05.pal", "slide05.bpk", 0xa)) break;
			if(slide_show_with_palette("credit1.pal", "credit1.bpk", 0xa)) break;
			if(slide_show_with_palette("credit2.pal", "credit2.bpk", 0xa)) break;
			if(slide_show_with_palette("apogee.pal", "apogee.bpk", 2)) break;
			if(slide_show_with_palette("gtlogo4.pal", "gtlogo4.bpk", 2)) break;
			if(slide_show_with_palette("remedy.pal", "remedy.bpk", 2)) break;
			if(slide_show_with_palette("startscr.pal", "startscr.bpk", 0xa)) break;

			if(has_sanim == 1){

				dRally_Sound_release();
				cinem_play_with_music("sanim.haf", 1, "tr0-mus.cmf", 2, "sanim-e.cmf", 1, 0x78);
				dRally_Sound_release();
				dRally_Sound_load(1, "MEN-MUS.CMF", 2, "MEN-SAM.CMF", 5);
				dRally_Sound_setMusicVolume(msx_volume);
				dRally_Sound_setEffectsVolume(sfx_volume);
				dRally_Sound_setPosition(0x2d00);
				dRally_Sound_setSampleRate(SOUND_MIX_RATE);
				dRally_Sound_play();
				system_exit_flag_set();
				__VESA101_SETMODE();
				system_game_state_set(0x3c, 0);
			}
			
			if(kmap[1] == 1) break;
		}

		player_palette_apply();
		memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_ScreenBufferA, MENU_W*MENU_H);
		VESA101_PRESENTSCREEN();
		fade_scale = 0;

		// fade in: 50 steps, 0% up to 98%
		step = -1;
		while(++step < 0x32){

			timing_wait_one_frame();
			if(step%2 != 0) menu_tire_icon_spin_update(0);	// SPINNING TIRE ICON

			palette_scaled_set(palette_active, 0, 0x100, fade_scale);

			fade_scale += 0x20000;
		}
}
