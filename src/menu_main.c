#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "watcom106.h"

static __DWORD__ menu_first_run = 1;

void menu_main(void){

    int   			n;
	racer_t * 		racer_list;
	racer_t * 		player_racer;
	int 			player_idx;
	rgb24_t * 		color;
	__BOOL__ 		IsMainMenuLoopToBreak, IsBackFromHOF;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	dRally_Sound_load(1, "MEN-MUS.CMF", 2, "MEN-SAM.CMF", 5);
	dRally_Sound_setMusicVolume(msx_volume);
	dRally_Sound_setEffectsVolume(sfx_volume);
	dRally_Sound_setPosition(0x2d00);
	dRally_Sound_setSampleRate(SOUND_MIX_RATE);
	dRally_Sound_play();
	mp_track_list[1] = track_order[0];
	mp_track_list[2] = track_order[1];
	mp_track_list[3] = track_order[2];
	mp_track_list[4] = track_order[3];
	num_selected_tracks = 4;

	srand_watcom106(__GET_TIMER_TICKS());
	system_exit_flag_set();
	__VESA101_SETMODE();

	if(VESA101_CHECKBANKS()){
			
		__VGA3_SETMODE();
		printf(	"DEATH RALLY Error: Your VGA-adapter is not fully VESA (VBE 1.0) compliant.\n"
				"                   Use UNIVBE or similar emulator to fix the problem.\n");
		printf("Please consult DRHELP.EXE for more information on how to resolve this problem.\n");

		dRally_Sound_release();
		dRally_System_clean();
		exit(0x70);
	}

	system_game_state_set(60, 0);
	menu_vesa_screen_alloc();	// Allocate VESA101 Screen
	//splash_screens_show();	// APOGEE/GT/REMEDY
	title_screen_show();	// Title Screen
	menu_assets_load_common();	// Allocate Assets Memory
	menu_assets_load_gameplay();	// Allocate Assets Memory
	career_assets_load();
	menu_assets_load_race_prep();
	palette_fade_out();	// Fade Out
	palette_menu_load();	// Fill Palette

	color = &((rgb24_t *)pal_copper)[player_racer->color];
	palette_gradient_range_set(color->r, color->g, color->b);
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_BACKGROUND, MENU_W*MENU_H);
	player_racer->face = 0;
	memset(player_racer->name, 0, 12);

	dRChatbox_clear();
	dRChatbox_push("           Welcome to Death Rally - Full version 1.1",            1);
	dRChatbox_push("       Powered by dRally, open source Death Rally engine",        1);
	dRChatbox_push("",                                                                1);
	dRChatbox_push(" Use arrow keys to change selection and press enter to confirm.", 1);
	dRChatbox_push("",                                                                1);

	panel_background_with_bars_draw(0, 371, 639, 109);	// Render Chatbox Delimiters
	chatbox_render_minimized();					// Render Chatbox Text

	// MAIN MENU LOOP
	IsMainMenuLoopToBreak = 0;
	IsBackFromHOF = 0;
	while(!IsMainMenuLoopToBreak){

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 84), VESA101_BACKGROUND+MENU_XY(0, 84), MENU_W*283);
		menu_box_draw(0, 1);

		if(menu_first_run||return_from_underground){
			
			if(multiplayer_in_game == 0){

				VESA101_PRESENTSCREEN();
				player_palette_apply();

				n = -1;
				while(++n < 0x32){

					timing_wait_one_frame();
					if(n%2) menu_tire_icon_spin_update(0);	// SPINNING TIRE ICON
					setIntensitypalette_active(2*n);
				}

				menu_first_run = 0;

				if(return_from_underground){

					return_from_underground = 0;
					memcpy(VESA101_DefaultScreenBuffer, VESA101_ScreenBufferA, 0x4b000);
					VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
					VESA101_ScreenBufferA = VESA101_DefaultScreenBufferA;
				}
			}
		}

		if(IsBackFromHOF != 0){

			if(multiplayer_in_game == 0){

				VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
				screen_transition_narrow(-1);
				dRally_Sound_stop();
				dRally_Sound_play();
				dRally_Sound_setPosition(sound_pos_cache);
				dRally_Sound_setMasterVolume(0x10000);
				IsBackFromHOF = 0;
			}
		}

		if(multiplayer_in_game == 0) VESA101_PRESENTSCREEN();

		switch(menu_selection_loop_run(0)+1){
		case 0:
			menu_race_network_show();
			break;
		case 1: // START RACING
			menu_start_racing_show();
			break;
		case 2:	// MULTIPLAYER
			menu_race_network_show();
			break;
		case 3:	// CONFIGURE
			menu_configure_show();
			break;
		case 4: // HALL OF FAME
			menu_hall_of_fame_show();
			IsBackFromHOF = 1;
			break;
		case 5: // CREDITS
			menu_credits_sequence_run();
			break;
		case 6: // SHOW PREVIEW
			menu_attract_mode_run();
			break;
		case 7: // EXIT
			menu_box_draw(0, 0);
			ui_dialog_frame_draw(170, 200, 300, 80, 1);
			font_print_at_xy(FONT_SMA3A, "Are you sure?", 253, 208);
			menu_yes_no_prompt_run(180, 238, 1, &IsMainMenuLoopToBreak);
			break;
		default:
			break;
		}
	}
}
