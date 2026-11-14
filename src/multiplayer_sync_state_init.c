#include "drally.h"
#include "netpage.h"



void multiplayer_sync_state_init(void){

	int 	m, n;

	n = -1;
	while(++n < 10) net_player_timestamps[n] = 0;
	net_player_timestamps[0] = mp_session_timestamp;
	
	mp_sync_players_ready = 1;

	n = -1;
	while(++n < 5){

		m = -1;
		while(++m < 0x400){

			net_sync_payloads[(n<<0xa)+m] = 0;
		}
	}

	memset(net_recv_player_ids, 0, 0xa);
	npg_zero(net_send_page);
	multiplayer_net_receive();
	npg_zero(net_recv_page);
}
