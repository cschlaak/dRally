#include "drally.h"
#include "drally_structs_free.h"


// MACHINE GUNS EFFECTS 
void race_machine_gun_effects(void){

	int 			i, j, n, m;
	__BYTE__ 		px;
	car_state_t * 	car_state_list;



	car_state_list = racers;

	if((int)car_state_list[current_car_idx].ShotFrame2 > 0){

		n = WORLD_VIEW_X+car_state_list[current_car_idx].ShotX2-TRX_VIEWPORT_TL_X;
		m = car_state_list[current_car_idx].ShotY2-TRX_VIEWPORT_TL_Y;

		if(n >= WORLD_VIEW_X){

			if(((n+0x8) < WORLD_SCREEN_W)&&(m >= 0)){
					
				if((m+0x8) < WORLD_SCREEN_H){
					
					// RACE_SHOTS_BPK is now native (RS_X(8) x RS_Y(8)/frame, 8x8 classic). n
					// already has WORLD_VIEW_X folded in, so scaling
					// n as a whole scales both parts together.
					__BYTE__* s = RACE_SHOTS_BPK + RS2(0x40) * (car_state_list[current_car_idx].ShotFrame2 - 1);
					__BYTE__* d = BACKBUFFER + RS_X(n) + RACE_BB_STRIDE * RS_Y(m) + RACE_BB_MARGIN;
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
			}
		}

		car_state_list[current_car_idx].ShotFrame2 = 0;
	}

	if((int)car_state_list[current_car_idx].ShotFrame1 > 0){

		n = WORLD_VIEW_X+car_state_list[current_car_idx].ShotX1-TRX_VIEWPORT_TL_X;
		car_state_list[current_car_idx].ShotX2 = car_state_list[current_car_idx].ShotX1;
		m = car_state_list[current_car_idx].ShotY1-TRX_VIEWPORT_TL_Y;
		car_state_list[current_car_idx].ShotY2 = car_state_list[current_car_idx].ShotY1;

		if(n >= WORLD_VIEW_X){

			if(((n+0x8) < WORLD_SCREEN_W)&&(m >= 0)){

				if((m+0x8) < WORLD_SCREEN_H){

					__BYTE__* s = RACE_SHOTS_BPK + RS2(0x40) * (car_state_list[current_car_idx].ShotFrame1 - 1);
					__BYTE__* d = BACKBUFFER + RS_X(n) + RACE_BB_STRIDE * RS_Y(m) + RACE_BB_MARGIN;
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
			}
		}

		car_state_list[current_car_idx].ShotFrame2 = 1+car_state_list[current_car_idx].ShotFrame1;
		car_state_list[current_car_idx].ShotFrame1 = 0;
	}

	if((int)car_state_list[current_car_idx].ShotFrame0 > 0){

		n = WORLD_VIEW_X+car_state_list[current_car_idx].ShotX0-TRX_VIEWPORT_TL_X;
		car_state_list[current_car_idx].ShotX1 = car_state_list[current_car_idx].ShotX0;
		m = car_state_list[current_car_idx].ShotY0-TRX_VIEWPORT_TL_Y;
		car_state_list[current_car_idx].ShotY1 = car_state_list[current_car_idx].ShotY0;

		if(n >= WORLD_VIEW_X){

			if(((n+0x8) < WORLD_SCREEN_W)&&(m >= 0)){

				if((m+0x8) < WORLD_SCREEN_H){

					__BYTE__* s = RACE_SHOTS_BPK + RS2(0x40) * (car_state_list[current_car_idx].ShotFrame0 - 1);
					__BYTE__* d = BACKBUFFER + RS_X(n) + RACE_BB_STRIDE * RS_Y(m) + RACE_BB_MARGIN;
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
			}
		}

		car_state_list[current_car_idx].ShotFrame1 = 1+car_state_list[current_car_idx].ShotFrame0;
		car_state_list[current_car_idx].ShotFrame0 = 0;
	}
}
