#include <enet/enet.h>		// before SDL.h: it brings in winsock2.h, which must precede windows.h
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>

#include "net_transport.h"
#include "net_relay.h"

/*
	See net_transport.h. Wire format (also net_relay.c), one ENet packet each,
	channel 0, reliable:

		+0	channel		2 bytes, big-endian
		+2	sender id	NET_PLAYER_ID_SIZE bytes (filled in by the relay)
		+12	payload

	Right after connecting, the relay sends a NET_RELAY_REGISTRATION message
	whose payload is our player id.

	The connection is serviced by its own thread (service_thread), all the
	time: the game only polls the network on some screens, and an ENet peer
	that goes unserviced (no acknowledgements) for several seconds is dropped
	-- e.g. on the post-race screens. The thread queues the messages for our
	channel; the game takes them from that queue (net_transport_receive()) and
	sends through the same lock. The relay, when this game runs it, has a
	thread of its own with its own data (net_relay.c).
*/

#define NET_HEADER_SIZE		(2+NET_PLAYER_ID_SIZE)
#define NET_QUEUE_LIMIT		8192	// messages; far more than a game ever leaves unread

typedef struct queued_message_s {
	struct queued_message_s *	next;
	int 						len;
	int 						sub;		// sub-stream, 0 = the channel itself
	__BYTE__ 					sender[NET_PLAYER_ID_SIZE];
	__BYTE__ 					data[1];
} queued_message_t;

static int 					initialized;
static ENetHost *			client_host;
static ENetPeer *			relay_peer;
static SDL_AtomicInt 		connected;
static __BYTE__ 			local_id[NET_PLAYER_ID_SIZE];

// shared with the service thread, under lock
static SDL_Mutex *			lock;
static __WORD__ 			listen_channel;
static queued_message_t *	queue_head;
static queued_message_t *	queue_tail;
static int 					queue_count;

static SDL_Thread *			service_thread;
static SDL_AtomicInt 		service_running;

static SDL_Thread *			relay_thread;
static SDL_AtomicInt 		relay_running;


// ---- the relay, when this game runs it ----

static int relay_thread_function(void * data){

	while(SDL_GetAtomicInt(&relay_running)) net_relay_service(5);

	return 0;
}

// Runs the relay in this game, on its own thread. Fails quietly if the port
// is taken -- then another relay already runs on this machine.
static int relay_start(int port){

	if(relay_thread) return 1;
	if(!net_relay_open((unsigned short)port)) return 0;

	SDL_SetAtomicInt(&relay_running, 1);

	if((relay_thread = SDL_CreateThread(relay_thread_function, "net relay", NULL)) == NULL){

		net_relay_close();
		return 0;
	}

	printf("[dRally.Network] Hosting the relay for this network game -- leaving network play ends it for everybody\n");
	return 1;
}

static void relay_stop(void){

	if(relay_thread == NULL) return;

	SDL_SetAtomicInt(&relay_running, 0);
	SDL_WaitThread(relay_thread, NULL);
	relay_thread = NULL;
	net_relay_close();
}

// Asks the LAN (and this machine) for a running relay, for up to wait_ms.
static int relay_discover(int port, char * host, size_t host_size, int * found_port, int wait_ms){

	const char *	query = NET_RELAY_DISCOVERY_QUERY;
	const char *	expect = NET_RELAY_DISCOVERY_REPLY;
	ENetSocket 		sock;
	ENetAddress 	local, to, from;
	ENetBuffer 		buffer;
	enet_uint32 	condition;
	__BYTE__ 		reply[0x40];
	Uint32 			start, resent;
	int 			len, found;

	if((sock = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM)) == ENET_SOCKET_NULL) return 0;

	local.host = ENET_HOST_ANY;
	local.port = 0;
	enet_socket_bind(sock, &local);
	enet_socket_set_option(sock, ENET_SOCKOPT_NONBLOCK, 1);
	enet_socket_set_option(sock, ENET_SOCKOPT_BROADCAST, 1);

	found = 0;
	start = (Uint32)SDL_GetTicks();
	resent = start-1000;

	while(!found&&(((Uint32)SDL_GetTicks()-start) < (Uint32)wait_ms)){

		if(((Uint32)SDL_GetTicks()-resent) >= 250){	// (re)ask every 250 ms, the LAN and this machine

			buffer.data = (void *)query;
			buffer.dataLength = strlen(query);
			to.port = (enet_uint16)(port+1);
			to.host = ENET_HOST_BROADCAST;
			enet_socket_send(sock, &to, &buffer, 1);
			enet_address_set_host_ip(&to, "127.0.0.1");
			enet_socket_send(sock, &to, &buffer, 1);
			resent = (Uint32)SDL_GetTicks();
		}

		condition = ENET_SOCKET_WAIT_RECEIVE;
		enet_socket_wait(sock, &condition, 50);

		buffer.data = reply;
		buffer.dataLength = sizeof(reply);

		while((len = enet_socket_receive(sock, &from, &buffer, 1)) > 0){

			if((len == (int)strlen(expect)+2)&&(memcmp(reply, expect, strlen(expect)) == 0)){

				snprintf(host, host_size, "%u.%u.%u.%u", ((__BYTE__ *)&from.host)[0], ((__BYTE__ *)&from.host)[1], ((__BYTE__ *)&from.host)[2], ((__BYTE__ *)&from.host)[3]);
				*found_port = net_get16(reply+strlen(expect));
				found = 1;
				break;
			}
		}
	}

	enet_socket_destroy(sock);
	return found;
}


