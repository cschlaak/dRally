#include "drally.h"

__DWORD__ mp_net_session_id = 0;
__DWORD__ mp_channel_base = 0;

__BYTE__ mp_sync_players_ready = 1;
__DWORD__ mp_session_timestamp = 0;
__DWORD__ MP_ERROR = 0;
__DWORD__ mp_max_packet_size = 0x240;

__DWORD__ mp_cpu_count = 0;		// CPU cars in this network game: race slots mp_player_count.. (multiplayer_cpu_cars.c)
__BYTE__ mp_cpu_roster[3] = {0, 0, 0};	// their career roster entries (name_list index: name, face, colour)
__DWORD__ mp_cpu_host = 0;		// 1 on the machine that set up the game: it drives the CPU cars
__DWORD__ mp_local_count = 0;		// 1: the host has a second local player (WASD), ranked like a network player
__DWORD__ mp_local_racer_idx = 0;	// ... its racers_table record, which is its race slot
