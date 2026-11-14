#include "drally.h"
#include "multiplayer_cpu.h"
#include "netpage.h"



/*
	The receiving half of the network race's abort question ("someone is about
	to abort the race", race_pause_dialog_hide()): did any player answer with
	answer_byte (0x62 = abort, 0x63 = go on)? The answer is the byte sent 10
	times in a row (netpage_write_repeated_byte()). Looks at each player's race
	receive page, at the last ten 10-byte windows before its write position;
	a window with exactly 9 matching bytes counts (the original's check: the
	write position itself plus the 9 bytes before it) and is cleared, so it
	is taken only once. 1 if found.

	Written from the original's assembly; it was an unimplemented stub
	under the misleading name car_usage_streak_clear, so pressing ESC in a
	network race ended the game.
*/
__DWORD__ multiplayer_answer_received(__DWORD__ answer_byte){

	NetPage *	page;
	int 		player, window, n, matches;

	if(MULTIPLAYER_ACTIVE == 0) return 0;

	multiplayer_net_receive_packets();

	player = -1;
	while(++player < NUM_OF_CARS){

		if(multiplayer_host_car(player)) continue;	// (only network players answer: not CPU cars, not the host's second player)

		page = net_player_recv_pages[player];

		window = -1;
		while(++window < 10){

			matches = 0;

			n = -1;
			while(++n < 10) if(page->data[(page->write_p-10*window-n)&0xfff] == (__BYTE__)answer_byte) matches++;

			if(matches == 9){

				n = -1;
				while(++n < 10) page->data[(page->write_p-10*window-n)&0xfff] = 0;

				return 1;
			}
		}
	}

	return 0;
}
