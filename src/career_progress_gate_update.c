#include "drally.h"
#include "drally_structs_fixed.h"


void career_progress_gate_update(void){

	int 		n;
	int 		max_points;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	n = 4;
	while(--n >= 0) market_item_available[n] = 1;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		n = 4;
		while(--n >= 0) market_item_available[n] = 1;
		market_item_available[3] = 0;
	}
#endif // DR_MULTIPLAYER

	// best score among the opponents
	max_points = 0;
	n = -1;
	while(++n < 0x14){
	
		if((max_points < (int)racer_list[n].points)&&(n != player_idx)) max_points = racer_list[n].points;
	}

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		market_item_available[3] = 1;
	}
	else {
#endif // DR_MULTIPLAYER

		market_item_available[3] = !(max_points < (int)player_racer->points);

#if defined(DR_MULTIPLAYER)
	}

	if(MULTIPLAYER_ACTIVE != 0) market_item_available[3] = 0;
#endif // DR_MULTIPLAYER
}
