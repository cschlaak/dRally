#include "drally.h"
#include "drally_structs_free.h"


#define SPECTATORS spectators


void race_spectator_animate_render(void){

	__DWORD__ 	n, i, j;
	int 		row, clip_top, rows;
	__POINTER__ 	src;
	__POINTER__ 	dst;
	car_state_t * 	car_state_list;
	int xloc, yloc, frames;


	car_state_list = racers;
	xloc = (int)car_state_list[MY_CAR_IDX].XLocation;
	yloc = (int)car_state_list[MY_CAR_IDX].YLocation;
	frames = __GET_FRAME_COUNTER();

	n = -1;
	while(++n < 0x14){
		if(SPECTATORS[n].dead != 0){
			if((SPECTATORS[n].timestamp+5) <= (__DWORD__)frames){
				if(SPECTATORS[n].frame < 7){
					SPECTATORS[n].frame++;
					SPECTATORS[n].timestamp = frames;
				}
			}
		}
		else {
			if((SPECTATORS[n].timestamp+5) <= (__DWORD__)frames){
				if(SPECTATORS[n].z_mov == 0){
					if(SPECTATORS[n].frame < 2)	SPECTATORS[n].frame++;
					else 						SPECTATORS[n].z_mov = 1;
				}
				else if(SPECTATORS[n].z_mov == 1){
					if(SPECTATORS[n].frame > 0)	SPECTATORS[n].frame--;
					else						SPECTATORS[n].z_mov = 0;
				}
				SPECTATORS[n].timestamp = frames;
			}

			if(SPECTATORS[n].x > xloc){
				if(SPECTATORS[n].y > yloc) SPECTATORS[n].rot = 2*!track_is_reversed;
				else if(SPECTATORS[n].y < yloc) SPECTATORS[n].rot = 1+2*!!track_is_reversed;
			}
			else if(SPECTATORS[n].x < xloc){
				if(SPECTATORS[n].y > yloc) SPECTATORS[n].rot = 1+2*!track_is_reversed;
				else if(SPECTATORS[n].y < yloc) SPECTATORS[n].rot = 2*!!track_is_reversed;
			}
		}

		if((SPECTATORS[n].x > (int)(TRX_VIEWPORT_TL_X-0x10))&&(SPECTATORS[n].x < (int)(TRX_VIEWPORT_TL_X+WORLD_VIEW_W))){
			if((SPECTATORS[n].y > (int)(TRX_VIEWPORT_TL_Y-0x10))&&(SPECTATORS[n].y < (int)(TRX_VIEWPORT_TL_Y+WORLD_SCREEN_H))){
				if((SPECTATORS[n].x != 0)&&(SPECTATORS[n].y != 0)){

					// RACE_PEDESTR_BPK/RACE_SPLATX_BPK are now native (RS_X(16)
					// x RS_Y(16) per frame, 16x16 classic). row/clip_top and
					// the SPECTATORS[n].x-derived column stay classic-scale
					// (the world-space visibility test above is untouched),
					// scaled here at the point of use; the sprite-sheet
					// frame/type/rot offsets and the clip footprint below
					// are RS2()/RS_X()/RS_Y() of the classic ones.
					// clip the sprite rows above the top of the view
					row = SPECTATORS[n].y-TRX_VIEWPORT_TL_Y;
					clip_top = 0;
					if(row < 0){
						clip_top = -row;
						row = 0;
					}

					if(SPECTATORS[n].dead != 0){
						src = RACE_SPLATX_BPK[SPECTATORS[n].x%2]+RS2(0x100)*SPECTATORS[n].frame;
					}
					else {
						src = RACE_PEDESTR_BPK+RS2(0xc00)*SPECTATORS[n].type+RS2(0x300)*SPECTATORS[n].rot+RS2(0x100)*SPECTATORS[n].frame;
					}

					// row is still classic-scale here (only scaled below,
					// at the dst calculation) -- the threshold must stay
					// classic too, or this branch becomes unreachable and
					// bottom-edge clipping never fires, over-running the
					// last native row for spectators near the bottom.
					if(row <= WORLD_SCREEN_H-0x11){
						rows = RS_Y(0x10-clip_top);
						src = src+RS_X(0x10)*RS_Y(clip_top);
					}
					else {
						rows = RS_Y(WORLD_SCREEN_H-row);
					}

					dst = BACKBUFFER+RACE_BB_MARGIN+RACE_BB_STRIDE*RS_Y(row)+RS_X(SPECTATORS[n].x-TRX_VIEWPORT_TL_X+WORLD_VIEW_X);

					j = -1;
					while(++j < (__DWORD__)rows){
						i = -1;
						while(++i < RS_X(0x10)){

							if(src[0] != 0) dst[0] = src[0];
							src++;
							dst++;
						}
						dst += RACE_BB_STRIDE-RS_X(0x10);
					}
				}
			}
		}
	}
}
