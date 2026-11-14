#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drmath.h"
#include "sfx.h"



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

// MINES: dropping (fire-mine control) and running over them. mines_state[]
// (counter 6 entries, 0x10 bytes each): +0 x, +4 y, +8 explosion frame
// (-1 = still lying on the track), +0xc (race_mines_auxiliary.c).
void race_mines_logic(void){

	int 			i, j, n, k;
	int 			dx, dy, vol;
	int 			mine_x, mine_y, too_close;
	__BYTE__ 		px;
	car_param_t * 	car_param_list;
	car_state_t * 	car_state_list;


	car_param_list = car_params;
	car_state_list = racers;
	n = current_car_idx;

	if((int)car_state_list[n].MineCooldown > 0) car_state_list[n].MineCooldown--;

	if((int)car_param_list[n].Health > 0){

		if(car_state_list[n].Finished == 0){

			if((car_state_list[n].Ctrls[getCounter(4)]&0x40) != 0){

				if((int)car_param_list[n].Mines > 0){

					if((int)getCounter(1) > 0x1ae){

						if(car_state_list[n].MineCooldown == 0){

							if(((car_state_list[n].Ctrls[getCounter(4)]&2) == 0)||(( car_state_list[n].Ctrls[getCounter(4)]&0x40) == 0)){

								car_state_list[n].MineCooldown = 0x32;

								// drop point: 2.3 x __10 behind the car (top-left of the 8x8 mine)
								dx = round_nearest_int(2.3*dRMath_sin((double)car_state_list[n].Direction*LOC_PI/180.0)*(double)car_param_list[n].TurnBias);
								mine_x = (int)((double)dx+(double)car_state_list[n].XLocation-4.0);
								dy = round_nearest_int(2.3*dRMath_cos((double)car_state_list[n].Direction*LOC_PI/180.0)*LOC_83*(double)car_param_list[n].TurnBias);
								mine_y = (int)((double)dy+(double)car_state_list[n].YLocation-4.0);

								// no new mine on top of an existing one
								k = getCounter(6);
								too_close = 0;
								i = -1;
								while(++i < k){

									if(dRMath_abs_i(mines_state[i].x-mine_x-4) < 8){

										if(dRMath_abs_i(mines_state[i].y-mine_y-4) < 8) too_close = 1;
									}
								}

								if(too_close == 0){

									if(n != MY_CAR_IDX){

										dx = (int)(car_state_list[n].XLocation-car_state_list[MY_CAR_IDX].XLocation);
										dy = (int)(car_state_list[n].YLocation-car_state_list[MY_CAR_IDX].YLocation);
										vol = 0x10000-75*dRMath_magnitude2_i(dx, dy);
			
										if(vol > 0x1000){

											dRally_Sound_pushEffect(4, SFX_MINE, 0, vol, 0x21000, 0x8000);	// DROPPING MINE
										}
									}
									else {

										dRally_Sound_pushEffect(4, SFX_MINE, 0, 0x9000, 0x21000, 0x8000);	// DROPPING MINE
									}

									k = getCounter(6);
									mines_state[k].x = mine_x+0x4;
									mines_state[k].y = mine_y+0x4;
									setCounter(6, getCounter(6)+1);

									// RACE_MINES1A_BPK is now native (RS_X(8) x RS_Y(8), 8x8
									// classic) -- full native footprint at the scaled base
									// position on the native TRX_IMA -- see
									// race_track_surface_marks.c for the same treatment.
									__BYTE__* s = RACE_MINES1A_BPK;
									__BYTE__* d = TRX_IMA + RS_X(TRX_WIDTH) * RS_Y(mine_y) + RS_X(mine_x);
									int stride = RS_X(TRX_WIDTH) - RS_X(8);
									j = RS_Y(8);
									do {
										i = RS_X(8);
										do {
											if ((px = *s++) != 0) *d = px;
											d++;
										} while (--i);
										d += stride;
									} while (--j);

									car_param_list[n].Mines--;
								}
							}
						}
					}
				}
			}
		}
	}

	k = 0;

	if((int)getCounter(6) > 0){

		while(1){

			dx = (int)(double)car_state_list[n].XLocation-mines_state[k].x;
			dy = (int)(double)car_state_list[n].YLocation-mines_state[k].y;

			// within 20 units and over a solid pixel of the car sprite
			if((dRMath_abs_i(dx) < 0x14)&&(dRMath_abs_i(dy) < 0x14)){

				if(car_sprite_pixel(car_state_list[n].ImgOffset, dy+0x14, dx+0x14) > 3){

					if(mines_state[k].Blast == -1){

						// RACE_BLOWI_BPK is now native (RS_X(16) x RS_Y(16)/frame,
						// 16x16 classic) -- frame 5 (the scorch mark) is a
						// full native footprint on the native TRX_IMA, at
						// the scaled classic base position.
						__BYTE__* s = RACE_BLOWI_BPK + 5*RS2(0x100);
						__BYTE__* d = TRX_IMA + RS_X(mines_state[k].x) + RS_X(TRX_WIDTH) * RS_Y(mines_state[k].y - 8) - RS_X(8);
						int stride = RS_X(TRX_WIDTH) - RS_X(0x10);
						j = RS_Y(0x10);
						do {
							i = RS_X(0x10);
							do {
								if ((px = *s++) != 0) *d = px;
								d++;
							} while (--i);
							d += stride;
						} while (--j);

						// start the explosion animation (race_mines_auxiliary.c)
						mines_state[k].Blast = 0;

						if(car_state_list[n].Finished == 0) car_param_list[n].Health -= 0x14*(0x400-car_param_list[n].Armor);

						if((int)car_param_list[n].Health < 0) car_param_list[n].Health = 0;

						car_state_list[n].PushVX += (float)(0.5*(double)(int)(rand_watcom106()%3-1));
						car_state_list[n].PushVY += (float)(0.5*(double)(int)(rand_watcom106()%3-1));
						car_state_list[n].XLocation += (float)(int)(rand_watcom106()%11-5);
						car_state_list[n].YLocation += (float)(int)(rand_watcom106()%11-5);
						car_state_list[n].Spin = (float)(int)(rand_watcom106()%22-10);
						car_state_list[n].Speed *= -0.7f;

						if(n != MY_CAR_IDX){

							dx = (int)(car_state_list[n].XLocation-car_state_list[MY_CAR_IDX].XLocation);
							dy = (int)(car_state_list[n].YLocation-car_state_list[MY_CAR_IDX].YLocation);
							vol = 0x10000-75*dRMath_magnitude2_i(dx, dy);
			
							if(vol > 0x1000){

								dRally_Sound_pushEffect(4, SFX_MINE_EXPLOSION, 0, vol, 0x21000, 0x8000);	// MINE EXPLOSION
							}
						}
						else {

							dRally_Sound_pushEffect(4, SFX_MINE_EXPLOSION, 0, 0x9000, 0x21000, 0x8000);	// MINE EXPLOSION
						}
					}
				}
			}

			k++;
			if(k >= (int)getCounter(6)) break;
		}
	}

	return;
}