// ---- the message queue (call with lock held) ----

static void queue_clear(void){

	queued_message_t *	next;

	while(queue_head){

		next = queue_head->next;
		free(queue_head);
		queue_head = next;
	}

	queue_tail = NULL;
	queue_count = 0;
}

static void queue_push(const __BYTE__ * packet, int len){

	queued_message_t *	message;

	if(queue_count >= NET_QUEUE_LIMIT) return;
	if((message = (queued_message_t *)malloc(sizeof(queued_message_t)+len)) == NULL) return;

	message->next = NULL;
	message->len = len;
	message->sub = (net_get16(packet)&NET_CHANNEL_SUB_MASK)>>8;
	memcpy(message->sender, packet+2, NET_PLAYER_ID_SIZE);
	memcpy(message->data, packet+NET_HEADER_SIZE, len);

	if(queue_tail) queue_tail->next = message;
	else queue_head = message;
	queue_tail = message;
	queue_count++;
}


// ---- the service thread ----

static int service_thread_function(void * data){

	ENetEvent 	event;
	int 		len;

	while(SDL_GetAtomicInt(&service_running)){

		SDL_LockMutex(lock);

		while(SDL_GetAtomicInt(&connected)&&(enet_host_service(client_host, &event, 0) > 0)){

			if(event.type == ENET_EVENT_TYPE_RECEIVE){

				len = (int)event.packet->dataLength-NET_HEADER_SIZE;

				// only our channel and its sub-streams (others: another game, or the lobby)
				if((len >= 0)&&(listen_channel != 0)&&((net_get16(event.packet->data)&~NET_CHANNEL_SUB_MASK) == listen_channel)) queue_push(event.packet->data, len);

				enet_packet_destroy(event.packet);
			}
			else if(event.type == ENET_EVENT_TYPE_DISCONNECT){

				printf("[dRally.Network] Connection to the relay lost\n");
				SDL_SetAtomicInt(&connected, 0);
			}
		}

		SDL_UnlockMutex(lock);
		SDL_Delay(2);
	}

	return 0;
}


// ---- the connection ----

static int connect_to(const char * server, int port){

	ENetAddress 	address;
	ENetEvent 		event;
	Uint32 			start;
	int 			link_up, registered;

	if(enet_address_set_host(&address, server) != 0){

		printf("[dRally.Network] Can't resolve the relay address %s\n", server);
		return 0;
	}

	address.port = (enet_uint16)port;

	if((client_host = enet_host_create(NULL, 1, 1, 0, 0)) == NULL) return 0;

	if((relay_peer = enet_host_connect(client_host, &address, 1, 0)) == NULL){

		enet_host_destroy(client_host);
		client_host = NULL;
		return 0;
	}

	// connect, then wait for the relay to tell us our player id
	link_up = registered = 0;
	start = (Uint32)SDL_GetTicks();

	while(!registered&&(((Uint32)SDL_GetTicks()-start) < 3000)){

		if(enet_host_service(client_host, &event, 50) <= 0) continue;

		if(event.type == ENET_EVENT_TYPE_CONNECT){

			link_up = 1;
			enet_peer_timeout(relay_peer, 32, 10000, 30000);
		}
		else if(event.type == ENET_EVENT_TYPE_RECEIVE){

			if((event.packet->dataLength == NET_HEADER_SIZE+NET_PLAYER_ID_SIZE)&&(net_get16(event.packet->data) == NET_RELAY_REGISTRATION)){

				memcpy(local_id, event.packet->data+NET_HEADER_SIZE, NET_PLAYER_ID_SIZE);
				registered = 1;
			}

			enet_packet_destroy(event.packet);
		}
		else if(event.type == ENET_EVENT_TYPE_DISCONNECT){

			break;
		}
	}

	if(!registered){

		printf("[dRally.Network] %s the relay at %s:%d%s\n", link_up ? "No answer from" : "Could not connect to", server, port, link_up ? "" : " -- is it running there, and is the UDP port open?");
		enet_host_destroy(client_host);
		client_host = NULL;
		relay_peer = NULL;
		return 0;
	}

	SDL_SetAtomicInt(&connected, 1);

	SDL_SetAtomicInt(&service_running, 1);
	if((service_thread = SDL_CreateThread(service_thread_function, "net service", NULL)) == NULL){

		printf("[dRally.Network] Can't start the network thread\n");
		SDL_SetAtomicInt(&service_running, 0);
		SDL_SetAtomicInt(&connected, 0);
		enet_host_destroy(client_host);
		client_host = NULL;
		relay_peer = NULL;
		return 0;
	}

	printf("[dRally.Network] Connected to the relay at %s:%d\n", server, port);
	return 1;
}

