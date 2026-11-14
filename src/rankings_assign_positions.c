#include "drally.h"
#include "drally_structs_fixed.h"
#include "drmemory.h"


static void racers_reverse_order(int racer_count){

	int 			racer_index;
	racer_t * 		racers_copy;
	racer_t * 		racer_table;

	racer_table = racers_table;

	racers_copy = (racer_t *)allocateMemory(20*sizeof(racer_t));
	memcpy(racers_copy, racer_table, 20*sizeof(racer_t));

	racer_index = -1;
	while(++racer_index < racer_count) memcpy(&racer_table[racer_index], &racers_copy[racer_count-racer_index-1], sizeof(racer_t));

	dRMemory_free((__POINTER__)racers_copy);
	player_racer_idx = (racer_count-1)-player_racer_idx;
}


// SOMETHING WITH RANKINGS SORTING 
void rankings_assign_positions(int racer_count){

	int 			racer_index;
	racer_t * 		racer_list;

	racer_list = racers_table;
racers_reverse_order(racer_count);

        if(racer_count > 0){

                racer_list[0].rank = 1;

                racer_index = 0;
                while(++racer_index < racer_count){

			if(racer_list[racer_index-1].points != racer_list[racer_index].points){

				racer_list[racer_index].rank = racer_index+1;
			}
			else {
			
				racer_list[racer_index].rank = racer_list[racer_index-1].rank;
			}
		}
	}

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) racers_reverse_order(racer_count);
#endif // DR_MULTIPLAYER
}
