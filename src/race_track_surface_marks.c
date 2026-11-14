#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drmath.h"



static int round_nearest_int(double value){ return ((value-(double)(int)value) < 0.5)?(int)value:(int)(1.0+value); }

static void tire_mark_blend_at(float world_x, float world_y, __BYTE__ * blend_table){

	int 	grid_x, grid_y, native_x, native_y, native_stride, row, col;
	__BYTE__* dest;

	grid_x = round_nearest_int((double)world_x);
	grid_y = round_nearest_int((double)world_y);

	// TRX_MAS (collision map) stays world-space/classic-stride -- only
	// TRX_IMA (the visual bitmap this blends into) is native resolution,
	// so the mark's own destination position/footprint (2x2 classic) is
	// scaled to land on the same world spot in the denser bitmap (see
	// race_memory.c's TRX_IMA comment).
	if((TRX_MAS[TRX_WIDTH*grid_y+grid_x]&0xf) == 0xf){

		native_stride = RS_X(TRX_WIDTH);
		native_x = RS_X(grid_x);
		native_y = RS_Y(grid_y);

		dest = TRX_IMA + native_stride*native_y + native_x;
		row = -1;
		while(++row < RS_Y(2)){

			col = -1;
			while(++col < RS_X(2)) dest[col] = blend_table[dest[col]];
			dest += native_stride;
		}
	}
}

static float float_abs(float value){ return (0.0 <= (double)value)?value:(float)(-1.0*(double)value); }

static int is_sliding_with_accel(int idx, double threshold_scale){ 
	
	car_param_t *	car_param_list = car_params;
	car_state_t * 	car_state_list = racers;

	return (0.0 < (double)car_state_list[idx].Speed)&&((double)car_state_list[idx].Speed < (threshold_scale*(double)car_param_list[idx].MaxSpeed))&&((car_state_list[idx].Ctrls[getCounter(4)]&1) != 0);
}

static int is_braking_while_moving(int idx){

	car_state_t * 	car_state_list = racers;

	return (0.0 < (double)car_state_list[idx].Speed)&&((car_state_list[idx].Ctrls[getCounter(4)]&2) != 0);
}

// The car's four wheel (tire-mark) points from its position and heading.
void race_car_wheel_points_update(int n){

	double 	angle;
	car_state_t * 	car;

	car = &racers[n];

	angle = ((double)car->Direction+(180.0-22.0))*dR_PI/180.0;
	car->Wheel1X = (float)((double)car->XLocation+12.0*dRMath_sin(angle));
	car->Wheel1Y = (float)((double)car->YLocation+12.0*dRMath_cos(angle)*5.0/6.0);

	angle = ((double)car->Direction+(180.0+22.0))*dR_PI/180.0;
	car->Wheel2X = (float)((double)car->XLocation+12.0*dRMath_sin(angle));
	car->Wheel2Y = (float)((double)car->YLocation+12.0*dRMath_cos(angle)*5.0/6.0);

	angle = ((double)car->Direction+(-22.0))*dR_PI/180.0;
	car->Wheel3X = (float)((double)car->XLocation+12.0*dRMath_sin(angle));
	car->Wheel3Y = (float)((double)car->YLocation+12.0*dRMath_cos(angle)*5.0/6.0);

	angle = ((double)car->Direction+(22.0))*dR_PI/180.0;
	car->Wheel4X = (float)((double)car->XLocation+12.0*dRMath_sin(angle));
	car->Wheel4Y = (float)((double)car->YLocation+12.0*dRMath_cos(angle)*5.0/6.0);
}

// The wheel points become the previous tick's (the next marks start there).
void race_car_wheel_points_settle(int n){

	car_state_t * 	car;

	car = &racers[n];

	car->Wheel1PrevX = car->Wheel1X;
	car->Wheel1PrevY = car->Wheel1Y;
	car->Wheel2PrevX = car->Wheel2X;
	car->Wheel2PrevY = car->Wheel2Y;
	car->Wheel3PrevX = car->Wheel3X;
	car->Wheel3PrevY = car->Wheel3Y;
	car->Wheel4PrevX = car->Wheel4X;
	car->Wheel4PrevY = car->Wheel4Y;
}