/*
	server "auto": the relay found on the LAN, or else one started in this
	game (after asking the LAN once more, after a random pause, so that two
	players starting at the same moment don't both start one);
	"localhost"/"127.0.0.1": this machine's relay, started in this game unless
	another one runs here already; anything else: the relay at that address.
*/
int net_transport_connect(const char * server, int port){

	char 	host[0x100];
	int 	found_port;

	if(SDL_GetAtomicInt(&connected)) return 1;

	net_transport_disconnect();	// leftovers of a lost connection

	if(enet_initialize() != 0){

		printf("[dRally.Network] Network init failed\n");
		return 0;
	}

	initialized = 1;

	if(lock == NULL) lock = SDL_CreateMutex();
	listen_channel = 0;
	snprintf(host, sizeof(host), "%s", server);

	if(SDL_strcasecmp(host, "auto") == 0){

		if(relay_discover(port, host, sizeof(host), &found_port, 1000)||relay_discover(port, host, sizeof(host), &found_port, 200+((Uint32)SDL_GetTicks()%500))){

			printf("[dRally.Network] Found a relay on the LAN at %s:%d\n", host, found_port);
			port = found_port;
		}
		else {

			printf("[dRally.Network] No relay found on the LAN, starting one here\n");
			relay_start(port);
			snprintf(host, sizeof(host), "127.0.0.1");
		}
	}
	else if((SDL_strcasecmp(host, "localhost") == 0)||(strcmp(host, "127.0.0.1") == 0)){

		relay_start(port);
	}

	if(connect_to(host, port)) return 1;

	net_transport_disconnect();
	return 0;
}

// Leaves the relay (and stops it, if this game runs it).
void net_transport_disconnect(void){

	if(service_thread){

		SDL_SetAtomicInt(&service_running, 0);
		SDL_WaitThread(service_thread, NULL);
		service_thread = NULL;
	}

	if(client_host){

		// tell the relay at once, so the others know we left
		if(SDL_GetAtomicInt(&connected)) enet_peer_disconnect_now(relay_peer, 0);
		enet_host_destroy(client_host);
		client_host = NULL;
		relay_peer = NULL;
		printf("[dRally.Network] Disconnected\n");
	}

	SDL_SetAtomicInt(&connected, 0);

	if(lock){

		SDL_LockMutex(lock);
		queue_clear();
		SDL_UnlockMutex(lock);
	}

	relay_stop();

	if(initialized){

		enet_deinitialize();
		initialized = 0;
	}
}

int net_transport_connected(void){

	return SDL_GetAtomicInt(&connected);
}

void net_transport_local_id(__BYTE__ * id){

	memcpy(id, local_id, NET_PLAYER_ID_SIZE);
}

// Messages for the old channel still queued are dropped (as the IPX
// version's receive buffers were cancelled on a session switch).
void net_transport_listen(__WORD__ channel){

	if(lock == NULL) return;

	SDL_LockMutex(lock);
	listen_channel = channel;
	queue_clear();
	SDL_UnlockMutex(lock);
}

int net_transport_send(__WORD__ channel, const void * data, int len){

	ENetPacket *	packet;
	int 			sent;

	if(!SDL_GetAtomicInt(&connected)) return 0;

	if((packet = enet_packet_create(NULL, NET_HEADER_SIZE+len, ENET_PACKET_FLAG_RELIABLE)) == NULL) return 0;

	net_put16(channel, packet->data);
	memcpy(packet->data+2, local_id, NET_PLAYER_ID_SIZE);	// (the relay sets it anyway)
	memcpy(packet->data+NET_HEADER_SIZE, data, len);

	SDL_LockMutex(lock);

	sent = (enet_peer_send(relay_peer, 0, packet) == 0);
	if(sent) enet_host_flush(client_host);	// right away, for the race's lockstep
	else enet_packet_destroy(packet);

	SDL_UnlockMutex(lock);

	return sent;
}

int net_transport_receive_sub(__BYTE__ * sender_id, int * sub, __BYTE__ * buf, int maxlen){

	queued_message_t *	message;
	int 				len;

	if(lock == NULL) return 0;

	len = 0;
	SDL_LockMutex(lock);

	while(queue_head&&(len == 0)){

		message = queue_head;
		queue_head = message->next;
		if(queue_head == NULL) queue_tail = NULL;
		queue_count--;

		if(message->len <= maxlen){

			memcpy(sender_id, message->sender, NET_PLAYER_ID_SIZE);
			memcpy(buf, message->data, message->len);
			*sub = message->sub;
			len = message->len;
		}

		free(message);	// (an oversized one is skipped)
	}

	SDL_UnlockMutex(lock);
	return len;
}

// Sub-stream messages are dropped here: only a race reads those.
int net_transport_receive(__BYTE__ * sender_id, __BYTE__ * buf, int maxlen){

	int 	len, sub;

	while(((len = net_transport_receive_sub(sender_id, &sub, buf, maxlen)) > 0)&&(sub != 0));

	return len;
}
