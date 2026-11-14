#include "drally.h"
#include "drally_structs_free.h"


// RACE_SMOKE_BPK is now native (RS_X(8) x RS_Y(8)/frame, 8x8 classic). dstX/dstY are
// scaled by the caller (they're classic-scale world-derived positions).
static void smoke_sprite_blit8(__POINTER__ dst, int dstX, int dstY, __POINTER__ src){

	int 		i, j;
	__BYTE__ 	px;

	__BYTE__ *s = src;
	__BYTE__ *d = dst + RACE_BB_STRIDE * dstY + dstX;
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

// TIRE DUSTING
void race_tire_dust_effects(void){

	int 			i0, j0, n;
	car_state_t * 	car_state_list;


	car_state_list = racers;

	n = -1;
	while(++n < 15){

// LEFT
		if((int)car_state_list[current_car_idx].DustLeftTimer[n] > 0){

			i0 = car_state_list[current_car_idx].DustLeftX[n]+WORLD_VIEW_X-TRX_VIEWPORT_TL_X;
			j0 = car_state_list[current_car_idx].DustLeftY[n]-TRX_VIEWPORT_TL_Y;

			if((i0 >= 4 + WORLD_VIEW_X)&&((i0+4) < WORLD_SCREEN_W)&&(j0 >= 4)&&((j0+4) < WORLD_SCREEN_H)){

				smoke_sprite_blit8(BACKBUFFER, RS_X(i0+0x5c), RS_Y(j0-4), RACE_SMOKE_BPK+RS2(0x40)*((car_state_list[current_car_idx].DustLeftTimer[n]-1)/4));
			}

			car_state_list[current_car_idx].DustLeftTimer[n] += frame_tick_delta;
			if((int)car_state_list[current_car_idx].DustLeftTimer[n] > 0xc) car_state_list[current_car_idx].DustLeftTimer[n] = 0;
		}

// RIGHT
		if((int)car_state_list[current_car_idx].DustRightTimer[n] > 0){

			i0 = car_state_list[current_car_idx].DustRightX[n]+WORLD_VIEW_X-TRX_VIEWPORT_TL_X;
			j0 = car_state_list[current_car_idx].DustRightY[n]-TRX_VIEWPORT_TL_Y;

			if((i0 >= 4 + WORLD_VIEW_X)&&((i0+4) < WORLD_SCREEN_W)&&(j0 >= 4)&&((j0+4) < WORLD_SCREEN_H)){

				smoke_sprite_blit8(BACKBUFFER, RS_X(i0+0x5c), RS_Y(j0-4), RACE_SMOKE_BPK+RS2(0x40)*((car_state_list[current_car_idx].DustRightTimer[n]-1)/4));
			}

			car_state_list[current_car_idx].DustRightTimer[n] += frame_tick_delta;
			if((int)car_state_list[current_car_idx].DustRightTimer[n] > 0xc) car_state_list[current_car_idx].DustRightTimer[n] = 0;
		}
	}
}
