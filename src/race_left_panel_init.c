#include "drally.h"
#include "drmath.h"
#include "drally_structs_free.h"


static int race_panel_round_fixed(double dval){
// death rally correct
	return ((double)(dval-(int)dval) < 0.5) ? (int)dval : (int)(1.0+dval);
}

// IN RACE LEFT PANEL
void race_left_panel_init(void){

	double 	dval, rad, dsin, dcos;
	int 	n;
	car_state_t * 	car_state_list;


	car_state_list = racers;

	prev_frame_tick = getCounter(3);
	frame_tick_delta = 0;

	n = -1;
	rad = 180.0/dR_PI;
	while(++n < 162){

		dval = (double)(n+11)/rad;
		dcos = dRMath_cos(dval);
		dsin = dRMath_sin(dval);

		// Native gauge arc: the classic radii/center (25/26, (30,27)) scaled
		// by RACE_SCALE_X/_Y before rounding, so the gauge fills the native panel
		// at full precision -- see race_left_panel_render.c's SPEEDMETER
		// block for the matching native hub reference point.
		track_panel_y_pos[n] = race_panel_round_fixed((double)RACE_SCALE_Y*(-25.0*dsin))+RS_Y(27);
		track_panel_x_pos[n] = race_panel_round_fixed((double)RACE_SCALE_X*(-26.0*dcos-dsin))+RS_X(30);
	}

	panel_car_slots[0] = MY_CAR_IDX;
	n = -1;
	if(MY_CAR_IDX == ++n) n++;
	panel_car_slots[1] = n;
	if(MY_CAR_IDX == ++n) n++;
	panel_car_slots[2] = n;
	if(MY_CAR_IDX == ++n) n++;
	panel_car_slots[3] = n;

	panel_car_positions[0] = car_state_list[panel_car_slots[0]].Position;
	panel_car_positions[1] = car_state_list[panel_car_slots[1]].Position;
	panel_car_positions[2] = car_state_list[panel_car_slots[2]].Position;
	panel_car_positions[3] = car_state_list[panel_car_slots[3]].Position;
	panel_car_y_offsets[0] = 7*(panel_car_positions[0]-1);
	panel_car_y_offsets[1] = 7*(panel_car_positions[1]-1);
	panel_car_y_offsets[2] = 7*(panel_car_positions[2]-1);
	panel_car_y_offsets[3] = 7*(panel_car_positions[3]-1);
	panel_car_y_fixed[0] = 0x10000*panel_car_y_offsets[0];
	panel_car_y_fixed[1] = 0x10000*panel_car_y_offsets[1];
	panel_car_y_fixed[2] = 0x10000*panel_car_y_offsets[2];
	panel_car_y_fixed[3] = 0x10000*panel_car_y_offsets[3];
	panel_car_scroll[0] = 0;
	panel_car_scroll[1] = 0;
	panel_car_scroll[2] = 0;
	panel_car_scroll[3] = 0;
}
