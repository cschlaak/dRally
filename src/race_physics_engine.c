#include "drally.h"
#include "watcom106.h"
#include "drmath.h"
#include "drally_structs_free.h"

static float car_drift_vx;
static float car_drift_vy;
static __DWORD__ car_surface_tile_idx;
static __DWORD__ road_segment_idx;


#define A_PI 	3.14159265359
#define L0_83 	0.833333

// "stuck in a wall" search: the radius stops growing at 30 after 150 tries,
// so this many find a way out if there is one
#define UNSTICK_MAX_TRIES	1000

#define CTRL_NULL			0x00
#define CTRL_ACCELERATE		0x01
#define CTRL_BRAKE			0x02
#define CTRL_STEER_LEFT		0x04
#define CTRL_STEER_RIGHT	0x08
#define CTRL_TURBO_BOOST	0x10
#define CTRL_MACHINE_GUN	0x20
#define CTRL_DROP_MINE		0x40
#define CTRL_HORN			0x42


// car_spin_sprites is now native (RS_X(40) x RS_Y(40) per frame) over the same
// 40x40 world-unit footprint each frame always had -- world_row/world_col
// stay world-space, but the pixel sample lands on the scaled coordinate at
// the native row stride (RACE_CAR_SPIN_PIXEL, race_scale.h).
static __BYTE__ car_sprite_pixel(__DWORD__ img_offset, int world_row, int world_col){

	return RACE_CAR_SPIN_PIXEL(car_spin_sprites, img_offset, world_row, world_col);
}

static __DWORD__ track_tile_type_at(int map_offset){

	__DWORD__	rslt;

	if(map_offset < 0){

		rslt = 0xf;
	}
	else {

		if(map_offset >= (int)(TRX_WIDTH*TRX_HEIGHT)){

			rslt = 0xf;
		}
		else {

			rslt = TRX_MAS[map_offset]&0xf;
		}
	}

	return rslt;
}

// Track class (TRX_MAS low nibble, 0xf off the map) under one of the car's
// collision probe points (relative to the car position).
static __DWORD__ probe_tile_type_at(int n, float probe_x, float probe_y){

	car_state_t * 	car_state_list;
	int 			x, y;

	car_state_list = racers;

	y = (int)((double)car_state_list[n].YLocation+(double)probe_y);
	x = (int)((double)car_state_list[n].XLocation+(double)probe_x);

	return track_tile_type_at(y*TRX_WIDTH+x);
}

// Finds the first solid track pixel (class < 4) under a solid pixel of the
// car's 40x40 sprite, row by row, with mask pointing at the TRX_MAS byte
// under the sprite's top-left corner. Returns its class (and stores the
// sprite column/row of it in car_surface_tile_idx/road_segment_idx), or 0xf.
static __DWORD__ wall_contact_scan(int n, __POINTER__ mask){

	int 			i, j;
	car_state_t * 	car_state_list;

	car_state_list = racers;

	j = -1;
	while(++j < 0x28){

		i = -1;
		while(++i < 0x28){

			if(((signed char)car_sprite_pixel(car_state_list[n].ImgOffset, j, i) > 3)&&((mask[TRX_WIDTH*j+i]&0xf) < 4)){

				car_surface_tile_idx = i;
				road_segment_idx = j;

				return mask[TRX_WIDTH*j+i]&0xf;
			}
		}
	}

	return 0xf;
}

static void steering_apply(double d_sign){

	car_state_t * car_state_list;

	car_state_list = racers;

	if((car_state_list[current_car_idx].CarHitX == 0)&&(car_state_list[current_car_idx].CarHitY == 0)){

		car_state_list[current_car_idx].Direction += (float)(d_sign*(double)car_state_list[current_car_idx].TurnRate);
		car_lateral_vel += (float)((double)car_params[current_car_idx].TurnBias*d_sign*(double)car_state_list[current_car_idx].TurnRate/90.0);
		car_lateral_vel *= (float)(1.0+d_sign*(double)car_state_list[current_car_idx].Slide/18.0);

		if(car_state_list[current_car_idx].SteerBuild*d_sign < 36.0f) car_state_list[current_car_idx].SteerBuild += (float)(2.0*d_sign);
	}
}

