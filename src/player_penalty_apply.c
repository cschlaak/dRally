#include "drally.h"
#include "drally_structs_fixed.h"


__DWORD__ player_penalty_apply(void){

	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	if(player_racer->engine > 0){

		player_racer->engine--;
	}
	else {

		player_racer->money /= 2;
	}

	return 0;
}
