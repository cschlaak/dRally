#include "drally.h"
#include "netpage.h"


void racer_state_packet_read(void){

	int 		n;

	n = -1;
	while(++n < 0x13) racer_state_packet[n] = npg_peekb(net_player_recv_pages[mp_recv_car_idx], n);

	n = -1;
	while(++n < 0x13) npg_override(net_player_recv_pages[mp_recv_car_idx], 0);

	mp_state_packet_ready = 1;
}
