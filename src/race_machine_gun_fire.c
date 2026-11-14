#include "drally.h"
#include "drally_structs_free.h"


// MACHINE GUNS FIRE
void race_machine_gun_fire(void){

	int 			i, j, i0, j0;
	__BYTE__ 		px;
	__POINTER__ 	img;
	car_state_t *	car_state_list;
	car_param_t * 	car_param_list;


	car_state_list = racers;
	car_param_list = car_params;

	if(car_state_list[current_car_idx].MuzzleFlash != 0){

		i0 = car_state_list[current_car_idx].MuzzleX+WORLD_VIEW_X-TRX_VIEWPORT_TL_X;
		j0 = car_state_list[current_car_idx].MuzzleY-TRX_VIEWPORT_TL_Y;

		if((i0 >= WORLD_VIEW_X)&&((i0+8) < WORLD_SCREEN_W)&&(j0 >= 0)&&((j0+8) < WORLD_SCREEN_H)){

			// RACE_FLAMEX_BPK is now native (RS_X(8) x RS_Y(8)/frame, 8x8
			// classic). i0/j0 stay classic-scale (clip test above
			// unchanged); scaled here at the point of use, same treatment
			// as car_sprite_blit_clipped_native.
			img = RACE_FLAMEX_BPK[car_param_list[current_car_idx].GunType[car_param_list[current_car_idx].GunCycle]]+RS2(0x40)*(car_state_list[current_car_idx].ImgIndex/2);

			__BYTE__* s = img;
			__BYTE__* d = BACKBUFFER + RACE_BB_STRIDE * RS_Y(j0) + RS_X(i0) + RACE_BB_MARGIN;
			j = RS_Y(8);
			do {
				i = RS_X(8);
				do {
					if ((px = *s++) != 0) *d = px;
					d++;
				} while (--i);
				d += (RACE_BB_STRIDE - RS_X(8));
			} while (--j);
		}

		car_state_list[current_car_idx].MuzzleFlash = 0;
	}

	car_param_list[current_car_idx].GunCycle++;

	if((car_param_list[current_car_idx].NumGuns-1) < (int)car_param_list[current_car_idx].GunCycle) car_param_list[current_car_idx].GunCycle = 0;
}
