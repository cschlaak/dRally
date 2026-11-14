#include "drally.h"
#include "drally_structs_free.h"



// Mine explosions (counter 6 = number of entries in mines_state[], 0x10 bytes
// each: +0 x, +4 y, +8 explosion frame (-1 = not exploded yet), +0xc frame
// counter of the last frame step). Draws each explosion, advances it every 5
// frames and removes it once the animation is over.
void race_mines_auxiliary(void){

	__BYTE__ 	px;
	int 		i, j, n, k, x, y, last;


	n = 0;

	if((int)getCounter(6) > 0){

		while(1){

			if((int)mines_state[n].Blast != -1){

				x = WORLD_VIEW_X+mines_state[n].x-TRX_VIEWPORT_TL_X;
				y = mines_state[n].y-TRX_VIEWPORT_TL_Y;

				if((x >= 8)&&(x+8 < WORLD_SCREEN_W)&&(y >= 8)&&(y+8 < WORLD_SCREEN_H)&&(mines_state[n].Blast != 5)){

					// RACE_BLOWI_BPK is now native (RS_X(16) x RS_Y(16)/frame,
					// 16x16 classic). x/y stay classic-scale (clip tests
					// above unchanged), scaled here; classic column is
					// x+0x58 (0x60 margin - 8).
					__BYTE__* s = RACE_BLOWI_BPK + RS2(0x100) * mines_state[n].Blast;
					__BYTE__* d = BACKBUFFER + RACE_BB_STRIDE * RS_Y(y - 8) + RS_X(x + 0x58);
					j = RS_Y(16);
					do {
						i = RS_X(16);
						do {
							if ((px = *s++) != 0) *d = px;
							d++;
						} while (--i);
						d += RACE_BB_STRIDE - RS_X(16);
					} while (--j);
				}

				if(__GET_FRAME_COUNTER() >= mines_state[n].BlastTick+5){
				
					mines_state[n].Blast++;
					mines_state[n].BlastTick = __GET_FRAME_COUNTER();
				}

				if((int)mines_state[n].Blast > 5){

					// animation over: remove the entry, shifting the rest down
					last = getCounter(6)-1;
					k = n;
					mines_state[n].Blast = -1;

					while(k < last){

						mines_state[k].x = mines_state[k+1].x;
						mines_state[k].y = mines_state[k+1].y;
						mines_state[k].Blast = mines_state[k+1].Blast;
						k++;
					}

					decCounter(6);
					n--;
				}
			}

			n++;
			if(n >= (int)getCounter(6)) break;
		}
	}
}
