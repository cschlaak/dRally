#include "drally.h"
#include "sfx.h"
#include "drally_structs_free.h"


void race_start_lights_countdown(void){

	int 			j;
	car_state_t *	car_state_list;


	car_state_list = racers;

	if(((int)getCounter(1) > 0xa)&&((int)getCounter(1) <= 0x82)){

		if(race_started_flag == 0){

			dRally_Sound_pushEffect(2, SFX_GET_READY, 0, 0x10000, 0x50000, 0x8000);
			race_started_flag = 1;
		}

		if((int)(start_lights_anim_y-frame_tick_delta) <= 0){

			start_lights_anim_y = 0;
		}
		else {
		
			start_lights_anim_y -= frame_tick_delta;
		}

		// GEN_LAM_BPK is now native (RS_X(80) x RS_Y(60)/frame, 80x60 classic).
		// start_lights_anim_y stays classic-scale (see
		// race_finish_flag_init.c), scaled here at the point of use.
		__BYTE__* s = GEN_LAM_BPK;
		__BYTE__* d = BACKBUFFER + RS_X(0x150 + start_lights_anim_y);
		j = RS_Y(60);
		do {
			memcpy(d, s, RS_X(80));
			s += RS_X(80);
			d += RACE_BB_STRIDE;
		} while (--j);
	}

	if((int)getCounter(1) > 0xbe){
	
		if(race_phase == 1){

#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0){
			
				multiplayer_race_sync_start(1);
				netpage_reset_all();
				race_running_flag = 1;
			}
#endif // DR_MULTIPLAYER

			mp_next_send_tick = 0;
			prev_frame_tick = 0;
			resetCounter(3);
			resetCounter(5);
			resetCounter(2);
			car_state_list[MY_CAR_IDX].ActionFlags_r = 0;
			car_state_list[MY_CAR_IDX].ActionFlags_i = 0;
			dRally_Sound_pushEffect(0x5, SFX_BEEP, 0, 0x10000, 0x28000, 0x8000);
		}

		if((int)(start_lights_anim_y+frame_tick_delta) > 0x50){

			start_lights_anim_y = 0x50;
		}
		else {

			start_lights_anim_y += 2*frame_tick_delta;
		}

		__BYTE__* s = GEN_LAM_BPK + 2*RS2(0x12c0);
		__BYTE__* d = BACKBUFFER + RS_X(0x150 + start_lights_anim_y);
		j = RS_Y(60);
		do {
			memcpy(d, s, RS_X(80));
			s += RS_X(80);
			d += RACE_BB_STRIDE;
		} while (--j);

		race_phase = 2;
	}

	if(((int)getCounter(1) > 0x82)&&((int)getCounter(1) <= 0xbe)){

		if(race_phase == 0){

#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) multiplayer_slot_sync_broadcast();
#endif // DR_MULTIPLAYER

			dRally_Sound_pushEffect(0x5, SFX_BEEP, 0, 0x10000, 0x20000, 0x8000);
		}

		race_phase = 1;

		__BYTE__* s = GEN_LAM_BPK + RS2(0x12c0);
		__BYTE__* d = BACKBUFFER + RS_X(0x150 + start_lights_anim_y);
		j = RS_Y(60);
		do {
			memcpy(d, s, RS_X(80));
			s += RS_X(80);
			d += RACE_BB_STRIDE;
		} while (--j);
	}
}
