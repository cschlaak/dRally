#include "drally.h"
#include "netpage.h"

static __DWORD__ mp_sync_timeout_tick = 0;



// Packets: 0xd3 (or 0xc5 = host's "all present" answer), type, players ready,
// 4-byte session timestamp (LE), payload_size bytes of payload, 0xff.
// Returns the number of players gathered so far, or 0xff once complete.
__DWORD__ multiplayer_wait_all_players(__DWORD__ packet_type, __DWORD__ expected_players, __POINTER__ payload, int payload_size){

	__DWORD__	timestamp, earliest, others, count, deadline;
	__DWORD__	timed_out, known;
	int 		n;


	npg_writeb(net_send_page, 0xd3);
	npg_writeb(net_send_page, packet_type);
	npg_writeb(net_send_page, mp_sync_players_ready);
	npg_writeb(net_send_page, (__BYTE__)mp_session_timestamp);
	npg_writeb(net_send_page, mp_session_timestamp>>8);
	npg_writeb(net_send_page, mp_session_timestamp>>0x10);
	npg_writeb(net_send_page, mp_session_timestamp>>0x18);

	n = -1;
	while(++n < payload_size) npg_writeb(net_send_page, payload[n]);

	npg_writeb(net_send_page, 0xff);
	multiplayer_net_receive();

	if(mp_sync_players_ready != expected_players){

		// collect 0xd3 announcements of players not seen yet
		if(npg_done(net_recv_page)) return mp_sync_players_ready;

		while(1){

			if(mp_sync_players_ready == expected_players) return mp_sync_players_ready;
			if(npg_stopb(net_recv_page, 0xd3)) break;
			if(npg_done(net_recv_page)) return mp_sync_players_ready;
		}

		mp_sync_timeout_tick = __GET_TIMER_TICKS();

		timed_out = 0;
		while(1){

			if((npg_peekb(net_recv_page, payload_size+7) == 0xff)||(timed_out != 0)){

				if(timed_out != 1){
						
					if(npg_peekb(net_recv_page, 1) != packet_type){

						npg_skipb(net_recv_page, payload_size+8);
					}
					else {
							
						timestamp = npg_peekb(net_recv_page, 3);
						timestamp += (npg_peekb(net_recv_page, 4)<<8);
						timestamp += (npg_peekb(net_recv_page, 5)<<0x10);
						timestamp += (npg_peekb(net_recv_page, 6)<<0x18);
						known = 0;

						n = -1;
						while(++n < 4){
							
							if(timestamp == net_player_timestamps[n]) known = 1;
						}

						if(known == 0){

							net_player_timestamps[mp_sync_players_ready] = timestamp;

							n = -1;
							while(++n < payload_size){

								net_sync_payloads[(mp_sync_players_ready<<0xa)+n] = npg_peekb(net_recv_page, n+7);
							}

							mp_sync_players_ready++;
						}

						n = -1;
						while(++n < 4){

							if(timestamp == net_player_timestamps[n]){

								net_recv_player_ids[n] = npg_peekb(net_recv_page, 2);
								break;
							}
						}

						n = -1;
						while(++n < (payload_size+8)) npg_override(net_recv_page, 0);
					}
				}

				if(npg_done(net_recv_page)) return mp_sync_players_ready;

				while(1){

					if(mp_sync_players_ready == expected_players) return mp_sync_players_ready;
					if(npg_stopb(net_recv_page, 0xd3)) break;
					if(npg_done(net_recv_page)) return mp_sync_players_ready;
				}

				mp_sync_timeout_tick = __GET_TIMER_TICKS();
				timed_out = 0;
			}
			else {

				multiplayer_net_receive();
				
				// packet incomplete for 5 ticks: drop its first byte and rescan
				if((mp_sync_timeout_tick+5) <= __GET_TIMER_TICKS()){
						
					timed_out = 1;
					npg_skipb(net_recv_page, 1);
				}
			}
		} // w
	}
	else {

		// everyone is here: the player with the lowest timestamp is the host
		earliest = net_player_timestamps[0];

		n = 0;
		while(++n < mp_sync_players_ready){
		
			if((int)earliest > (int)net_player_timestamps[n]) earliest = net_player_timestamps[n];
		}

        if(earliest == mp_session_timestamp){

			others = 0;
			count = mp_sync_players_ready;

			n = -1;
			while(++n < (int)count){

				if(mp_session_timestamp != net_player_timestamps[n]){
				
					net_recv_player_ids[n] = mp_sync_players_ready;
					if(mp_sync_players_ready != 0) others++;
				}
			}

			count--;

			if(others == count){

				deadline = __GET_TIMER_TICKS()+2;
				while(deadline > __GET_TIMER_TICKS());

				npg_writeb(net_send_page, 0xc5);
				npg_writeb(net_send_page, packet_type);
				npg_writeb(net_send_page, mp_sync_players_ready);
				npg_writeb(net_send_page, (__BYTE__)mp_session_timestamp);
				npg_writeb(net_send_page, mp_session_timestamp>>8);
				npg_writeb(net_send_page, mp_session_timestamp>>0x10);
				npg_writeb(net_send_page, mp_session_timestamp>>0x18);

				n = -1;
				while(++n < payload_size) npg_writeb(net_send_page, payload[n]);

				npg_writeb(net_send_page, 0xff);
				multiplayer_net_receive();
				return 0xff;
			}

			return mp_sync_players_ready;
		}

		// not the host: wait for its 0xc5 answer
		while(1){

			if(npg_done(net_recv_page)) return mp_sync_players_ready;
			if(npg_stopb(net_recv_page, 0xc5)) break;
		}

		mp_sync_timeout_tick = __GET_TIMER_TICKS();

		timed_out = 0;
		while(1){

			if((npg_peekb(net_recv_page, payload_size+7) == 0xff)||(timed_out != 0)){

				if(timed_out != 1){

					if(npg_peekb(net_recv_page, 1)  != packet_type){

						npg_skipb(net_recv_page, payload_size+8);
					}
					else {

						n = -1;
						while(++n < (payload_size+8)) npg_override(net_recv_page, 0);

						return 0xff;
					}
				}

				while(1){

					if(npg_done(net_recv_page)) return mp_sync_players_ready;
					if(npg_stopb(net_recv_page, 0xc5)) break;
				}

				mp_sync_timeout_tick = __GET_TIMER_TICKS();
				timed_out = 0;
			}
			else {

				multiplayer_net_receive();

				if((mp_sync_timeout_tick+5) <= __GET_TIMER_TICKS()){

					timed_out = 1;
					npg_skipb(net_recv_page, 1);
				}
			}
		}
	}
}
