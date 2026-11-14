#include "drally.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"


// SORT RANKINGS
void rankings_sort_by_points(__DWORD__ start_idx, __DWORD__ end_idx){

	int 		lo, hi, i, j;
	int 		pivot;
	int 		current_player_idx;
#if defined(DR_MULTIPLAYER)
	int 		k, slot;
#endif // DR_MULTIPLAYER
	racer_t * 	racer_list;


	racer_list = racers_table;
	lo = start_idx;
	hi = end_idx;

	// quicksort (Hoare partition) by points; the player index and multiplayer slot order follow the swaps
	while(1){

		i = lo;
		j = hi;
		pivot = racer_list[(i+hi)/2].points;

		do {

			while(pivot > (int)racer_list[i].points) i++;
			while(pivot < (int)racer_list[j].points) j--;

			if(i <= j){
				current_player_idx = player_racer_idx;
			
				if(i != current_player_idx){

					if(current_player_idx == j) player_racer_idx = i;
				}
				else {
				
					player_racer_idx = j;
				}

				memcpy(racer_swap_buf, &racer_list[i], sizeof(racer_t));
				memcpy(&racer_list[i], &racer_list[j], sizeof(racer_t));
				memcpy(&racer_list[j], racer_swap_buf, sizeof(racer_t));

#if defined(DR_MULTIPLAYER)
				if(MULTIPLAYER_ACTIVE != 0){

					k = -1;
					while(++k < 4){

						slot = racer_slot_order[k];

						if(slot != i){

							if(slot == j) racer_slot_order[k] = (__BYTE__)i;
						}
						else {
						
							racer_slot_order[k] = (__BYTE__)j;
						}
					}

					memcpy(racer_swap_buf, &car_setup[i], sizeof(car_setup_t));
					memcpy(&car_setup[i], &car_setup[j], sizeof(car_setup_t));
					memcpy(&car_setup[j], racer_swap_buf, sizeof(car_setup_t));
				}
#endif // DR_MULTIPLAYER

				i++;
				j--;
			}
		} while(i < j);

		if(lo < j) rankings_sort_by_points(lo, j);
		if(i >= hi) break;
		lo = i;
	}
}
