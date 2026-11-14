#include "drally.h"
#include "drally_structs_free.h"
#include "netpage.h"
#include "multiplayer_cpu.h"

#define RACER_STATE_PACKET_SIZE	0x13



// The 0x13-byte racer state packet of a car, see racer_state_packet_apply.c.
static void racer_state_packet_build(__BYTE__ * packet, int car_idx){

	car_state_t * 	car;
	int 			pos, n;

	car = &racers[car_idx];
	n = 0;

	packet[n++] = 0xfe;
	packet[n++] = (__BYTE__)car_idx;
	packet[n++] = (int)car_params[car_idx].Health>>4;
	packet[n++] = (int)car_params[car_idx].Health>>0xc;
	packet[n++] = (int)car_params[car_idx].Turbo>>0xa;
	packet[n++] = (int)car_params[car_idx].Ammo>>0xa;
	packet[n++] = car_params[car_idx].MoneyPickups;
	packet[n++] = (__BYTE__)((car->Lap<<4)+(car->Finished<<3));	// lap in the high nibble, finished flag in bit 3
	packet[n++] = car->LapSegment;
	// positions as 16-bit ints, high byte first
	pos = (int)(double)car->XLocation;
	packet[n++] = pos>>8;
	packet[n++] = pos;
	pos = (int)(double)car->YLocation;
	packet[n++] = pos>>8;
	packet[n++] = pos;
	pos = (int)(double)car->PrevX;
	packet[n++] = pos>>8;
	packet[n++] = pos;
	pos = (int)(double)car->PrevY;
	packet[n++] = pos>>8;
	packet[n++] = pos;
	packet[n++] = car->ImgIndex;
	packet[n++] = 0xff;
}

void race_multiplayer_state_send_init(void){

	NetPage * 		page;
	__BYTE__ 		packet[RACER_STATE_PACKET_SIZE];
	int 			n, car_idx;


	page = net_send_page;

	if((int)getCounter(3) >= (int)mp_next_send_tick){

		racer_state_packet_build(packet, MY_CAR_IDX);
		n = -1;
		while(++n < RACER_STATE_PACKET_SIZE) npg_writeb(page, packet[n]);

		// the host: its CPU cars' and second player's too, each on its own sub-stream
		car_idx = -1;
		while(++car_idx < NUM_OF_CARS){

			if(multiplayer_host_car_here(car_idx)){

				racer_state_packet_build(packet, car_idx);
				multiplayer_cpu_send(car_idx, packet, RACER_STATE_PACKET_SIZE);
			}
		}

		race_input_send_active = 1;
		multiplayer_net_flush_send_buffer();
		
		if((int)race_input_send_count > 0){
		
			race_input_capture();
			race_input_send_count = 0;
		}

		race_input_send_active = 0;

		mp_next_send_tick = getCounter(3)+1;	// (serial/modem links sent every 2nd/3rd tick)
	}
}
