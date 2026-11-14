#include "drally.h"
#include "net_transport.h"


// "Network Connection": connects to the relay named in NETWORK.INI (by
// default found on the LAN, or started in this game -- see
// net_transport_connect()). 1 on success.
__DWORD__ multiplayer_net_connect(void){

	char 	server[0x100];
	int 	port;

	network_config_read(server, sizeof(server), &port);
	printf("[dRally.Network] Connecting (SERVER=%s, PORT=%d)\n", server, port);

	return net_transport_connect(server, port);
}
