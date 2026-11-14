#include "drally.h"
#include "drmemory.h"
#include "netpage.h"
#include "net_transport.h"


// Ends the current session (multiplayer_net_init()). The connection itself
// stays up -- joining or hosting a game switches sessions this way;
// "Disconnect Network" and quitting the game close it (net_transport_disconnect()).
void multiplayer_net_disconnect(void){

    int     n;

    if(CONNECTION_TYPE == 2){

		net_transport_listen(0);
		dRMemory_free(net_local_id);
		dRMemory_free(net_send_buf);
    }

	dRMemory_free((__POINTER__)net_send_page);
    dRMemory_free((__POINTER__)net_recv_page);

    n = -1;
    while(++n < 4) dRMemory_free((__POINTER__)net_player_recv_pages[n]);
}
