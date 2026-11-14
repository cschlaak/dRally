#include "drally.h"
#include "drally_structs_free.h"


void race_player_position_correction(void){

	__BYTE__ 		b_tmp;
	int 			n;
	car_state_t *	car_state_list;

	car_state_list = racers;
	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(n != MY_CAR_IDX){

			if((car_state_list[n].Finished == 0)&&(car_state_list[MY_CAR_IDX].Finished == 0)){

				if(car_state_list[MY_CAR_IDX].Position < car_state_list[n].Position){

					b_tmp = car_state_list[n].Position;
					car_state_list[n].Position = car_state_list[MY_CAR_IDX].Position;
					car_state_list[MY_CAR_IDX].Position = b_tmp;
				}
			}
		}
	}

	current_car_idx = n;
}
