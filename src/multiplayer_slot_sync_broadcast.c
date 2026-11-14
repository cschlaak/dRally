#include "drally.h"
#include "netpage.h"



void multiplayer_slot_sync_broadcast(void){

	__POINTER__ 	vp[4];


	memset(net_player_ids, 0, 0xa);
	memset(net_player_ids+0xa, 0, 0xa);
	memset(net_player_ids+0x14, 0, 0xa);
	memset(net_player_ids+0x1e, 0, 0xa);
	net_recv_page->write_p = 0;
	net_recv_page->read_p = 0;
	vp[0] = net_player_ids+0xa*racer_slot_order[0];
	vp[1] = net_player_ids+0xa*racer_slot_order[1];
	vp[2] = net_player_ids+0xa*racer_slot_order[2];
	vp[3] = net_player_ids+0xa*racer_slot_order[3];
	multiplayer_sync_state_init();

	while(1){

		multiplayer_wait_for_tick(2);
		if(multiplayer_wait_all_players(1, mp_player_count, net_local_id, 0xa) == 0xff) break;	// (the players, not the CPU cars)
	}

	multiplayer_sync_payloads_collect(0xa, vp);
	net_recv_page->write_p = 0;
	net_recv_page->read_p = 0;
	net_player_recv_pages[0]->write_p = 0;
	net_player_recv_pages[0]->read_p = 0;
	net_player_recv_pages[1]->write_p = 0;
	net_player_recv_pages[1]->read_p = 0;
	net_player_recv_pages[2]->write_p = 0;
	net_player_recv_pages[2]->read_p = 0;
	net_player_recv_pages[3]->write_p = 0;
	net_player_recv_pages[3]->read_p = 0;
	return;
}
