#include "drally.h"
#include "drally_structs_free.h"


// UPDATE POSITION AFTER KILL
void race_position_after_kills(void){

	__BYTE__ 	tmp_b;
	int 		i, m, n;
	car_state_t *	car_state_list;


	car_state_list = racers;

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		m = -1;
		while(++m < (int)NUM_OF_CARS){

			if(m != n){
				
				if(car_state_list[n].Position > car_state_list[m].Position){

					if(((int)car_params[n].Health > 0)&&((int)car_params[m].Health <= 0)){

						tmp_b = car_state_list[n].Position;
						car_state_list[n].Position = car_state_list[m].Position;
						car_state_list[m].Position = tmp_b;

					}
				}
			}
		}
	}

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(car_params[n].Health == 0){

			i = 0;

			m = -1;
			while(++m < (int)racers_finished_count){

				if(race_finish_positions[m] == n) i = 1;
			}

			if(i == 0){
			
				race_finish_positions[racers_finished_count] = n;
				racers_finished_count++;
			}
		}

		if((int)car_params[n].Health > 0){

			i = -1;
			m = -1;
			while(++m < (int)racers_finished_count){

				if(race_finish_positions[m] == n) i = m;
			}

			if(i != -1){

				racers_finished_count--;

				while(i < (int)racers_finished_count){

					race_finish_positions[i] = race_finish_positions[i+1];
					i++;
				}

				race_finish_positions[racers_finished_count] = -1;
			}
		}
	}

	m = -1;
	while(++m < (int)racers_finished_count){

		car_state_list[race_finish_positions[m]].Position = NUM_OF_CARS-m;
	}

	current_car_idx = n;
}
