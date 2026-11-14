#include "drally.h"
#include "watcom106.h"
#include "drmath.h"
#include "drally_structs_free.h"

static __DWORD__ bullet_ex;
static __DWORD__ bullet_ey;
static __DWORD__ bullet_hit_x;
static __DWORD__ bullet_hit_y;
static __DWORD__ bullet_sx;
static __DWORD__ bullet_sy;


#define LOC_83 0.833333
#define LOC_PI 3.14159265359


static int round_nearest_int(double value){

	return ((value-(double)(int)value) < 0.5)?(int)value:(int)(1.0+value);
}

// car_spin_sprites is now native (RS_X(40) x RS_Y(40) per frame) over the same
// 40x40 world-unit footprint each frame always had -- world_row/world_col
// stay world-space, but the pixel sample lands on the scaled coordinate at
// the native row stride (RACE_CAR_SPIN_PIXEL, race_scale.h).
static __BYTE__ car_sprite_pixel(__DWORD__ img_offset, int world_row, int world_col){

	return RACE_CAR_SPIN_PIXEL(car_spin_sprites, img_offset, world_row, world_col);
}

// MACHINE GUNS
void race_machine_gun_logic(void){

	int 			i, j, n, c, g;
	int 			gun_dx, gun_dy, aim_x, aim_y, step_x, step_y;
	int 			dx, dy, hit_x, hit_y, vol;
	car_state_t * 	car_state_list;


	car_state_list = racers;
	c = current_car_idx;

	if((int)car_params[c].Health <= 0) return;
	if(car_state_list[c].Finished != 0) return;
	if((int)getCounter(1) <= 0x1ae) return;
	if((car_state_list[c].Ctrls[getCounter(4)]&0x20) == 0) return;
	if(car_params[c].Weapons == 0) return;
	if((int)car_params[c].Ammo <= 0) return;

	car_state_list[c].MuzzleFlash = 1;

	// muzzle of the gun firing this tick, relative to the car
	g = car_params[c].GunCycle;
	gun_dx = round_nearest_int((double)(int)car_params[c].GunDistance[g]*dRMath_sin(((((double)(int)car_params[c].GunAngle[g]+(double)car_state_list[c].Direction)+180.0)*LOC_PI)/180.0));
	gun_dy = round_nearest_int((double)(int)car_params[c].GunDistance[g]*(LOC_83*dRMath_cos(((double)(int)car_params[c].GunAngle[g]+(double)car_state_list[c].Direction+180.0)*LOC_PI/180.0)));
	bullet_sx = (int)((double)car_state_list[c].XLocation-4.0+(double)gun_dx);
	bullet_sy = (int)((double)car_state_list[c].YLocation-4.0+(double)gun_dy);
	bullet_ex = gun_dx+car_state_list[c].ScreenX-0x4;
	bullet_ey = gun_dy+car_state_list[c].ScreenY-0x4;

	if(c != MY_CAR_IDX){

		dx = (int)(car_state_list[c].XLocation-car_state_list[MY_CAR_IDX].XLocation);
		dy = (int)(car_state_list[c].YLocation-car_state_list[MY_CAR_IDX].YLocation);
		vol = 0x9000-75*dRMath_magnitude2_i(dx, dy);

		if(vol > 0x1000){
			
			dRally_Sound_pushEffect(10, 19+rand_watcom106()%2, 0, vol, 0x21000, 0x8000);
		}
	}
	else {

		dRally_Sound_pushEffect(9, 19+rand_watcom106()%2, 0, 0x9000, 0x21000, 0x8000);
	}

	// shot direction (x256) with a little random spread
	aim_x = round_nearest_int(256.0*dRMath_sin(((double)car_state_list[c].Direction+180.0)*LOC_PI/180.0))-3+rand_watcom106()%6;
	aim_y = round_nearest_int(256.0*dRMath_cos(((double)car_state_list[c].Direction+180.0)*LOC_PI/180.0)*LOC_83)-3+rand_watcom106()%6;

	// trace the bullet in 26 steps of 5 units; n = 26 ends it on a hit
	n = -1;
	while(++n < 26){

		step_x = (5*n*aim_x+0x80)>>8;
		step_y = (5*n*aim_y+0x80)>>8;

		i = -1;
		while(++i < (int)NUM_OF_CARS){

			if(i != c){

				dx = (int)car_state_list[i].XLocation-step_x-(int)car_state_list[c].XLocation-gun_dx;
				dy = (int)car_state_list[i].YLocation-step_y-(int)car_state_list[c].YLocation-gun_dy;

				if((dRMath_abs_i(dx) < 20)&&(dRMath_abs_i(dy) < 20)){

					if(car_sprite_pixel(car_state_list[i].ImgOffset, dy+20, dx+20) > 3){

						n = 26;

						if(car_state_list[i].Finished == 0){

							car_params[i].Health = (int)((double)(int)car_params[i].Health-(double)(int)(0x400-car_params[i].Armor)*(double)armor_damage_scale[car_params[c].Car]);
						}

						if((int)car_params[i].Health < 0) car_params[i].Health = 0;

						bullet_hit_x = bullet_sx+step_x;
						bullet_hit_y = bullet_sy+step_y;
						car_state_list[c].ShotFrame0 = 3*car_params[c].GunType[car_params[c].GunCycle]+1;
					}
				}
			}
		}

		hit_x = step_x+gun_dx+(int)car_state_list[c].XLocation;
		hit_y = step_y+gun_dy+(int)car_state_list[c].YLocation;

		if((hit_y >= 0)&&(hit_y < TRX_HEIGHT)){

			if((hit_x >= 0)&&(hit_x < TRX_WIDTH)){

				// solid track pixel (mask class < 4) stops the bullet
				if((TRX_MAS[hit_x+hit_y*TRX_WIDTH]&0xf) < 4){

					bullet_hit_x = bullet_sx+step_x;
					bullet_hit_y = bullet_sy+step_y;
					n = 26;
					car_state_list[c].ShotFrame0 = 3*car_params[c].GunType[car_params[c].GunCycle]+1;
				}
			}
		}

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

			// one random spectator of each of the 4 groups can get shot
			j = rand_watcom106()%5;
			i = -1;
			while(++i < 4){

				if(spectators[5*i+j].dead == 0){

					dx = hit_x-spectators[5*i+j].x-8;
					dy = hit_y-spectators[5*i+j].y-8;

					if((dRMath_abs_i(dx) < 3)&&(dRMath_abs_i(dy) < 3)){
		
						spectators[5*i+j].dead = 1;
						spectators[5*i+j].frame = 0;

						if(c != MY_CAR_IDX){

							dx = (int)(car_state_list[c].XLocation-car_state_list[MY_CAR_IDX].XLocation);
							dy = (int)(car_state_list[c].YLocation-car_state_list[MY_CAR_IDX].YLocation);
							vol = 0x10000-75*dRMath_magnitude2_i(dx, dy);

							if(vol > 0x1000){

								dRally_Sound_pushEffect(3, 7+rand_watcom106()%3, 0, vol, 0x50000, 0x8000);
							}
						}
						else {

							dRally_Sound_pushEffect(3, 7+rand_watcom106()%3, 0, 0x9000, 0x50000, 0x8000);
						}
					}
				}
			}
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}

	car_params[c].Ammo -= 0x104;
	
	if((int)car_params[c].Ammo < 0) car_params[c].Ammo = 0;

	car_state_list[c].ShotX0 = bullet_hit_x;
	car_state_list[c].ShotY0 = bullet_hit_y;
	car_state_list[c].MuzzleX = bullet_sx;
	car_state_list[c].MuzzleY = bullet_sy;
}
