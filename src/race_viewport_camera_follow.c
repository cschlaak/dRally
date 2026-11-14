#include "drally.h"
#include "drmath.h"
#include "drally_structs_free.h"



#define L_PI 3.14159265359

static int limit_i(int min_val, int val, int max_val){ return (val<min_val)?min_val:(val>max_val)?max_val:val; }

// How many consecutive calls a different local human has to hold a better
// race Position than whoever the camera currently follows before the camera
// actually cuts over to them -- without this, two closely-matched local
// players trading first place at every corner would whip the camera back
// and forth constantly.
#define LEADER_SWITCH_HOLD_TICKS 45

static int leader_candidate = -1;
static int leader_candidate_ticks = 0;

// Extra local players (the host's second player in a network race, race_prepare_to_race.c): with only one
// shared camera, it follows whichever local human is currently in the lead
// rather than always player 1 -- otherwise a local player who pulls ahead
// of player 1 would scroll off-screen and race blind. Without one (no
// EXTRA_LOCAL_PLAYER_CAR_IDX entries in use) this always
// resolves to MY_CAR_IDX, unchanged from before.
static void camera_follow_target_update(car_state_t * car_state_list){

	int local_humans[4];
	int num_local_humans;
	int best_idx, i;

	local_humans[0] = MY_CAR_IDX;
	num_local_humans = 1;

	i = -1;
	while(++i < 3) if(EXTRA_LOCAL_PLAYER_CAR_IDX[i] >= 0) local_humans[num_local_humans++] = EXTRA_LOCAL_PLAYER_CAR_IDX[i];

	if(num_local_humans <= 1){

		CAMERA_FOLLOW_CAR_IDX = MY_CAR_IDX;
		leader_candidate = -1;
		leader_candidate_ticks = 0;
		return;
	}

	best_idx = local_humans[0];
	i = 0;
	while(++i < num_local_humans) if((int)car_state_list[local_humans[i]].Position < (int)car_state_list[best_idx].Position) best_idx = local_humans[i];

	if(best_idx == CAMERA_FOLLOW_CAR_IDX){

		leader_candidate = -1;
		leader_candidate_ticks = 0;
		return;
	}

	if(best_idx == leader_candidate){

		if(++leader_candidate_ticks >= LEADER_SWITCH_HOLD_TICKS){

			CAMERA_FOLLOW_CAR_IDX = best_idx;
			leader_candidate = -1;
			leader_candidate_ticks = 0;
		}
	}
	else {

		leader_candidate = best_idx;
		leader_candidate_ticks = 1;
	}
}

void race_viewport_camera_follow(void){

	car_state_t * 	car_state_list;


	car_state_list = racers;

	camera_follow_target_update(car_state_list);

	X_IncOld = X_Inc;
	Y_IncOld = Y_Inc;
	X_Inc = (int)(dRMath_sin(L_PI*((double)car_state_list[CAMERA_FOLLOW_CAR_IDX].Direction+180.0)/180.0)*48.0*(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].Speed/3.0);
	Y_Inc = (int)(dRMath_cos(L_PI*((double)car_state_list[CAMERA_FOLLOW_CAR_IDX].Direction+180.0)/180.0)*32.0*(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].Speed/3.0);

	if((X_Inc != X_IncOld)||(Y_Inc != Y_IncOld)) camera_pan_ticks = 5;

	if(camera_pan_ticks > 0){

		camera_center_x += (X_Inc-camera_center_x)/camera_pan_ticks;
		camera_center_y += (Y_Inc-camera_center_y)/camera_pan_ticks;

		camera_pan_ticks--;
	}

	TRX_VIEWPORT_TL_X = limit_i(0, camera_center_x+(int)(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].XLocation-WORLD_VIEW_CX, TRX_WIDTH-WORLD_VIEW_W);
	TRX_VIEWPORT_TL_Y = limit_i(0, camera_center_y+(int)(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].YLocation-WORLD_VIEW_CY, TRX_HEIGHT-WORLD_VIEW_H);
}
