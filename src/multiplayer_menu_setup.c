#include "drally.h"

void multiplayer_menu_setup_apply(void){

#if defined(DR_MULTIPLAYER)
	__DWORD__ 	prev_session_id;
#endif // DR_MULTIPLAYER

	// index 2 (Network Connection) is the only connection method left, so it
	// just stays enabled whenever it's the active one.
	menu_row_enabled[2][2] = (CONNECTION_TYPE == 2);
	menu_boxes[2].row_i = 0;
	multiplayer_in_game = 1;
	strcpy(menu_row_labels[2][0], "Initialize A New Game");
	strcpy(menu_row_labels[2][1], "Join An Existing Game");

	if(chat_new_message_flag != 0){

		menu_box_draw(2, 1);
		multiplayer_in_game = 0;
		racers_roster_initialize();
		VESA101_PRESENTSCREEN();
	}

	if(CONNECTION_TYPE == 2){

#if defined(DR_MULTIPLAYER)
		multiplayer_net_disconnect();
		prev_session_id = mp_net_session_id;
		mp_net_session_id = 0;

		if(multiplayer_net_init() == 0) multiplayer_error_exit();

		if(MULTIPLAYER_ACTIVE != 0){

			if(CONNECTION_TYPE == 2){
			
				system_exit_callback_clear();
			}
		}

		if(MULTIPLAYER_ACTIVE != 0){
	
			if(CONNECTION_TYPE == 2){
			
				multiplayer_net_broadcast_state(0, prev_session_id);
			}
		}
#endif // DR_MULTIPLAYER
	}

#if defined(DR_MULTIPLAYER)
	MULTIPLAYER_ACTIVE = 1;
#endif // DR_MULTIPLAYER
}
