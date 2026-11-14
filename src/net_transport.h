#ifndef __NET_TRANSPORT_H
#define __NET_TRANSPORT_H

/*
	Network play transport (net_transport.c): one reliable, ordered ENet
	connection to the relay (net_relay.c) that all players of a network game
	share. Replaced the original's Novell IPX driver calls (the DOS game ran on
	IPX; the game-level protocol on top -- netpage streams, lobby/race sync --
	is unchanged).

	Every message is sent to all other players and carries a channel number
	(the old IPX socket: NET_CHANNEL_LOBBY for game announcements, or one per
	game session) and the sender's 10-byte player id, assigned by the relay
	(the former IPX address, which the lobby still exchanges). A player only
	receives messages on the channel it listens to, and never its own.
	A channel has sub-streams (channel+NET_CHANNEL_SUB(n)): a network race's
	CPU cars, which the hosting player drives, each have their own.
	net_transport_receive() drops those; net_transport_receive_sub() returns them.
*/

#include "types.h"

#define NET_PLAYER_ID_SIZE		10
#define NET_CHANNEL_LOBBY		0x5000		// + session id: the game's channels (the old IPX socket numbers)
#define NET_CHANNEL_SUB_MASK	0x0f00		// sub-streams 1..15 of a channel: channel+NET_CHANNEL_SUB(n), see net_transport_receive_sub()
#define NET_CHANNEL_SUB(n)		((n)<<8)
#define NET_MAX_MESSAGE			1394		// payload bytes per message (the old IPX packet size)

int 	net_transport_connect(const char * server, int port);	// 1 = connected (see net_transport.c for "auto")
void 	net_transport_disconnect(void);
int 	net_transport_connected(void);

void 	net_transport_local_id(__BYTE__ * id);				// our player id, NET_PLAYER_ID_SIZE bytes
void 	net_transport_listen(__WORD__ channel);
int 	net_transport_send(__WORD__ channel, const void * data, int len);		// 1 on success
int 	net_transport_receive(__BYTE__ * sender_id, __BYTE__ * buf, int maxlen);	// next message on our channel: its length, 0 if none
int 	net_transport_receive_sub(__BYTE__ * sender_id, int * sub, __BYTE__ * buf, int maxlen);	// the same, but also the sub-streams' (sub: 0 = the channel itself)

#endif /* __NET_TRANSPORT_H */
