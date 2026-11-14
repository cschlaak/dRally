#include "drally.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"





void game_startup_sequence(void){

	__DWORD__ 	rr, gg, bb;
	__POINTER__ 	car_color;
	char 		endani_path[0x70];
	int 		i, k, n;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	strcat(strcpy(endani_path, cdrom_drive_path), "endani.haf");
	if(GET_FILE_SIZE(endani_path) != 0) cinem_play_with_music("endani.haf", 1, "tr0-mus.cmf", 2, "endani-e.cmf", 1, 0x78);

	system_exit_flag_set();
	__VESA101_SETMODE();
	system_game_state_set(70, 0);
	title_screen_show();		// Title Screen
	menu_assets_load_gameplay();
	career_assets_load();
	menu_assets_load_race_prep();
	palette_fade_out();
	palette_menu_load();
	car_color = pal_copper+3*player_racer->color;
	palette_gradient_range_set(car_color[0], car_color[1], car_color[2]);
	top_racers_screen_show();
	player_palette_apply();

	k = -1;
	while(++k < 51){

		timing_wait_one_frame();	// wait 1 frame
		i = 100-2*k;
		dRally_Sound_setMasterVolume(655*i);

		n = -1;
		while(++n < 0x100){

			rr = ((i*palette_active[n].r+0x8000)>>0x10)&0xff;
			gg = ((i*palette_active[n].g+0x8000)>>0x10)&0xff;
			bb = ((i*palette_active[n].b+0x8000)>>0x10)&0xff;
			__DISPLAY_SET_PALETTE_COLOR(bb, gg, rr, n);
		}
	}

	dRally_Sound_release();
	dRally_Sound_load(1, "MEN-MUS.CMF", 2, "MEN-SAM.CMF", 5);
	dRally_Sound_setMusicVolume(msx_volume);
	dRally_Sound_setSampleRate(SOUND_MIX_RATE);
	dRally_Sound_play();
}