// POSITION, LAP COUNTER
void race_track_surface_marks(void){

	int 			br0, k, n;
	float 			x1f, x2f, x3f, x4f, y1f, y2f, y3f, y4f;
	car_state_t * 	car_state_list;
	car_param_t *	car_param_list;

	car_state_list = racers;
	car_param_list = car_params;

	n = -1;
	while(++n < NUM_OF_CARS){

		race_car_wheel_points_update(n);

		if(((int)car_param_list[n].Health > 0)&&is_sliding_with_accel(n, 0.55)) car_state_list[n].Spin += (float)((double)(rand_watcom106()-rand_watcom106())/65536.0);

		if(((int)car_state_list[n].BloodTrailTicks <= 0)||(car_param_list[MY_CAR_IDX].Weapons == 0)){

			if(((double)(int)(car_param_list[n].Car+0xd) < (double)float_abs(car_state_list[n].Slide))||is_braking_while_moving(n)||is_sliding_with_accel(n, 0.55)){

				if(((car_state_list[n].Ctrls[getCounter(4)]&2) == 0)||((car_state_list[n].Ctrls[getCounter(4)]&0x40) == 0)){

					if(MY_CAR_IDX == n){

						if((double)(int)(car_param_list[n].Car+0xd) < (double)float_abs(car_state_list[n].Slide)){

							tire_slide_intensity = (int)(2048.0*(double)float_abs(car_state_list[n].Slide));
						}

						if(((int)tire_slide_intensity > 0x10000)||is_braking_while_moving(n)||is_sliding_with_accel(n, 0.85)) tire_slide_intensity = 0x10000;
					}

					car_state_list[n].DustSpawnTick++;

					if(car_state_list[n].DustSpawnTick == 6){
							
						br0 = 1;
						k = -1;
						while((++k < 0xf)&&br0){

							if(car_state_list[n].DustLeftTimer[k] == 0){

								car_state_list[n].DustLeftTimer[k] = 1;
								car_state_list[n].DustLeftX[k] = round_nearest_int((double)car_state_list[n].Wheel3X);
								car_state_list[n].DustLeftY[k] = round_nearest_int((double)car_state_list[n].Wheel3Y);
								br0 = 0;
							}

							if(car_state_list[n].DustRightTimer[k] == 0){
									
								car_state_list[n].DustRightTimer[k] = 1;
								car_state_list[n].DustRightX[k] = round_nearest_int((double)car_state_list[n].Wheel4X);
								car_state_list[n].DustRightY[k] = round_nearest_int((double)car_state_list[n].Wheel4Y);
								br0 = 0;
							}
						}

						car_state_list[n].DustSpawnTick = 0;
					}

					x1f = (car_state_list[n].Wheel1X-car_state_list[n].Wheel1PrevX)/(float)(int)car_state_list[n].Speed;
					y1f = (car_state_list[n].Wheel1Y-car_state_list[n].Wheel1PrevY)/(float)(int)car_state_list[n].Speed;
					x2f = (car_state_list[n].Wheel2X-car_state_list[n].Wheel2PrevX)/(float)(int)car_state_list[n].Speed;
					y2f = (car_state_list[n].Wheel2Y-car_state_list[n].Wheel2PrevY)/(float)(int)car_state_list[n].Speed;
					x3f = (car_state_list[n].Wheel3X-car_state_list[n].Wheel3PrevX)/(float)(int)car_state_list[n].Speed;
					y3f = (car_state_list[n].Wheel3Y-car_state_list[n].Wheel3PrevY)/(float)(int)car_state_list[n].Speed;
					x4f = (car_state_list[n].Wheel4X-car_state_list[n].Wheel4PrevX)/(float)(int)car_state_list[n].Speed;
					y4f = (car_state_list[n].Wheel4Y-car_state_list[n].Wheel4PrevY)/(float)(int)car_state_list[n].Speed;

					k = -1;
					while(++k < (int)car_state_list[n].Speed){

						if(!is_sliding_with_accel(n, 0.85)){

							tire_mark_blend_at(car_state_list[n].Wheel1PrevX+(float)k*x1f, car_state_list[n].Wheel1PrevY+(float)k*y1f, TRX_SKI_TAB);
							tire_mark_blend_at(car_state_list[n].Wheel2PrevX+(float)k*x2f, car_state_list[n].Wheel2PrevY+(float)k*y2f, TRX_SKI_TAB);
						}

						tire_mark_blend_at(car_state_list[n].Wheel3PrevX+(float)k*x3f, car_state_list[n].Wheel3PrevY+(float)k*y3f, TRX_SKI_TAB);
						tire_mark_blend_at(car_state_list[n].Wheel4PrevX+(float)k*x4f, car_state_list[n].Wheel4PrevY+(float)k*y4f, TRX_SKI_TAB);
					}
				}
			}
		}
		else {

			car_state_list[n].BloodTrailTicks--;

			x1f = (car_state_list[n].Wheel1X-car_state_list[n].Wheel1PrevX)/(float)(int)car_state_list[n].Speed;
			y1f = (car_state_list[n].Wheel1Y-car_state_list[n].Wheel1PrevY)/(float)(int)car_state_list[n].Speed;
			x2f = (car_state_list[n].Wheel2X-car_state_list[n].Wheel2PrevX)/(float)(int)car_state_list[n].Speed;
			y2f = (car_state_list[n].Wheel2Y-car_state_list[n].Wheel2PrevY)/(float)(int)car_state_list[n].Speed;
			x3f = (car_state_list[n].Wheel3X-car_state_list[n].Wheel3PrevX)/(float)(int)car_state_list[n].Speed;
			y3f = (car_state_list[n].Wheel3Y-car_state_list[n].Wheel3PrevY)/(float)(int)car_state_list[n].Speed;
			x4f = (car_state_list[n].Wheel4X-car_state_list[n].Wheel4PrevX)/(float)(int)car_state_list[n].Speed;
			y4f = (car_state_list[n].Wheel4Y-car_state_list[n].Wheel4PrevY)/(float)(int)car_state_list[n].Speed;

			k = -1;
			while(++k < (int)car_state_list[n].Speed){

				tire_mark_blend_at(car_state_list[n].Wheel1PrevX+(float)k*x1f, car_state_list[n].Wheel1PrevY+(float)k*y1f, TRX_BLO_TAB);
				tire_mark_blend_at(car_state_list[n].Wheel2PrevX+(float)k*x2f, car_state_list[n].Wheel2PrevY+(float)k*y2f, TRX_BLO_TAB);
				tire_mark_blend_at(car_state_list[n].Wheel3PrevX+(float)k*x3f, car_state_list[n].Wheel3PrevY+(float)k*y3f, TRX_BLO_TAB);
				tire_mark_blend_at(car_state_list[n].Wheel4PrevX+(float)k*x4f, car_state_list[n].Wheel4PrevY+(float)k*y4f, TRX_BLO_TAB);
			}
		}

		race_car_wheel_points_settle(n);
	}
}
