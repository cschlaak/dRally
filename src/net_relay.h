#ifndef __NET_RELAY_H
#define __NET_RELAY_H

/*
	The relay for network games (net_relay.c): every player's game connects to
	it over ENet (net_transport.c). It gives each player a player id and passes
	every message on to all other players, with the sender's id filled in. It
	also answers LAN discovery requests on port+1, so games on the LAN find it.

	Runs inside the game of whichever player starts network play first
	(net_transport.c, on its own thread), or standalone as drrelay
	(relay/drrelay.c). Not thread-safe: open, service and close must never run
	concurrently (the game opens it, then only its relay thread services it
	until that thread has been joined, then closes it).
*/

#define NET_RELAY_DEFAULT_PORT		8888
#define NET_RELAY_MAX_PLAYERS		8
#define NET_RELAY_REGISTRATION		0xffff				// message channel: "this is your player id"
#define NET_RELAY_DISCOVERY_QUERY	"DRALLY-RELAY?"
#define NET_RELAY_DISCOVERY_REPLY	"DRALLY-RELAY!"		// followed by the ENet port, 2 bytes big-endian

// Big-endian 16-bit message fields (the channel; the port in a discovery reply).
static inline void net_put16(unsigned short value, void * p){ ((unsigned char *)p)[0] = (unsigned char)(value>>8); ((unsigned char *)p)[1] = (unsigned char)value; }
static inline unsigned short net_get16(const void * p){ return (unsigned short)((((const unsigned char *)p)[0]<<8)|((const unsigned char *)p)[1]); }

int 	net_relay_open(unsigned short port);	// 1 on success (0: port in use / no network)
void 	net_relay_service(int timeout_ms);		// handles pending traffic, waiting up to timeout_ms
void 	net_relay_close(void);

#endif /* __NET_RELAY_H */
