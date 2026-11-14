#include "drally.h"
#include "net_transport.h"
#include "drally_structs_fixed.h"


void menu_network_connection_toggle(void){

	__DWORD__ 	saved_color;
	char 		chat_line[0x96];
	racer_t *	racers;
	racer_t *	player_racer;
	int 		player_idx;

	racers = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racers[player_idx];

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){


		dRChatbox_push(strcat(strcat(strcpy(chat_line, "-- "), player_racer->name), " has left from Death Rally."), 0);
		netpage_packet_write(chat_line, 0x64, 6);
		dRChatbox_push("", 0);

		panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
		chatbox_render_minimized();
		VESA101_PRESENTSCREEN();
		multiplayer_net_disconnect();
		net_transport_disconnect();		// leave the relay (and stop it, if this game runs it)
		strcpy(menu_row_labels[2][0], "Initialize A New Game");
		menu_row_enabled[0][0] = 1;
		strcpy(menu_row_labels[2][1], "Join An Existing Game");
		menu_row_enabled[2][0] = 0;	// Initialize A New Game -- disabled again until reconnected
		menu_row_enabled[2][1] = 0;	// Join An Existing Game -- likewise
		menu_row_enabled[2][2] = 1;	// Network Connection
		MULTIPLAYER_ACTIVE = 0;
		CONNECTION_TYPE = 0;
		strcpy(menu_row_labels[2][2], "Network Connection");
		racers_roster_initialize();
		menu_box_draw(2, 1);
		VESA101_PRESENTSCREEN();
		player_racer_idx = 0x13;
	}
	else {
#endif // DR_MULTIPLAYER
		menu_box_draw(2, 0);

		if(player_profile_setup_dialog_run(0) != 0){

			CONNECTION_TYPE = 2;
			mp_net_session_id = 0;
			saved_color = player_racer->color;
			racers_roster_initialize();
			player_racer->color = saved_color;
			palette_upload_full();

			if(multiplayer_connection_setup() != 0) strcpy(menu_row_labels[2][2], "Disconnect Network");
		}
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER
}
