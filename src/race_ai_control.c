#include "drally.h"
#include "watcom106.h"
#include "drmath.h"
#include "drally_structs_free.h"


#define LOC_PI	3.14159265359

#define CTRL_NULL			0x00
#define CTRL_ACCELERATE		0x01
#define CTRL_BRAKE			0x02
#define CTRL_STEER_LEFT		0x04
#define CTRL_STEER_RIGHT	0x08
#define CTRL_TURBO_BOOST	0x10
#define CTRL_MACHINE_GUN	0x20
#define CTRL_DROP_MINE		0x40
#define CTRL_HORN			0x42


static int clamp_min_non_negative_quarter(int value_a, int value_b){ return ((value_a<value_b)?((value_a<0)?0:value_a):((value_b<0)?0:value_b))>>2; }

static void ai_window_control_apply(int speed_high, int speed_low, int speed_limit, int action, int idx){

	int 	in_window;
	car_state_t * 	car_state_list;
	car_param_t * 	car_param_list;
	
	car_state_list = racers;
	car_param_list = car_params;

	// Drug value inside one of the 30-wide windows (speed_low, speed_high),
	// repeated every 60 down to speed_limit
	in_window = 0;
	while(1){

			if((speed_low < (int)car_state_list[idx].Drug)&&(speed_high > (int)car_state_list[idx].Drug)) in_window = 0x1;
			speed_high -= 60;
			speed_low -= 60;
			if(speed_high < speed_limit) break;
	}
	
	if(in_window != 0){

		if(car_state_list[idx].Finished == 0){

			if((int)car_param_list[idx].Health > 0) car_state_list[idx].Ctrls[getCounter(4)] |= action;
		}
	}
}

static void ai_machine_gun_try_at_distance(double distance, int idx){

	int 			i, j, n;
	double 			theta;
	car_state_t * 	car_state_list;
	
	car_state_list = racers;

	theta = ((double)car_state_list[idx].Direction+180.0)*LOC_PI/180.0;
	i = (int)((double)car_state_list[idx].XLocation+distance*dRMath_sin(theta));
	j = (int)((double)car_state_list[idx].YLocation+distance*dRMath_cos(theta));

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(idx != n){
			
			if((dRMath_abs_i((int)(double)car_state_list[n].XLocation-i) < 20)&&(dRMath_abs_i((int)(double)car_state_list[n].YLocation-j) < 20)){
					
				car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_MACHINE_GUN;
			}
		}
	}
}

