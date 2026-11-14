#include "drally.h"
#include "netpage.h"

static __DWORD__ net_payload_size;
static __DWORD__ net_player_indices[10];
static __BYTE__ net_sort_swap_buf[0x400];


// Quicksort of net_player_timestamps[left..right] (signed), keeping
// net_player_indices[] and the 0x400-byte net_sync_payloads[] slots in step.
static void multiplayer_player_slots_sort(__DWORD__ left_index, __DWORD__ right_index){

	__DWORD__	tmpd, pivot, payload_size;
	int 		lo, i, j, n;


	payload_size = net_payload_size;
	lo = left_index;
	
	while(1){

		i = lo;
		j = right_index;
		pivot = net_player_timestamps[(lo+(int)right_index)/2];

		while(1){
		
			while((int)net_player_timestamps[i] < (int)pivot) i++;
			while((int)pivot < (int)net_player_timestamps[j]) j--;

			if(i <= j){

				tmpd = net_player_timestamps[i];
				net_player_timestamps[i] = net_player_timestamps[j];
				net_player_timestamps[j] = tmpd;

				tmpd = net_player_indices[i];
				net_player_indices[i] = net_player_indices[j];
				net_player_indices[j] = tmpd;

				n = -1;
				while(++n < (int)payload_size){
					
					net_sort_swap_buf[n] = net_sync_payloads[0x400*i+n];
					net_sync_payloads[0x400*i+n] = net_sync_payloads[0x400*j+n];
					net_sync_payloads[0x400*j+n] = net_sort_swap_buf[n];
				}

				i++;
				j--;
			}

			if(i >= j) break;
		}

		if(lo < j) multiplayer_player_slots_sort(lo, j);

		lo = i;
		if(lo >= (int)right_index) break;
	}
}

__DWORD__ multiplayer_sync_payloads_collect(__DWORD__ payload_size, __POINTER__ * payload_ptrs){

	int 	m, n, rslt;


	rslt = 0;
	net_payload_size = payload_size;

	n = -1;
	while(++n < 0xa) net_player_indices[n] = n;

	multiplayer_player_slots_sort(0, mp_sync_players_ready-1);

	n = -1;
	while(++n < mp_sync_players_ready){

		if(net_player_timestamps[n] != mp_session_timestamp){

			m = -1;
			while(++m < (int)payload_size) payload_ptrs[n][m] = net_sync_payloads[m+(n<<0xa)];
		}
		else{

			rslt = n;
		}
	}

	net_recv_page->write_p = 0;
	net_recv_page->read_p = 0;

	return rslt;
}
