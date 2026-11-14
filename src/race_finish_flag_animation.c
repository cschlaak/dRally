#include "drally.h"


// FINISH LINE FLAG
void race_finish_flag_animation(void){

	int 	frame, j;
	

	if((int)(finish_flag_y-frame_tick_delta) <= 0){

		finish_flag_y = 0;
	}
	else {
	
		finish_flag_y -= frame_tick_delta;
	}

	// GEN_FLA_BPK is now native (RS_X(80) x RS_Y(60)/frame, 80x60 classic).
	// finish_flag_y stays classic-scale internally (see
	// race_finish_flag_init.c) and is scaled together with the classic base
	// column 0x150 here.
	frame = (int)(finish_flag_wave_pos+0x8000)>>0x10;

	__BYTE__* s = GEN_FLA_BPK + RS2(0x12c0) * frame;
	__BYTE__* d = BACKBUFFER + RS_X(0x150 + finish_flag_y);
	j = RS_Y(60);
	do {
		memcpy(d, s, RS_X(80));
		s += RS_X(80);
		d += RACE_BB_STRIDE;
	} while (--j);

	finish_flag_wave_pos += panel_tick_fixed;
	frame = (int)(finish_flag_wave_pos+0x8000)>>0x10;

	if(frame > 0x3f) finish_flag_wave_pos = 0;
}
