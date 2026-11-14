#include "drally.h"
#include "drmemory.h"
#include "drally_structs_fixed.h"


#if defined(DR_MULTIPLAYER)
static void chat_message_push_and_refresh(__POINTER__ vp, int i){

	dRChatbox_push(vp, i);
	
	if(chatbox_render_enabled == 1){

		if(ChatMaximized){
					
			chatbox_render_maximized();
			VESA101_PRESENTSCREEN();
		}
		else {

			chatbox_render_minimized();
			VESA101_PRESENTBOTTOMSCREEN();
		}
	}
}
#endif // DR_MULTIPLAYER

void frame_tasks_and_multiplayer_poll(void){

	__BYTE__ 	packet[0x400];				// received chat/status text (payloads are < 0x100)
	__BYTE__ 	waiting_packet[0x100];		// packet 19: id of a racer waiting to join
	char 		buffer[0x64];
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;

	frame_palette_cycle_and_hotkeys();

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		racer_list = racers_table;
		player_idx = player_racer_idx;
		player_racer = &racer_list[player_idx];
		multiplayer_net_receive();

		if(netpage_packet_read(packet, 1)) chat_message_push_and_refresh(packet, 1);
		if(netpage_packet_read(packet, 6)) chat_message_push_and_refresh(packet, 0);

		if(netpage_packet_read(packet, 7)){

			netpage_packet_write(strcat(strcat(strcpy(buffer, "-- "), player_racer->name), " is currently on Death Rally."), 0x64, 8);
		}

		if(netpage_packet_read(packet, 20)){
		
			chat_message_push_and_refresh(packet, 0);
			multiplayer_menu_setup_apply();
			player_racer_idx = 0x13;
		}

		if(netpage_packet_read(waiting_packet, 19)){
		
			chat_message_push_and_refresh(strcat(strcat(strcpy(buffer, "-- "), racer_list[waiting_packet[0]].name), " is waiting for you to join the next race."), 0);
		}
	}
#endif // DR_MULTIPLAYER
}
