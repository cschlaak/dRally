#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"


#define SPECTATORS spectators


// car_spin_sprites is now native (RS_X(40) x RS_Y(40) per frame) over the same
// 40x40 world-unit footprint each frame always had -- world_row/world_col
// stay world-space, but the pixel sample lands on the scaled coordinate at
// the native row stride (RACE_CAR_SPIN_PIXEL, race_scale.h).
static __BYTE__ car_sprite_pixel(__DWORD__ img_offset, int world_row, int world_col){

	return RACE_CAR_SPIN_PIXEL(car_spin_sprites, img_offset, world_row, world_col);
}

// run over spectator
void race_spectator_collisions(void){

	__DWORD__ 		n, a, b, c, d;
	car_state_t *	car_state_list;

	car_state_list = racers;
	n = -1;
	while(++n < 0x14){

		if(SPECTATORS[n].dead == 0){

			c = (int)car_state_list[current_car_idx].XLocation-(SPECTATORS[n].x+8);
			d = (int)car_state_list[current_car_idx].YLocation-(SPECTATORS[n].y+8);

			if((abs(c) < 0x14)&&(abs(d) < 0x14)&&(car_sprite_pixel(car_state_list[current_car_idx].ImgOffset, d+0x14, c+0x14) > 3)){

				SPECTATORS[n].frame = 0;
				SPECTATORS[n].dead = 1;

				if(car_state_list[current_car_idx].Finished == 0){

					car_params[current_car_idx].Health -= 3*(0x400-car_params[current_car_idx].Armor);
				}

				if((int)car_params[current_car_idx].Health < 0) car_params[current_car_idx].Health = 0;

				car_state_list[current_car_idx].XLocation += (float)(rand_watcom106()%7-3);
				car_state_list[current_car_idx].YLocation += (float)(rand_watcom106()%7-3);
				car_state_list[current_car_idx].Speed *= -0.1f;
				car_state_list[current_car_idx].Spin = (float)(rand_watcom106()%0xa-5);
				car_state_list[current_car_idx].BloodTrailTicks = 0x2d;

				if(current_car_idx != MY_CAR_IDX){

					a = (int)((double)car_state_list[current_car_idx].XLocation-(double)car_state_list[MY_CAR_IDX].XLocation);
					b = (int)((double)car_state_list[current_car_idx].YLocation-(double)car_state_list[MY_CAR_IDX].YLocation);
					c = (__DWORD__)(0x10000-0x4b*sqrt(a*a+b*b));

					if((int)c > 0x1000) dRally_Sound_pushEffect(3, rand_watcom106()%3+7, 0, c,  0x50000, 0x8000);
				}
				else {

					dRally_Sound_pushEffect(3, rand_watcom106()%3+7, 0, 0x9000, 0x50000, 0x8000);
				}
			}
		}
	}
}
