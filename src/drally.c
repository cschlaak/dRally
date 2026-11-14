#include "drally.h"
#include "race_loose_assets.h"
#include "net_transport.h"
#include "drally_display.h"
#include <SDL3/SDL_main.h>		// main() -> the platform's entry point (WinMain), once, in this file


static void drally_print_version(void){

	printf("\nDeath Rally *** Full Version 1.1\n");
}

static void drally_ctrlaltdel_handler(void){

	__VGA3_SETMODE();
	printf("DEATH RALLY Exit: window closed or CTRL+ALT+DEL pressed.\n");
	exit(0x70);
}

int main(int argc, char * argv[]){

	// --extract-assets [--force]: (re)extract the race graphics into
	// assets/ and quit -- --force overwrites existing (edited) files
	if((argc > 1)&&(strcmp(argv[1], "--extract-assets") == 0)) return race_loose_extract_all((argc > 2)&&(strcmp(argv[2], "--force") == 0)) ? 0 : 1;

	dRally_System_init();
	dRally_Display_init();
	drally_print_version();
	system_game_state_set_with_exit_hook(70, 1);
	ctrlaltdel_handler = &drally_ctrlaltdel_handler;
	dRally_Keyboard_init();
	game_init();

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) multiplayer_net_disconnect();
	net_transport_disconnect();		// tell the relay we left (and stop it, if this game runs it)
#endif

	dRally_Sound_quit();
	dRally_Display_clean();
	dRally_System_clean();

	return 0;
}
