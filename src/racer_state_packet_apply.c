#include "drally.h"
#include "drally_structs_free.h"


static void racer_state_packet_apply(void){

	__DWORD__ 		lap_flags;
	car_state_t * 	car_state_list;

	car_state_list = racers;

	if(mp_state_packet_ready != 0){

		if(racer_state_packet[0x12] == 0xff){

			car_params[current_car_idx].Health = racer_state_packet[2];
			car_params[current_car_idx].Health = racer_state_packet[2]+0x100*racer_state_packet[3];
			car_params[current_car_idx].Turbo = racer_state_packet[4];
			car_params[current_car_idx].Health = 0x10*(racer_state_packet[2]+0x100*racer_state_packet[3]);
			car_params[current_car_idx].Ammo = racer_state_packet[5];
			car_params[current_car_idx].Ammo = 0x400*racer_state_packet[5];
			car_params[current_car_idx].Turbo = 0x400*racer_state_packet[4];
			car_params[current_car_idx].MoneyPickups = racer_state_packet[6];

			lap_flags = racer_state_packet[7];	// lap in the high nibble, finished flag in bit 3
			car_state_list[current_car_idx].Lap = ((int)lap_flags>>4)&0xff;
			car_state_list[current_car_idx].Finished = ((int)lap_flags>>3)&0x01;
			car_state_list[current_car_idx].LapSegment = racer_state_packet[8];
			car_state_list[current_car_idx].XLocation = (float)((double)racer_state_packet[0xa]+(double)(float)(256.0*(double)racer_state_packet[9]));
			car_state_list[current_car_idx].YLocation = (float)((double)racer_state_packet[0xc]+(double)(float)(256.0*(double)racer_state_packet[0xb]));
			car_state_list[current_car_idx].PrevX = (float)((double)racer_state_packet[0xe]+(double)(float)(256.0*(double)racer_state_packet[0xd]));
			car_state_list[current_car_idx].PrevY = (float)((double)racer_state_packet[0x10]+(double)(float)(256.0*(double)racer_state_packet[0xf]));
			car_state_list[current_car_idx].ImgIndex = racer_state_packet[0x11];
			car_state_list[current_car_idx].Direction = (float)(3.75*(double)racer_state_packet[0x11]);
			car_state_list[current_car_idx].ImgOffset = sizeof(car_spins_t)*current_car_idx+sizeof(img40x40)*racer_state_packet[0x11];
		}
	}
}

void racer_state_packet_apply_for_car(int car_index){

	current_car_idx = car_index;
	racer_state_packet_apply();
}
