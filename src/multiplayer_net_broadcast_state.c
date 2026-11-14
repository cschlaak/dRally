#include "drally.h"
#include "net_transport.h"

static __DWORD__ mp_broadcast_delay_count = 0;


// Announces a game to the players in the lobby (the netgames browser):
// 0xb4 0xb5, player count-1, state, 2, 0xb6 0xb7 -- on the lobby channel,
// at most every 0x23rd call unless state_code is 0.
void multiplayer_net_broadcast_state(__DWORD__ state_code, __DWORD__ player_count){
#if defined(DR_MULTIPLAYER)
	__BYTE__ 	announcement[7];

	if((++mp_broadcast_delay_count <= 0x22)&&state_code) return;

	announcement[0] = 0xb4;		// 180
	announcement[1] = 0xb5;		// 181
	announcement[2] = --player_count;
	announcement[3] = state_code;
	announcement[4] = 2;
	announcement[5] = 0xb6;		// 182
	announcement[6] = 0xb7;		// 183

	net_transport_send(NET_CHANNEL_LOBBY+mp_channel_base, announcement, 7);

	mp_broadcast_delay_count = 0;
#endif // DR_MULTIPLAYER
}
