#include "drally.h"



void multiplayer_error_exit(void){

	menu_assets_free_common();
	menu_assets_free_gameplay();
	menu_assets_free_race();
	menu_assets_free_race_prep();
	dRally_Sound_release();
	dRally_System_clean();
	__VGA3_SETMODE();

	switch(MP_ERROR){
	case 0x64:
		printf("DEATH RALLY MP-ERROR: Not enough low memory available. About 570k needed!\n");
		break;
	case 0x65:
		printf("DEATH RALLY MP-ERROR: Connection to the network relay lost!\n");
		break;
	default:
		printf("DEATH RALLY MP-ERROR: Unknown error!\n");
		break;
	}

	printf("Please consult DRHELP.EXE for more information on how to resolve this problem.\n");
	exit(0x70);
}
