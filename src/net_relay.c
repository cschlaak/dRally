#include <enet/enet.h>
#include <stdio.h>
#include <string.h>

#include "net_relay.h"

/*
	See net_relay.h. Message format (net_transport.c): channel (2 bytes,
	big-endian), sender id (10 bytes), payload. The relay doesn't care about
	channels -- it overwrites the sender id with the sender's real one and
	sends the message to every other player; each game keeps the messages on
	the channel it listens to.

	A player's id is the game's old IPX address format (4-byte network,
	6-byte node): network 0.0.0.1, node = the player's IPv4 address and port
	as the relay sees them (the RFC 1234 "IPX over IP" idea the original
	IPX-over-UDP relay used) -- unique per player and never all zero, which
	the lobby code uses for "no player".
*/

#define ID_SIZE			10
#define HEADER_SIZE		(2+ID_SIZE)

typedef struct relay_player_s {
	ENetPeer *		peer;
	unsigned char 	id[ID_SIZE];
} relay_player_t;

static ENetHost *		relay_host;
static ENetSocket 		relay_discovery = ENET_SOCKET_NULL;
static unsigned short 	relay_port;
static relay_player_t 	relay_players[NET_RELAY_MAX_PLAYERS];

static void relay_id_of(const ENetAddress * address, unsigned char * id){

	memset(id, 0, ID_SIZE);
	id[3] = 1;
	memcpy(id+4, &address->host, 4);				// ENet keeps the IPv4 address in network order...
	net_put16(address->port, id+8);				// ...and the port in host order
}

static void relay_player_join(ENetPeer * peer){

	unsigned char 	reg[HEADER_SIZE+ID_SIZE];
	ENetPacket *	packet;
	int 			n;

	n = -1;
	while(++n < NET_RELAY_MAX_PLAYERS){

		if(relay_players[n].peer == NULL){

			relay_players[n].peer = peer;
			relay_id_of(&peer->address, relay_players[n].id);
			peer->data = &relay_players[n];
			enet_peer_timeout(peer, 32, 10000, 30000);

			// tell the player its id
			memset(reg, 0, sizeof(reg));
			net_put16(NET_RELAY_REGISTRATION, reg);
			memcpy(reg+HEADER_SIZE, relay_players[n].id, ID_SIZE);

			if((packet = enet_packet_create(reg, sizeof(reg), ENET_PACKET_FLAG_RELIABLE)) != NULL){

				if(enet_peer_send(peer, 0, packet) != 0) enet_packet_destroy(packet);
			}

			printf("[relay] player joined from %u.%u.%u.%u:%u\n", relay_players[n].id[4], relay_players[n].id[5], relay_players[n].id[6], relay_players[n].id[7], (unsigned)peer->address.port);
			return;
		}
	}

	printf("[relay] full, refusing a player\n");
	enet_peer_disconnect_now(peer, 0);
}

static void relay_player_leave(ENetPeer * peer){

	relay_player_t *	player;

	if((player = (relay_player_t *)peer->data) != NULL){

		player->peer = NULL;
		peer->data = NULL;
		printf("[relay] player left\n");
	}
}

// Passes one message on to every other player, with the sender's id.
static void relay_forward(ENetPeer * sender, const unsigned char * data, size_t len){

	relay_player_t *	from;
	ENetPacket *		packet;
	int 				n, sent;

	from = (relay_player_t *)sender->data;

	if((from == NULL)||(len < HEADER_SIZE)) return;
	if(net_get16(data) == NET_RELAY_REGISTRATION) return;	// relay-to-player only

	if((packet = enet_packet_create(data, len, ENET_PACKET_FLAG_RELIABLE)) == NULL) return;

	memcpy(packet->data+2, from->id, ID_SIZE);

	sent = 0;
	n = -1;
	while(++n < NET_RELAY_MAX_PLAYERS){

		if((relay_players[n].peer == NULL)||(relay_players[n].peer == sender)) continue;
		if(enet_peer_send(relay_players[n].peer, 0, packet) == 0) sent++;
	}

	if(sent == 0) enet_packet_destroy(packet);	// otherwise ENet frees it after the last send
}

