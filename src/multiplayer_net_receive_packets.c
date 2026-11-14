#include "drally.h"
#include "netpage.h"
#include "net_transport.h"


#define NET_RECEIVE_BATCH	0x10	// as multiplayer_net_receive()

// In a race: appends each player's messages to that player's page
// (net_player_recv_pages[slot]), the slot found by the sender id that
// multiplayer_slot_sync_broadcast() collected into net_player_ids -- and a
// CPU car's, which the host sends on sub-stream slot+1 (multiplayer_cpu_cars.c),
// to that car's page.
void multiplayer_net_receive_packets(void){

    __BYTE__    sender[NET_PLAYER_ID_SIZE];
    __BYTE__    message[NET_MAX_MESSAGE];
	int 	n, m, size, slot, sub;

	if(CONNECTION_TYPE == 2){

#if defined(DR_MULTIPLAYER)
		n = -1;
		while((++n < NET_RECEIVE_BATCH)&&((size = net_transport_receive_sub(sender, &sub, message, sizeof(message))) > 0)){

			slot = -1;

			if(sub != 0){

				if(sub <= 4) slot = sub-1;
			}
			else {

				m = -1;
				while(++m < 4) if(memcmp(net_player_ids+NET_PLAYER_ID_SIZE*m, sender, NET_PLAYER_ID_SIZE) == 0) slot = m;
			}

			// (the original used an uninitialised slot for unknown senders)
			if(slot < 0) continue;

			m = -1;
			while(++m < size) npg_writeb(net_player_recv_pages[slot], message[m]);
		}
#endif
	}
}