// RACE ENGINE
void race_physics_engine(void){

	double 	d_tmp, d_hypotenuse, d_a, d_b;
	float 	slide_dx, slide_dy, speed_dx, speed_dy, speed_scale, max_x, max_y;
	int 	n, top, unstick_dx, unstick_dy;
	__DWORD__ 	contact, tries;
	__DWORD__ 	tile_nose, tile_front_a, tile_front_b, tile_rear_a, tile_rear_b, tile_side_a, tile_side_b;
	__BYTE__ 	ctrls;
	car_state_t * 	car_state_list;


	car_state_list = racers;
	n = current_car_idx;
	car_lateral_vel = 0;
	car_state_list[n].MoveDY = 0.0f;
	car_state_list[n].MoveDX = 0.0f;
	car_state_list[n].Speed = (float)(car_state_list[n].Speed*0.98);

	if((int)car_params[n].Health > 0){

		if(car_state_list[n].Finished == 0){

			ctrls = car_state_list[n].Ctrls[getCounter(4)];

			if((ctrls&CTRL_ACCELERATE) != 0){

				if(((ctrls&CTRL_TURBO_BOOST) == 0)||((int)car_params[n].Turbo <= 0)){

					car_state_list[n].Speed += (float)(0.8*(double)car_params[n].MaxSpeed/30.0);
				}
				else {

					if(car_params[n].RocketFuel == 0){

						car_state_list[n].Speed += (float)(1.3*(double)car_params[n].MaxSpeed/30.0);
					}
					else {

						car_state_list[n].Speed += (float)(1.5*(double)car_params[n].MaxSpeed/30.0);

						car_params[n].Health -= 0x16;
						if((int)car_params[n].Health < 0) car_params[n].Health = 0;

						car_params[n].RocketFuelActive = 1;
					}
				}

				car_state_list[n].Speed *= 0.986f;
			}

			if(MY_CAR_IDX == n){

				if(car_params[n].RocketFuelActive == 1) turbo_boost_streak++;
				if(car_params[n].RocketFuelActive == 0) turbo_boost_streak = 0;
			}

			ctrls = car_state_list[n].Ctrls[getCounter(4)];

			if(((ctrls&CTRL_BRAKE) != 0)&&((ctrls&CTRL_DROP_MINE) == 0)){

				car_state_list[n].Speed = (float)(car_state_list[n].Speed-car_params[n].MaxSpeed/90.0);
				car_state_list[n].Speed *= 0.986f;
			}

			if((car_state_list[n].Ctrls[getCounter(4)]&CTRL_TURBO_BOOST) != 0){

				if((int)car_params[n].Turbo > 0){

					if((int)car_params[n].Health > 0){

						car_params[n].Turbo -= 0x190;

						if((int)car_params[n].Turbo < 0) car_params[n].Turbo = 0;
					}
				}
			}

			if((car_state_list[n].Ctrls[getCounter(4)]&CTRL_TURBO_BOOST) == 0){

				if((int)car_params[n].Health > 0){

					car_params[n].Turbo += 0x14;
					if((int)car_params[n].Turbo > 0x19000) car_params[n].Turbo = 0x19000;
				}
			}
		}

		if((int)car_params[n].Health <= 0) car_params[n].MaxSpeed = 0.0f;

		if(car_state_list[n].Finished != 0){

			car_state_list[n].Slide *= (float)(9.0/10.0);
		}
		else {

			if(0.0 >= (double)car_params[n].MaxSpeed){

				car_state_list[n].Slide *= (float)(9.0/10.0);
			}
			else {

				car_state_list[n].Slide = (float)((((double)car_state_list[n].SteerBuild*(double)car_state_list[n].Speed)*(double)car_params[n].SlideFactor)/(double)car_params[n].MaxSpeed);

				if(dRMath_abs((double)car_state_list[n].Slide) > 20.0){

					car_state_list[n].Speed *= (float)(49.0/50.0);
				}
			}
		}

		if((car_state_list[n].Ctrls[getCounter(4)]&CTRL_STEER_RIGHT) != 0) steering_apply(-1.0);
		if(car_state_list[n].Direction < 0.0f) car_state_list[n].Direction += 360.0f;
		if((car_state_list[n].Ctrls[getCounter(4)]&CTRL_STEER_LEFT) != 0) steering_apply(1.0);
		if(car_state_list[n].Direction >= 360.0f) car_state_list[n].Direction -= 360.0f;

		if(car_state_list[n].SteerBuild > 0.0f) car_state_list[n].SteerBuild -= 1.0f;
		if(car_state_list[n].SteerBuild < 0.0f) car_state_list[n].SteerBuild += 1.0f;

		if((int)car_params[n].Health > 0){

			car_state_list[n].Direction += car_state_list[n].Spin;
		}

		if(car_state_list[n].Direction < 0.0f) car_state_list[n].Direction += 360.0f;
		if(car_state_list[n].Direction >= 360.0f) car_state_list[n].Direction -= 360.0f;
	} // i

	// this tick's movement: speed along the heading + sideways slide (scaled
	// back to |Speed|), plus external push and steering drift
	slide_dx = (float)((double)car_state_list[n].Slide*dRMath_sin(((double)car_state_list[n].Direction+ 90.0)*A_PI/180.0)/11.0);
	slide_dy = (float)((double)car_state_list[n].Slide*dRMath_cos(((double)car_state_list[n].Direction+ 90.0)*A_PI/180.0)*L0_83/11.0);
	speed_dx = (float)((double)car_state_list[n].Speed*dRMath_sin(((double)car_state_list[n].Direction+180.0)*A_PI/180.0));
	speed_dy = (float)((double)car_state_list[n].Speed*dRMath_cos(((double)car_state_list[n].Direction+180.0)*A_PI/180.0)*L0_83);
	car_drift_vx = (float)((double)car_lateral_vel*dRMath_sin((((double)car_state_list[n].Direction+270.0)*A_PI)/180.0));
	car_drift_vy = (float)((double)car_lateral_vel*dRMath_cos((((double)car_state_list[n].Direction+270.0)*A_PI)/180.0)*L0_83);

	d_a = (double)speed_dx+(double)slide_dx;
	d_b = (double)speed_dy+(double)slide_dy;

	d_hypotenuse = dRMath_magnitude2(d_a, d_b);
	speed_scale = (d_hypotenuse == 0.0)?1.0f:(float)(dRMath_abs((double)car_state_list[n].Speed)/d_hypotenuse);

	car_state_list[n].MoveDX = (float)((double)car_state_list[n].PushVX+(double)car_drift_vx+(double)speed_scale*d_a);
	car_state_list[n].MoveDY = (float)((double)car_state_list[n].PushVY+(double)car_drift_vy+(double)speed_scale*d_b);

	car_state_list[n].ProbeFrontAX = (float)(18.0*dRMath_sin(((double)car_state_list[n].Direction+206.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeFrontAY = (float)(18.0*dRMath_cos(((double)car_state_list[n].Direction+206.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);
	car_state_list[n].ProbeFrontBX = (float)(18.0*dRMath_sin(((double)car_state_list[n].Direction+154.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeFrontBY = (float)(18.0*dRMath_cos(((double)car_state_list[n].Direction+154.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);
	car_state_list[n].ProbeRearAX = (float)(18.0*dRMath_sin(((double)car_state_list[n].Direction+334.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeRearAY = (float)(18.0*dRMath_cos(((double)car_state_list[n].Direction+334.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);
	car_state_list[n].ProbeRearBX = (float)(18.0*dRMath_sin(((double)car_state_list[n].Direction+ 26.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeRearBY = (float)(18.0*dRMath_cos(((double)car_state_list[n].Direction+ 26.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);
	car_state_list[n].ProbeSideAX = (float)( 8.0*dRMath_sin(((double)car_state_list[n].Direction+270.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeSideAY = (float)( 8.0*dRMath_cos(((double)car_state_list[n].Direction+270.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);
	car_state_list[n].ProbeSideBX = (float)( 8.0*dRMath_sin(((double)car_state_list[n].Direction+ 90.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeSideBY = (float)( 8.0*dRMath_cos(((double)car_state_list[n].Direction+ 90.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);
	car_state_list[n].ProbeNoseX = (float)(22.0*dRMath_sin(((double)car_state_list[n].Direction+180.0)*A_PI/180.0)+(double)car_state_list[n].MoveDX);
	car_state_list[n].ProbeNoseY = (float)(22.0*dRMath_cos(((double)car_state_list[n].Direction+180.0)*A_PI/180.0)*L0_83+(double)car_state_list[n].MoveDY);

	car_drift_vx = 0;
	car_drift_vy = 0;

	tile_nose = probe_tile_type_at(n, car_state_list[n].ProbeNoseX, car_state_list[n].ProbeNoseY);
	tile_front_a = probe_tile_type_at(n, car_state_list[n].ProbeFrontAX, car_state_list[n].ProbeFrontAY);
	tile_front_b = probe_tile_type_at(n, car_state_list[n].ProbeFrontBX, car_state_list[n].ProbeFrontBY);
	tile_rear_a = probe_tile_type_at(n, car_state_list[n].ProbeRearAX, car_state_list[n].ProbeRearAY);
	tile_rear_b = probe_tile_type_at(n, car_state_list[n].ProbeRearBX, car_state_list[n].ProbeRearBY);
	tile_side_a = probe_tile_type_at(n, car_state_list[n].ProbeSideAX, car_state_list[n].ProbeSideAY);
	tile_side_b = probe_tile_type_at(n, car_state_list[n].ProbeSideBX, car_state_list[n].ProbeSideBY);

	car_state_list[n].ImgIndex = (int)((double)car_state_list[n].Direction/3.75);
	car_state_list[n].ImgOffset = sizeof(car_spins_t)*n+sizeof(img40x40)*car_state_list[n].ImgIndex;
	top = (int)((double)car_state_list[n].MoveDY+(double)car_state_list[n].YLocation-20.0);
	contact = wall_contact_scan(n, TRX_MAS+(int)(double)car_state_list[n].XLocation-0x14+TRX_WIDTH*top+(int)(double)car_state_list[n].MoveDX);

	car_state_list[n].WallContact = contact;

	if((int)contact >= 4){

		car_state_list[n].WallContact = 0;
	}
	else {

		car_state_list[n].ContactX = car_surface_tile_idx-0x14;
		car_state_list[n].WallContactType = contact;
		car_state_list[n].ContactY = road_segment_idx-0x14;

		if((int)car_state_list[n].WallHitCount > 3){

			// stuck in a wall: random jumps in a growing radius (+1 every 5
			// tries, max 30) until the car is clear -- or, deeper than that
			// (the original searched forever: the game froze), until the next
			// tick tries again
			car_state_list[n].Speed = 0.0f;
			car_state_list[n].UnstickRadius = 1;
			car_state_list[n].UnstickTries = 0;

			while(1){

				if((int)car_state_list[n].WallContact >= 4){

					car_state_list[n].WallContact = 0;
					break;
				}

				if((int)car_state_list[n].UnstickTries >= UNSTICK_MAX_TRIES) break;

				unstick_dx = rand_watcom106()%(int)(2*car_state_list[n].UnstickRadius+1)-car_state_list[n].UnstickRadius;
				car_state_list[n].UnstickDX = (float)(double)unstick_dx;
				unstick_dy = rand_watcom106()%(int)(2*car_state_list[n].UnstickRadius+1)-car_state_list[n].UnstickRadius;
				tries = car_state_list[n].UnstickTries+1;
				car_state_list[n].UnstickTries = tries;
				car_state_list[n].UnstickDY = (float)unstick_dy;

				if(((int)tries%5) == 0){

					if((int)car_state_list[n].UnstickRadius < 0x1e) car_state_list[n].UnstickRadius++;
				}

				car_state_list[n].YLocation += car_state_list[n].UnstickDY;
				top = (int)((double)car_state_list[n].YLocation+(double)car_state_list[n].MoveDY-20.0);
				car_state_list[n].XLocation += car_state_list[n].UnstickDX;
				contact = wall_contact_scan(n, TRX_MAS+(int)car_state_list[n].XLocation+TRX_WIDTH*top-0x14+(int)(double)car_state_list[n].MoveDX);

				car_state_list[n].WallContact = contact;

				if((int)contact < 4){

					car_state_list[n].YLocation -= car_state_list[n].UnstickDY;
					car_state_list[n].XLocation -= car_state_list[n].UnstickDX;
				}
			} // w
		} // i

		if((car_state_list[n].WallHitCount != 0)&&((int)car_state_list[n].WallHitCount <= 3)){

			car_state_list[n].PushVX = (float)(-1.0*(double)car_state_list[n].MoveDX);
			car_state_list[n].PushVY = (float)(-1.0*(double)car_state_list[n].MoveDY);
			car_state_list[n].Speed = 0.0f;
			car_state_list[n].WallContact = 1;
		}

		if(car_state_list[n].WallHitCount == 0){

			// first contact: a corner probe in a wall while the nose probe is free turns the car
			if(((int)tile_front_b < 4)||((int)tile_rear_a < 4)){

				if((int)tile_nose >= 4){

					car_state_list[n].Direction += 20.0f;
				}
			}

			if(((int)tile_front_a < 4)||((int)tile_rear_b < 4)){

				if((int)tile_nose >= 4){

					car_state_list[n].Direction -= 20.0f;
				}
			}

			if(car_state_list[n].Direction < 0.0f) car_state_list[n].Direction += 360.0f;
			if(car_state_list[n].Direction >= 360.0f) car_state_list[n].Direction -= 360.0f;

			car_state_list[n].Speed *= (float)(7.0/8.0);

			car_state_list[n].WallContact = 1;
		} // i
	} // i

	// track surface classes under the probe points
	if((tile_front_a == 4)||(tile_front_b == 4)||(tile_rear_a == 4)||(tile_rear_b == 4)||(tile_side_a == 4)||(tile_side_b == 4)){

		car_state_list[n].Speed *= (float)(34.0/35.0);
	}

	if((tile_front_b == 5)||(tile_rear_a == 5)){

		car_state_list[n].Spin += 0.2f;
		car_state_list[n].Speed *= (float)(29.0/30.0);
	}

	if((tile_front_a == 5)||(tile_rear_b == 5)){

		car_state_list[n].Spin -= 0.2f;
		car_state_list[n].Speed *= (float)(29.0/30.0);
	}

	if((tile_front_a == 6)||(tile_front_b == 6)||(tile_rear_a == 6)||(tile_rear_b == 6)||(tile_side_a == 6)||(tile_side_b == 6)){

		car_state_list[n].Speed *= (float)(8.0/9.0);
	}

	if((tile_front_a == 7)||(tile_front_b == 7)||(tile_rear_a == 7)||(tile_rear_b == 7)||(tile_side_a == 7)||(tile_side_b == 7)){

		car_state_list[n].Speed *= (float)(19.0/20.0);
	}

	if((tile_front_a == 0xa)||(tile_rear_a == 0xa)){

		car_state_list[n].Spin -= 0.15f;
	}

	if((tile_front_b == 0xa)||(tile_rear_b == 0xa)){

		car_state_list[n].Spin += 0.15f;
	}

	if((tile_front_a == 0xb)||(tile_front_b == 0xb)||(tile_rear_a == 0xb)||(tile_rear_b == 0xb)||(tile_side_a == 0xb)||(tile_side_b == 0xb)){

		car_state_list[n].Speed *= (float)(76.0/75.0);
	}

	if((tile_front_a == 0xc)||(tile_rear_a == 0xc)){

		car_state_list[n].Spin -= 0.05f;
	}

	if((tile_front_b == 0xc)||(tile_rear_b == 0xc)){

		car_state_list[n].Spin += 0.05f;
	}

	if((tile_front_a == 0xd)||(tile_front_b == 0xd)||(tile_rear_a == 0xd)||(tile_rear_b == 0xd)||(tile_side_a == 0xd)||(tile_side_b == 0xd)){

		d_tmp = 7.0*(double)car_state_list[n].Speed;
		car_state_list[n].Direction += (float)((double)rand_watcom106()*d_tmp*(1.0/65536.0));
		d_tmp = 7.0*(double)car_state_list[n].Speed;
		car_state_list[n].Direction -= (float)((double)rand_watcom106()*d_tmp*(1.0/65536.0));
		if(car_state_list[n].Direction < 0.0f) car_state_list[n].Direction += 360.0f;
		if(car_state_list[n].Direction >= 360.0f) car_state_list[n].Direction -= 360.0f;
		car_state_list[n].Speed *= (float)(29.0/30.0);
	}

	if((tile_front_a == 0xe)||(tile_front_b == 0xe)||(tile_rear_a == 0xe)||(tile_rear_b == 0xe)||(tile_side_a == 0xe)||(tile_side_b == 0xe)){

		car_state_list[n].Speed *= (float)(39.0/40.0);
	}

	car_state_list[n].XLocation += car_state_list[n].MoveDX;
	car_state_list[n].YLocation += car_state_list[n].MoveDY;

	max_x = (float)(int)(TRX_WIDTH-0x14);
	if(car_state_list[n].XLocation > max_x) car_state_list[n].XLocation = max_x;
	if(car_state_list[n].XLocation < 20.0) car_state_list[n].XLocation = 20.0f;

	max_y = (float)(int)(TRX_HEIGHT-0x14);
	if(car_state_list[n].YLocation > max_y) car_state_list[n].YLocation = max_y;
	if(car_state_list[n].YLocation < 20.0) car_state_list[n].YLocation = 20.0f;
}
