#include "drally.h"



void multiplayer_race_sync_start(__DWORD__ sync_slot){

	__DWORD__	result;

	multiplayer_sync_state_init();

	// only the low byte of the result is checked
	do {
		multiplayer_wait_for_tick(2);
		result = multiplayer_wait_all_players_simple(sync_slot, mp_player_count);	// (the players, not the CPU cars)
	} while((result&0xff) != 0xff);

	multiplayer_sync_payloads_collect(0, 0);
	resetCounter(5);
	resetCounter(2);
	resetCounter(3);
	mp_next_send_tick = 0;
	prev_frame_tick = getCounter(3);
	return;
}
