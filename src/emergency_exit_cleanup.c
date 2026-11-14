#include "drally.h"
#include "net_transport.h"


void emergency_exit_cleanup(void){

	CONFIG_WRITE();
	menu_assets_free_common();
	menu_assets_free_gameplay();
	menu_assets_free_race();
	menu_assets_free_race_prep();
	dRally_Sound_release();

#if defined(DR_MULTIPLAYER)
    if(MULTIPLAYER_ACTIVE != 0) multiplayer_net_disconnect();
    net_transport_disconnect();		// (and stop a relay this game runs)
#endif // DR_MULTIPLAYER

    dRally_System_clean();
	__VGA3_SETMODE();
    printf("DEATH RALLY Exit: window closed or CTRL+ALT+DEL pressed.\n");
	exit(0x70); 
}
