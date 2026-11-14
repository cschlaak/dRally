#include "drally.h"
#include "drally_structs_free.h"



// TAB SWITCH
void race_tab_status_panel(void){

	car_state_t *	car_state_list;
	int n;


	car_state_list = racers;


	frame_tick_delta = getCounter(3) - prev_frame_tick;
	prev_frame_tick = getCounter(3);
	panel_tick_fixed = frame_tick_delta << 15;

	if ((int)getCounter(1) > 0xbe) {

		if (car_state_list[MY_CAR_IDX].Finished == 0) {

			lap_best_ticks += frame_tick_delta;
			lap_prev_ticks += frame_tick_delta;
			n = lap_best_ticks / 70;
			race_total_minutes = n / 60;
			race_total_seconds = n % 60;
			lap_best_hundredths = (int)(1.42 * (double)(int)(lap_best_ticks % 70));
			n = lap_prev_ticks / 70;
			LAP_PREVIOUS_MIN = n / 60;
			LAP_PREVIOUS_SEC = n % 60;
			LAP_PREVIOUS_100 = (int)(1.42 * (double)(int)(lap_prev_ticks % 70));
		}
	}

	race_hud_topleft_box_draw();
}
