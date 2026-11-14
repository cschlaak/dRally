#include "drally.h"
#include "watcom106.h"
#include "drencryption.h"
#include "drally_structs_fixed.h"
#include "drally_fonts.h"
#include "drmemory.h"



const __BYTE__ text_input_allowed_chars[] = {
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

static __BYTE__ byte_rotate_right(__BYTE__ b, int n){

    return (b>>n)|(b<<(8-n));
}

// SAVE GAME
void savegame_save_menu_show(void){

	const int save_slot_count = 8;
	FILE * 			save_file;
	__DWORD__ 		selection;
	char 			save_name[0x10];
	char 			file_name[0x1c];
	char 			slot_str[8];
	saved_game_t *	saved_game;
	int 			n;
	racer_t * 		racer_list;


	racer_list = racers_table;

	for (n = 0; n < save_slot_count; n++) {

		menu_row_enabled[5][n] = 1;
		strcpy(menu_row_labels[5][n], "Empty Slot");
		strcat(strcpy(file_name, "DR.SG"), itoa_watcom106(n, slot_str, 0xa));

		if(GET_FILE_SIZE(file_name) > 0) saved_game_name_read(menu_row_labels[5][n], file_name);
	}

	strcpy(menu_row_labels[5][7], "Quicksave Slot");

	n = -1;

	while(1){

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 105), VESA101_BACKGROUND+MENU_XY(0, 105), MENU_W*262);
		menu_box_draw(0, 0);
		menu_box_draw(1, 0);
		menu_box_draw(5, 1);
		VESA101_PRESENTSCREEN();
		selection = menu_selection_loop_run(5);

		if(((int)selection >= 0)&&((int)selection < save_slot_count)){

			menu_box_draw(5, 0);
			ui_dialog_frame_draw(0x78, 0x113, 0x186, 0x46, 1);
			font_print_at_xy(FONT_SMA3A, "Enter the name of save game?", 130, 282);
			VESA101_PRESENTSCREEN();
			strcpy(save_name, strcmp(menu_row_labels[5][selection], "Empty Slot") ? menu_row_labels[5][selection] : "");
			
			if(ui_text_input_dialog((__POINTER__)save_name, 0x82, 0x12a, (__POINTER__)text_input_allowed_chars, 0xf, 0x140, 1, 1, 0) != 0){

				n = selection;
				break;
			}
		}

		if(selection == 0xffffffff) break;
	}

	if(n >= 0){

		saved_game = (saved_game_t *)allocateMemory(sizeof(saved_game_t));
		memset(saved_game, 0, sizeof(saved_game_t));

		saved_game->me = player_racer_idx;
		saved_game->weapons = UseWeapons;
		saved_game->difficulty = difficulty;
		strcpy(saved_game->name, save_name);
		memcpy(saved_game->racers, racer_list, 20*sizeof(racer_t));
		for (int i = 0; i < 20; i++) {
			racer_t* rc = &saved_game->racers[i];
			rc->damage = SDL_Swap32LE(rc->damage);
			rc->engine = SDL_Swap32LE(rc->engine);
			rc->tires = SDL_Swap32LE(rc->tires);
			rc->armor = SDL_Swap32LE(rc->armor);
			rc->car = SDL_Swap32LE(rc->car);
			rc->color = SDL_Swap32LE(rc->color);
			rc->money = SDL_Swap32LE(rc->money);
			rc->loanshark_type = SDL_Swap32LE(rc->loanshark_type);
			rc->loanshark_counter = SDL_Swap32LE(rc->loanshark_counter);
			rc->refund = SDL_Swap32LE(rc->refund);
			rc->face = SDL_Swap32LE(rc->face);
			rc->points = SDL_Swap32LE(rc->points);
			rc->rank = SDL_Swap32LE(rc->rank);
			rc->wins = SDL_Swap32LE(rc->wins);
			rc->races = SDL_Swap32LE(rc->races);
			rc->bonus = SDL_Swap32LE(rc->bonus);
			rc->income = SDL_Swap32LE(rc->income);
			rc->mines = SDL_Swap32LE(rc->mines);
			rc->spikes = SDL_Swap32LE(rc->spikes);
			rc->rocket_fuel = SDL_Swap32LE(rc->rocket_fuel);
			rc->sabotage = SDL_Swap32LE(rc->sabotage);
		}
		dREncryption_encodeSavedGame(saved_game);
		save_file = strupr_fopen(strcat(strcpy(file_name, "DR.SG"), itoa_watcom106(n, slot_str, 0xa)), "wb");
		fwrite(saved_game, sizeof(saved_game_t), 1, save_file);
		fclose(save_file);
		dRMemory_free((__POINTER__)saved_game);
		menu_box_draw(0, 0);
		menu_box_draw(1, 0);
		menu_box_draw(5, 0);
		message_box_wait_for_key("Game Saved.");
		strcpy(menu_row_labels[5][7], "Quicksave Slot");
	}
}
