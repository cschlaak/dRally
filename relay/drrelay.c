/*
	drrelay -- standalone relay for dRally network games, e.g. on an always-on
	machine. Normally not needed: the first player to start network play runs
	the same relay inside their game (src/net_relay.c, started by
	net_transport_connect() in src/net_transport.c). Players point NETWORK.INI's
	SERVER= at this machine, or find it on the LAN automatically (SERVER=auto).

	usage: drrelay [udp port]      (default 8888, the game's default too;
	                                LAN discovery answers on port+1)
*/

#include <stdio.h>
#include <stdlib.h>

#include "../src/net_relay.h"

int main(int argc, char * argv[]){

	unsigned int 	port;

	setvbuf(stdout, NULL, _IONBF, 0);	// show joins at once, also when redirected to a log

	port = NET_RELAY_DEFAULT_PORT;
	if(argc > 1) port = (unsigned int)strtol(argv[1], NULL, 10);

	if(!net_relay_open((unsigned short)port)){

		printf("drrelay: can't run the relay on UDP port %u (in use, or no network)\n", port);
		if(port < 1024) printf("Try a port number above 1024.\n");
		return 1;
	}

	printf("drrelay: Ctrl+C to stop\n");

	while(1) net_relay_service(100);

	net_relay_close();
	return 0;
}
