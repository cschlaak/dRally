#include "drally.h"
#include "drmath.h"
#include "drally_structs_free.h"

static __DWORD__ rocket_fx_sprite_idx = 0;



static double local_op(double dval){

	return dval-(double)(int)(dval);
}

static int local_round(double dval){

	return (local_op(dval) < 0.5) ? (int)dval : (int)(1.0+dval);
}

#define L_PI 	3.14159265359
#define L_5o6	0.833333

// RENDERS ROCKET FUEL
void race_rocket_fuel_effects(void){

	double 	d_val, d_angle;
	int 	i, j, y, x, val;
	__BYTE__ 	px;
	car_state_t * 	car_state_list;


	car_state_list = racers;


	if((car_params[current_car_idx].RocketFuelActive == 1)&&((int)car_params[current_car_idx].Turbo > 0)&&(car_params[current_car_idx].RocketFuel != 0)){

		d_val = -2.3*(double)car_params[current_car_idx].TurnBias;
		d_angle = ((double)car_state_list[current_car_idx].Direction+180.0)*L_PI/180.0;

		x = car_state_list[current_car_idx].ScreenX-8+local_round(d_val*dRMath_sin(d_angle));
		y = car_state_list[current_car_idx].ScreenY-8+local_round(L_5o6*d_val*dRMath_cos(d_angle));

		if((x >= WORLD_VIEW_X)&&((x+0x10) < WORLD_SCREEN_W)){

			if((y >= 0)&&((y+0x10) < WORLD_SCREEN_H)){

				// RACE_ROCKETX_BPK is now native (RS_X(16) x RS_Y(16)/frame,
				// 16x16 classic). x/y stay classic-scale (clip test above
				// unchanged), scaled here at the point of use.
				val = (int)car_state_list[current_car_idx].ImgIndex/4;

				__BYTE__* s = RACE_ROCKETX_BPK[rocket_fx_sprite_idx] + RS2(0x100) * val;
				__BYTE__* d = BACKBUFFER + RACE_BB_STRIDE * RS_Y(y) + RS_X(x) + RACE_BB_MARGIN;
				j = RS_Y(16);
				do {
					i = RS_X(16);
					do {
						if ((px = *s++) != 0) *d = px;
						d++;
					} while (--i);
					d += (RACE_BB_STRIDE - RS_X(16));
				} while (--j);

				if((__GET_FRAME_COUNTER()-car_state_list[current_car_idx].AnimTick) > 3){
					
					rocket_fx_sprite_idx = !rocket_fx_sprite_idx;
					car_state_list[current_car_idx].AnimTick = __GET_FRAME_COUNTER();
				}
			}
		}
	}

	car_params[current_car_idx].RocketFuelActive = 0;
}
