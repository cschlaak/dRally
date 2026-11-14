#include "drally.h"
#include "drally_structs_free.h"

	const float ai_diff_speed_up[6] = { 0.07f, 0.12f, 0.11f, 0.20f, 0.18f, 0.32f };
 	const float ai_diff_slow_down[6] = { 0.12f, 0.19f, 0.06f, 0.12f, 0.03f, 0.06f };


// DIFFICULTY ADJUSTMENT
void race_difficulty_adjustment(void){

	float 			diff_f;
	int 			i, n;
	int 			dw0, dw1;
	car_state_t *	car_state_list;
	car_setup_t * 	car_setup_list;


	car_state_list = racers;
	car_setup_list = car_setup;
	current_car_idx = 0;
	i = MY_CAR_IDX?car_setup_list[0].Difficulty:car_setup_list[1].Difficulty;

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		diff_f = 1.0f;

		if((n != MY_CAR_IDX)||(ai_assist_enabled != 0)){

			if((int)car_params[n].Health > 0){
					
				dw0 = car_state_list[MY_CAR_IDX].Lap;
				dw0 = dw0*track_lap_cells+car_state_list[MY_CAR_IDX].LapSegment;
				dw1 = car_state_list[n].Lap;
				dw1 = dw1*track_lap_cells+car_state_list[n].LapSegment;
				dw0 -= 1;
				if(dw1 == dw0) diff_f = 1.0f+ai_diff_speed_up[2*i];
				dw1 = car_state_list[MY_CAR_IDX].Lap;
				dw1 = dw1*track_lap_cells+car_state_list[MY_CAR_IDX].LapSegment;
				dw0 = car_state_list[n].Lap;
				dw0 = dw0*track_lap_cells+car_state_list[n].LapSegment;
				dw1 -= 2;
				if(dw0 <= dw1) diff_f = 1.0f+ai_diff_speed_up[2*i+1];

				if(race_position_idx != 2){

					dw0 = car_state_list[MY_CAR_IDX].Lap;
					dw0 = dw0*track_lap_cells+car_state_list[MY_CAR_IDX].LapSegment;
					dw1 = car_state_list[n].Lap;
					dw1 = dw1*track_lap_cells+car_state_list[n].LapSegment;
					dw0 += 1;
					if(dw1 == dw0) diff_f = 1.0f-ai_diff_slow_down[2*i];
					dw1 = car_state_list[MY_CAR_IDX].Lap;
					dw1 = dw1*track_lap_cells+car_state_list[MY_CAR_IDX].LapSegment;
					dw0= car_state_list[n].Lap;
					dw0 = dw0*track_lap_cells+car_state_list[n].LapSegment;
					dw1 += 2;
					if(dw0 >= dw1) diff_f = 1.0f-ai_diff_slow_down[2*i+1];
				}
			}
		}

		car_params[n].MaxSpeed = (float)((double)car_params[n].MaxSpeedBase*(double)diff_f);
	}

	current_car_idx = n;
}