static void relay_answer_discovery(void){

	unsigned char 	query[0x40], reply[0x20];
	ENetAddress 	from;
	ENetBuffer 		in, out;
	int 			len, reply_len;

	if(relay_discovery == ENET_SOCKET_NULL) return;

	in.data = query;
	in.dataLength = sizeof(query);

	while((len = enet_socket_receive(relay_discovery, &from, &in, 1)) > 0){

		if((len != (int)strlen(NET_RELAY_DISCOVERY_QUERY))||(memcmp(query, NET_RELAY_DISCOVERY_QUERY, len) != 0)) continue;

		reply_len = (int)strlen(NET_RELAY_DISCOVERY_REPLY);
		memcpy(reply, NET_RELAY_DISCOVERY_REPLY, reply_len);
		net_put16(relay_port, reply+reply_len);
		out.data = reply;
		out.dataLength = reply_len+2;
		enet_socket_send(relay_discovery, &from, &out, 1);
	}
}

int net_relay_open(unsigned short port){

	ENetAddress 	address;

	if(enet_initialize() != 0) return 0;

	address.host = ENET_HOST_ANY;
	address.port = port;

	if((relay_host = enet_host_create(&address, NET_RELAY_MAX_PLAYERS, 1, 0, 0)) == NULL){

		enet_deinitialize();
		return 0;	// port in use -- e.g. another relay already runs on this machine
	}

	relay_port = port;
	memset(relay_players, 0, sizeof(relay_players));

	// LAN discovery (optional: without it, players need SERVER= in NETWORK.INI)
	address.port = (enet_uint16)(port+1);

	if((relay_discovery = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM)) != ENET_SOCKET_NULL){

		enet_socket_set_option(relay_discovery, ENET_SOCKOPT_NONBLOCK, 1);

		if(enet_socket_bind(relay_discovery, &address) < 0){

			enet_socket_destroy(relay_discovery);
			relay_discovery = ENET_SOCKET_NULL;
		}
	}

	if(relay_discovery == ENET_SOCKET_NULL) printf("[relay] LAN discovery unavailable (UDP port %u in use?)\n", (unsigned)(port+1));

	printf("[relay] running on UDP port %u (LAN discovery on %u)\n", (unsigned)port, (unsigned)(port+1));

	return 1;
}

void net_relay_service(int timeout_ms){

	ENetEvent 	event;
	int 		result;

	if(relay_host == NULL) return;

	relay_answer_discovery();

	result = enet_host_service(relay_host, &event, timeout_ms);

	while(result > 0){

		switch(event.type){
		case ENET_EVENT_TYPE_CONNECT:
			relay_player_join(event.peer);
			break;
		case ENET_EVENT_TYPE_RECEIVE:
			relay_forward(event.peer, event.packet->data, event.packet->dataLength);
			enet_packet_destroy(event.packet);
			break;
		case ENET_EVENT_TYPE_DISCONNECT:
			relay_player_leave(event.peer);
			break;
		default:
			break;
		}

		result = enet_host_check_events(relay_host, &event);
	}

	enet_host_flush(relay_host);
}

void net_relay_close(void){

	int 	n;

	if(relay_host == NULL) return;

	n = -1;
	while(++n < NET_RELAY_MAX_PLAYERS) if(relay_players[n].peer) enet_peer_disconnect_now(relay_players[n].peer, 0);

	enet_host_destroy(relay_host);
	relay_host = NULL;

	if(relay_discovery != ENET_SOCKET_NULL) enet_socket_destroy(relay_discovery);
	relay_discovery = ENET_SOCKET_NULL;

	enet_deinitialize();
	printf("[relay] stopped\n");
}

