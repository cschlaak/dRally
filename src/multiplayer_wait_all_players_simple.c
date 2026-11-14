#include "drally.h"


__DWORD__ multiplayer_wait_all_players_simple(__DWORD__ packet_type, __DWORD__ expected_players){

	return multiplayer_wait_all_players(packet_type, expected_players, 0, 0);
}