// RACE CARS AI
void race_ai_control(int idx){

	__BYTE__ 	b1, b2;
	int 		i, j, n;
	int 		dx, dy, section;
	double 		theta;
	car_state_t * 	car_state_list;
	car_param_t *	car_param_list;
	img40x40 *	carimage;

	car_state_list = racers;
	car_param_list = car_params;
	car_lateral_vel = 0;


	theta = ((double)car_state_list[idx].Direction+180.0)*LOC_PI/180.0;
	i = (int)((double)car_state_list[idx].XLocation+35.0*dRMath_sin(theta));
	j = (int)((double)car_state_list[idx].YLocation+35.0*dRMath_cos(theta));

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(idx != n){

			dx = i-(int)(double)car_state_list[n].XLocation;
			dy = j-(int)(double)car_state_list[n].YLocation;

			if((dRMath_abs_i(dx) < 20)&&(dRMath_abs_i(dy) < 20)){

				carimage = (img40x40 *)((__POINTER__)car_spin_sprites+car_state_list[n].ImgOffset);

				// carimage is now native (RS_X(40) x RS_Y(40)) resolution over the
				// same 40x40 world-unit footprint -- dy/dx stay
				// world-space, but the pixel sample itself has to land on
				// the scaled coordinate to hit the matching native pixel.
				if((*carimage)[RS_Y(dy+20)][RS_X(dx+20)] > 3){
					
					if((car_state_list[idx].AiBoostTimer == 0)&&(car_state_list[idx].Finished == 0)) car_state_list[idx].AiBoostTimer = 100;
				}
			}
		}
	}

	theta = ((double)car_state_list[idx].Direction+180.0)*LOC_PI/180.0;
	i = (int)((double)car_state_list[idx].XLocation+25.0*dRMath_sin(theta));
	j = (int)((double)car_state_list[idx].YLocation+25.0*dRMath_cos(theta));

	n = -1;
	while(++n < (int)getCounter(6)){

		if((dRMath_abs_i(mines_state[n].x-i) < 20)&&(dRMath_abs_i(mines_state[n].y-j) < 20)){

			if((car_state_list[idx].AiBoostTimer == 0)&&(car_state_list[idx].Finished == 0)) car_state_list[idx].AiBoostTimer = 60;
		}
	}

	if((car_state_list[idx].AiBrakeTimer == 0)&&((int)car_state_list[idx].WallHitCount > 5)) car_state_list[idx].AiBrakeTimer = 100;
	if((car_state_list[idx].AiBoostTimer == 0)&&((int)car_state_list[idx].CarHitCount > 3)) car_state_list[idx].AiBoostTimer = 100;

	car_state_list[idx].Ctrls[getCounter(4)] = CTRL_NULL;
	
	ai_window_control_apply(560, 530, 60, CTRL_STEER_LEFT, idx);
	ai_window_control_apply(530, 500, 30, CTRL_STEER_RIGHT, idx);

	// track section under the car (quarter-resolution TRX_VAI map)
	section = TRX_VAI[((int)(double)car_state_list[idx].XLocation>>0x2)+TRX_WIDTH_QTR*((int)(double)car_state_list[idx].YLocation>>0x2)];

	if((0.0f < car_param_list[idx].MaxSpeed)||(car_state_list[idx].Speed > 0.5f)){

		theta = ((double)car_state_list[idx].Direction+180.0+26.0)*LOC_PI/180.0;
		i = clamp_min_non_negative_quarter(TRX_WIDTH-1, (int)((double)car_state_list[idx].XLocation+40.0*dRMath_sin(theta)));
		j = clamp_min_non_negative_quarter(TRX_HEIGHT-1, (int)((double)car_state_list[idx].YLocation+40.0*dRMath_cos(theta)));
		b1 = 0x10-TRX_LR1[TRX_WIDTH_QTR*j+i];
		
		theta = ((double)car_state_list[idx].Direction+180.0-26.0)*LOC_PI/180.0;
		i = clamp_min_non_negative_quarter(TRX_WIDTH-1, (int)((double)car_state_list[idx].XLocation+40.0*dRMath_sin(theta)));
		j = clamp_min_non_negative_quarter(TRX_HEIGHT-1, (int)((double)car_state_list[idx].YLocation+40.0*dRMath_cos(theta)));
		b2 = 0x10-TRX_LR1[TRX_WIDTH_QTR*j+i];

		if(car_state_list[idx].AiBoostTimer != 0){

			if((int)b1 > TRX_OHI_DAT[section]+1) car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_STEER_RIGHT;
			if((int)b2 < TRX_OHI_DAT[section]-1) car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_STEER_LEFT;
		}
		else {

			if(b1 > 9) car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_STEER_RIGHT;
			if(b2 < 7) car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_STEER_LEFT;
		}
	}

	if((rand_watcom106()%2) == 0){

		if((int)car_state_list[idx].CarHitCount > 3){

			if(car_state_list[idx].Finished == 0){

				if((int)car_param_list[idx].Health > 0){
				
					car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_STEER_RIGHT;
				}
			}
		}
	}

	if((car_param_list[idx].MaxSpeed*TRX_DRV_DAT[section]) > car_state_list[idx].Speed){

		if(car_state_list[idx].AiBrakeTimer == 0) car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_ACCELERATE;
	}

	car_state_list[idx].TurnRate = car_param_list[idx].TurnRate*TRX_DRV_DAT[section+0x100];

	if((int)car_state_list[idx].AiBoostTimer > 0){
		
		car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_TURBO_BOOST;
		car_state_list[idx].AiBoostTimer -= 1;
	}

	if((int)car_state_list[idx].AiBrakeTimer > 0) car_state_list[idx].AiBrakeTimer -= 1;

	theta = (double)car_state_list[idx].Direction*LOC_PI/180.0;
	i = (int)((double)car_state_list[idx].XLocation+55.0*dRMath_sin(theta));
	j = (int)((double)car_state_list[idx].YLocation+55.0*dRMath_cos(theta));

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(idx != n){

			if((dRMath_abs_i((int)(double)car_state_list[n].XLocation-i) < 20)&&(dRMath_abs_i((int)(double)car_state_list[n].YLocation-j) < 20)){

				if(car_state_list[idx].MineTimer == 0){
				
					car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_DROP_MINE;
					car_state_list[idx].MineTimer = 350;
				}
			}
		}
	}

	if((int)car_state_list[idx].MineTimer > 0) car_state_list[idx].MineTimer -= 1;

	ai_machine_gun_try_at_distance(20.0, idx);
	ai_machine_gun_try_at_distance(50.0, idx);
	ai_machine_gun_try_at_distance(80.0, idx);

	if((car_state_list[idx].AiBoostTimer == 70)&&((rand_watcom106()%5) == 0)) car_state_list[idx].AiHorn = 1;
	if(car_state_list[idx].AiBoostTimer == 0) car_state_list[idx].AiHorn = 0;
	if(car_state_list[idx].AiHorn == 1) car_state_list[idx].Ctrls[getCounter(4)] |= CTRL_HORN;
}
