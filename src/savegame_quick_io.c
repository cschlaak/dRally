#include "drally.h"
#include "drencryption.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"
#include "drmemory.h"


// QUICK SAVE/LOAD
__DWORD__ savegame_quick_io(void){

	FILE * 			fd;
	int 			rslt;
	saved_game_t * 	sg;
	racer_t * 		racer_list;

	rslt = 0;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

		racer_list = racers_table;

		if(kmap[DR_SCAN_F2]){	// QUICK SAVE

			sg = (saved_game_t *)allocateMemory(sizeof(saved_game_t));
			memset(sg, 0, sizeof(saved_game_t));
			sg->me = player_racer_idx;
			sg->weapons = UseWeapons;
			sg->difficulty = difficulty;
			strcpy(sg->name, "Quicksave Slot");
			memcpy(sg->racers, racer_list, 20*sizeof(racer_t));
			for (int i = 0; i < 20; i++) {
				racer_t* rc = &sg->racers[i];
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
			dREncryption_encodeSavedGame(sg);
			fd = strupr_fopen("DR.SG7", "wb");
			fwrite(sg, sizeof(saved_game_t), 1, fd);
			fclose(fd);
			dRMemory_free((__POINTER__)sg);
			rslt = 1;
		}

		if(kmap[DR_SCAN_F3]){	// QUICK LOAD

			new_game_first_race = 0;
			player_was_leading = 0;
		
			if((fd = strupr_fopen("DR.SG7", "rb"))){
			
				sg = (saved_game_t *)allocateMemory(sizeof(saved_game_t));
				memset(sg, 0, sizeof(saved_game_t));
				fread(sg, sizeof(saved_game_t), 1, fd);
				fclose(fd);
				dREncryption_decodeSavedGame(sg);
				for (int i = 0; i < 20; i++) {
					racer_t* rc = &sg->racers[i];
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
				player_racer_idx = sg->me;
				UseWeapons = sg->weapons;
				difficulty =  sg->difficulty;
				memcpy(racer_list, sg->racers, 20*sizeof(racer_t));
				dRMemory_free((__POINTER__)sg);
				{
					racer_t * player_racer;

					player_racer = &racer_list[player_racer_idx];
					market_item_available[0] = !(player_racer->mines == 8);
					market_item_available[1] = !(player_racer->spikes == 1);
					market_item_available[2] = !(player_racer->rocket_fuel == 1);
					market_item_available[3] = !(player_racer->sabotage == 1);
				}
				rslt = 2;
			}
			else {

				rslt = 3;
			}
		}
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	return rslt;
}
