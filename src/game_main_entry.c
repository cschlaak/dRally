#include "drally.h"
#include "race_loose_assets.h"


#if defined(DR_MULTIPLAYER)
#include "drally_structs_fixed.h"
#endif // DR_MULTIPLAYER


void game_init(void){

	char 	buffer[0x96];

#if defined(DR_MULTIPLAYER)
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;
    __DWORD__   packet_type;
#endif // DR_MULTIPLAYER

	{
		int n = -1;
		while(++n < 3) EXTRA_LOCAL_PLAYER_CAR_IDX[n] = -1;	// no local 2nd/3rd/4th player (race_prepare_to_race.c sets the host's second one in a network race)
	}
	cdrom_ini_read();		// read CDROM.INI
	memory_requirements_check();		// "check" available memory
	asset_integrity_check();		// check assets
	race_loose_assets_prepare();	// race graphics as editable files, extracted from the .BPAs on the first start
	mp_channel_base = 0;
	memset(story_quote_shown, 0, 0x13);
	story_quotes_shown_count = 0;
	racers_roster_initialize();
	CONFIG_READ();
    dRally_Sound_init(CONFIG_SOUND_TYPE||!(CONFIG_SOUND_IRQ||CONFIG_SOUND_DMA||CONFIG_SOUND_ADDR)); 
	ctrlaltdel_handler = &emergency_exit_cleanup;
	config_start_count++;
	CONFIG_WRITE();
	printf("\nLoading music & effects, please wait...\n");
	intro_animation_play_startup();	// play intro

	menu_main();

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		racer_list = racers_table;
		player_idx = player_racer_idx;
		player_racer = &racer_list[player_idx];
		packet_type = 6;
		strcat(strcat(strcpy(buffer, "-- "), player_racer->name), " has left from Death Rally.");

		if(strcmp((char *)(menu_row_labels[2][1]), "Abort Current Game") == 0){

			netpage_packet_write(buffer, 0x64, 0x14);
			strcat(strcat(strcpy(buffer, "-- "), player_racer->name), " aborted current netgame.");
		}

		netpage_packet_write(buffer, 0x64, packet_type);
		multiplayer_net_disconnect();
		MULTIPLAYER_ACTIVE = 0;
		CONNECTION_TYPE = 0;
	}
#endif

	palette_and_music_fade_out();
	CONFIG_WRITE();
	menu_assets_free_common();
	menu_assets_free_gameplay();
	menu_assets_free_race();
	menu_assets_free_race_prep();
	
    dRally_Sound_release(); 
}
