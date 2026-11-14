#include "drally.h"
#include "net_transport.h"


// CTRL+ALT+DEL, or the window closed, during a race. The network first:
// multiplayer_net_disconnect() frees its pages, which dRally_System_clean()
// (all memory) would leave dangling -- in a network race that crashed here.
void race_emergency_exit_handler(void){

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) multiplayer_net_disconnect();
	net_transport_disconnect();		// (and stop a relay this game runs)
#endif

	dRally_System_clean();
	__VGA3_SETMODE();
	printf("DEATH RALLY Exit: window closed or CTRL+ALT+DEL pressed.\n");
	exit(0x70);
}
