#include "drally.h"
#include "watcom106.h"
#include "drmemory.h"
#include "drally_structs_fixed.h"
#include "sfx.h"




static __BYTE__ byte_rotate_left(__BYTE__ b, int n){

    return (b<<n)|(b>>(8-n));
}

// LOAD GAME
__DWORD__ savegame_load_menu_show(void){

	const int save_slot_count = 8;
	const int save_blob_size = 0x883;
	__DWORD__ 	loaded;
	char 		file_name[0x10];
	char 		slot_str[8];
	__BYTE__ 	slot_used[8];
	__BYTE__ 	key;
	int 		n;
	FILE *		save_file;
	racer_t * 	racer_list;

	racer_list = racers_table;

	for (n = 0; n < save_slot_count; n++) {

		menu_row_enabled[5][n] = 1;
		strcpy(0x32*n+menu_row_labels[5][0], "Empty Slot");
		strcpy(file_name, "DR.SG");
		itoa_watcom106(n, slot_str, 0xa);
		strcat(file_name, slot_str);
		slot_used[n] = 0;

		if(GET_FILE_SIZE(file_name) > 0){

			slot_used[n] = 1;
			saved_game_name_read(menu_row_labels[5][0]+0x32*n, file_name);
		}
	}

	strcpy(menu_row_labels[5][7], "Quicksave Slot");

	while(1){

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 105), VESA101_BACKGROUND+MENU_XY(0, 105), MENU_W*262);
		menu_box_draw(0, 0);
		menu_box_draw(1, 0);
		menu_box_draw(5, 1);
		VESA101_PRESENTSCREEN();
		n = menu_selection_loop_run(5);

		if((n != -1)&&(slot_used[n] == 0)) dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);

		if((n >= 0)&&(n < save_slot_count)&&(slot_used[n] == 1)) break;
		if(n == -1) break;
	}

	if(n < 0){

		loaded = 0;
	}
	else {

		menu_row_enabled[0][1] = 0;
		menu_row_enabled[1][1] = 1;
		menu_row_enabled[1][2] = 1; 
		strcpy(menu_row_labels[1][0], "Enter The Shop");
		menu_row_enabled[1][4] = 1;
		signup_tier2_offered = 0;
		signup_tier1_offered = 0;
		underground_market_open = 0;
		career_first_run = 0;
		new_game_first_race = 0;
		player_was_leading = 0;
		strcpy(menu_row_labels[0][0], "Continue Racing"); 
		mp_recv_buf = allocateMemory(save_blob_size);
		memset(mp_recv_buf, 0, save_blob_size);
		strcpy(file_name, "DR.SG");
		itoa_watcom106(n, slot_str, 0xa);
		save_file = strupr_fopen(strcat(file_name, slot_str), "rb");
		fread(mp_recv_buf, save_blob_size, 1, save_file);
		fclose(save_file);

		key = mp_recv_buf[0];

		for (int byte_index = 1; byte_index < save_blob_size; byte_index++) {
			mp_recv_buf[byte_index] = byte_rotate_left(mp_recv_buf[byte_index], byte_index%6)+key-0x11*byte_index;
		}

		player_racer_idx = mp_recv_buf[1];
		UseWeapons = mp_recv_buf[2];
		difficulty = mp_recv_buf[3];
		memcpy(racer_list, mp_recv_buf+0x13, 20*sizeof(racer_t));
		for (int i = 0; i < 20; i++) {
			racer_t* rc = &racer_list[i];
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
		dRMemory_free(mp_recv_buf);
		{
			racer_t * player_racer;

			player_racer = &racer_list[player_racer_idx];
			market_item_available[0] = !!(player_racer->mines != 8);
			market_item_available[1] = !!(player_racer->spikes != 1);
			market_item_available[2] = !!(player_racer->rocket_fuel != 1);
			market_item_available[3] = !!(player_racer->sabotage != 1);
		}
		message_box_wait_for_key("Game Loaded.");
		loaded = 1;
	}

	return loaded;
}
