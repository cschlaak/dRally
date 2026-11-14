#include "drally.h"
#include "drmath.h"
#include "drally_structs_free.h"



static __DWORD__ collision_axis_sign_from_delta(int delta_component, float scale_factor){ 
	
	return 1+!((((double)delta_component)*((double)scale_factor)) > 0.0);
}

// car_spin_sprites is now native (RS_X(40) x RS_Y(40) per frame) over the same
// 40x40 world-unit footprint each frame always had -- world_row/world_col
// stay world-space (unchanged bounds/deltas elsewhere in this file), but the
// pixel sample itself lands on the scaled coordinate at the native row
// stride (RACE_CAR_SPIN_PIXEL, race_scale.h).
static __BYTE__ car_sprite_pixel(__DWORD__ img_offset, int world_row, int world_col){

	return RACE_CAR_SPIN_PIXEL(car_spin_sprites, img_offset, world_row, world_col);
}

// Angular impulse of a car-car hit: val/4 (rounded toward zero), capped at 3.0.
static double collision_angular_impulse_clamp(__DWORD__ val){

	float 	impulse;

	impulse = (float)(double)((int)val/4);
	if(impulse > 3.0f) impulse = 3.0f;

	return (double)impulse;
}

// RACE COLLISIONS
void race_collision_detection(void){

	int 			bl1, bl2;
	int 			n, k, i, j;
	int 			dx, dy, touching, spiked;
	int 			impulse_n, impulse_k;
	float 			dir_diff, abs_dir_diff;
	car_state_t * 	car_state_list;


	car_state_list = racers;

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		car_state_list[n].PushVX = (float)(car_state_list[n].PushVX/1.15);
		car_state_list[n].PushVY = (float)(car_state_list[n].PushVY/1.15);
		car_state_list[n].Spin = (float)(car_state_list[n].Spin/1.2);
	}

	n = -1;
	while(++n < (int)(NUM_OF_CARS-1)){

		k = n;
		while(++k < (int)NUM_OF_CARS){

			dx = (int)((double)car_state_list[k].XLocation-(double)car_state_list[n].XLocation);
			dy = (int)((double)car_state_list[k].YLocation-(double)car_state_list[n].YLocation);

			// (sic: the original tests dx twice, dy is not range-checked here)
			if((dRMath_abs_i(dx) < 39)&&(dRMath_abs_i(dx) < 39)){

				// overlap of the two 40x40 car sprites: solid pixel in both
				touching = 0;

				j = 0;
				while(++j < (int)(0x28-dRMath_abs_i(dy))){

					i = -1;
					while(++i < (int)(0x28-dRMath_abs_i(dx))){

						if(car_sprite_pixel(car_state_list[n].ImgOffset, j+dRMath_abspos_i(dy), i+dRMath_abspos_i(dx)) > 3){

							if(car_sprite_pixel(car_state_list[k].ImgOffset, j+dRMath_absneg_i(dy), i+dRMath_absneg_i(dx)) > 3){

								touching = 1;
								car_state_list[n].ContactX = i+dRMath_abspos_i(dx)-0x14;
								car_state_list[n].ContactY = j+dRMath_abspos_i(dy)-0x14;
								car_state_list[k].ContactX = i+dRMath_absneg_i(dx)-0x14;
								car_state_list[k].ContactY = j+dRMath_absneg_i(dy)-0x14;
							}
						}
					}
				}

				if(touching == 1){

					impulse_n = (int)(((double)(int)(0-car_state_list[n].ContactX)*((double)car_state_list[k].YLocation-(double)car_state_list[k].PrevY))+(((double)car_state_list[k].XLocation-(double)car_state_list[k].PrevX)*(double)(int)car_state_list[n].ContactY));

					car_state_list[n].PushVY = (float)(0.7*(double)((float)(((double)car_state_list[k].YLocation-(double)car_state_list[k].PrevY)-((double)car_state_list[n].YLocation-(double)car_state_list[n].PrevY)))+(double)car_state_list[n].PushVY);

					car_state_list[n].PushVX = (float)((0.7*(((double)car_state_list[k].XLocation-(double)car_state_list[k].PrevX)-((double)car_state_list[n].XLocation-(double)car_state_list[n].PrevX)))+(double)car_state_list[n].PushVX);

					impulse_k = (int)((((double)car_state_list[n].YLocation-(double)car_state_list[n].PrevY)*(double)(int)(0-car_state_list[k].ContactX))+(((double)car_state_list[n].XLocation-(double)car_state_list[n].PrevX)*(double)(int)car_state_list[k].ContactY));

					car_state_list[n].CarHitX = collision_axis_sign_from_delta(car_state_list[n].ContactX, car_state_list[n].MoveDX);
					car_state_list[n].CarHitY = collision_axis_sign_from_delta(car_state_list[n].ContactY, car_state_list[n].MoveDY);

					car_state_list[k].PushVX = (float)((0.7*(((double)car_state_list[n].XLocation-(double)car_state_list[n].PrevX)-((double)car_state_list[k].XLocation-(double)car_state_list[k].PrevX)))+(double)car_state_list[k].PushVX);

					car_state_list[k].PushVY = (float)((0.7*(((double)car_state_list[n].YLocation-(double)car_state_list[n].PrevY)-((double)car_state_list[k].YLocation-(double)car_state_list[k].PrevY)))+(double)car_state_list[k].PushVY);

					car_state_list[k].CarHitX = collision_axis_sign_from_delta(car_state_list[k].ContactX, car_state_list[k].MoveDX);
					car_state_list[k].CarHitY = collision_axis_sign_from_delta(car_state_list[k].ContactY, car_state_list[k].MoveDY);

					bl1 = !((car_state_list[n].CarHitX != 1)||(car_state_list[n].CarHitX != car_state_list[k].CarHitX));
					bl2 = !((car_state_list[n].CarHitY != 1)||(car_state_list[n].CarHitY != car_state_list[k].CarHitY));

					if(bl1||bl2){

						if((double)car_state_list[n].Direction <= (double)car_state_list[k].Direction){

							car_state_list[n].Spin = (float)((double)car_state_list[n].Spin+2.0);
							car_state_list[k].Spin = (float)((double)car_state_list[k].Spin-2.0);
						}
						else {

							dir_diff = (float)((double)car_state_list[n].Direction-(double)car_state_list[k].Direction);
							abs_dir_diff = (0.0 <= (double)dir_diff)?dir_diff:(float)(-1.0*(double)dir_diff);

							if(abs_dir_diff >= 100.0f){

								car_state_list[n].Spin = (float)((double)car_state_list[n].Spin+2.0);
								car_state_list[k].Spin = (float)((double)car_state_list[k].Spin-2.0);
							}
							else {

								car_state_list[n].Spin = (float)((double)car_state_list[n].Spin-2.0);
								car_state_list[k].Spin = (float)((double)car_state_list[k].Spin+2.0);
							}
						}


						if((double)car_state_list[n].XLocation < (double)car_state_list[k].XLocation){

							car_state_list[n].XLocation = (float)((double)car_state_list[n].XLocation-0.6);
							car_state_list[k].XLocation = (float)((double)car_state_list[k].XLocation+0.6);
						}
						else {

							car_state_list[n].XLocation = (float)((double)car_state_list[n].XLocation+0.6);
							car_state_list[k].XLocation = (float)((double)car_state_list[k].XLocation-0.6);
						}


						if((double)car_state_list[n].YLocation < (double)car_state_list[k].YLocation){

							car_state_list[n].YLocation = (float)((double)car_state_list[n].YLocation-0.6);
							car_state_list[k].YLocation = (float)((double)car_state_list[k].YLocation+0.6);
						}
						else {

							car_state_list[n].YLocation = (float)((double)car_state_list[n].YLocation+0.6);
							car_state_list[k].YLocation = (float)((double)car_state_list[k].YLocation-0.6);
						}
					}

					// side-on hits (heading difference 45-135 or 225-315 degrees) spin both cars
					abs_dir_diff = (float)dRMath_abs((double)car_state_list[n].Direction-(double)car_state_list[k].Direction);

					if((abs_dir_diff > 45.0f)&&(abs_dir_diff < 315.0f)){

						if((abs_dir_diff < 135.0f)||(abs_dir_diff > 225.0f)){

							car_state_list[n].Spin = (float)((double)car_state_list[n].Spin+collision_angular_impulse_clamp(impulse_n));
							car_state_list[k].Spin = (float)((double)car_state_list[k].Spin+collision_angular_impulse_clamp(impulse_k));
						}
					}

					// spiked bumpers: front probe points of car n inside car k
					spiked = 0;

					if((car_params[n].Spikes != 0)&&(car_state_list[k].Finished == 0)){

						dx = (int)(double)car_state_list[k].XLocation-(int)((double)car_state_list[n].XLocation+(double)car_state_list[n].ProbeFrontBX);
						dy = (int)(double)car_state_list[k].YLocation-(int)((double)car_state_list[n].YLocation+(double)car_state_list[n].ProbeFrontBY);

						if((dRMath_abs_i(dx) < 0x14)&&(dRMath_abs_i(dy) < 0x14)){

							if(car_sprite_pixel(car_state_list[k].ImgOffset, dy+0x14, dx+0x14) > 3) spiked = 1;
						}

						dx = (int)(double)car_state_list[k].XLocation-(int)((double)car_state_list[n].XLocation+(double)car_state_list[n].ProbeFrontAX);
						dy = (int)(double)car_state_list[k].YLocation-(int)((double)car_state_list[n].YLocation+(double)car_state_list[n].ProbeFrontAY);

						if((dRMath_abs_i(dx) < 0x14)&&(dRMath_abs_i(dy) < 0x14)){

							if(car_sprite_pixel(car_state_list[k].ImgOffset, dy+0x14, dx+0x14) > 3) spiked = 1;
						}

						if(spiked == 1){

							collision_sound_vol = (int)((double)(int)(0xc00-3*car_params[k].Armor)*dRMath_sum2squares((double)car_state_list[k].PushVX, (double)car_state_list[k].PushVY));
							if((int)collision_sound_vol > 0x2710) collision_sound_vol = 0x2710;
							car_params[k].Health -= collision_sound_vol;
							if((int)car_params[k].Health < 0) car_params[k].Health = 0;
						}
					}
				}
			}
		}
	}
}
