#include "drally.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"
#include "multiplayer_cpu.h"




static void multiplayer_sync_wait_for_ack(__DWORD__ packet_type, __DWORD__ channel_id, __POINTER__ payload, __DWORD__ payload_size){

	int 	result_code, poll_modulo, poll_count;

	multiplayer_sync_state_init();
	result_code = 0;
	poll_count = 0;
	while(result_code != 0xff){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		poll_modulo = poll_count%10;

		if(poll_modulo == 1) result_code = multiplayer_wait_all_players(packet_type, channel_id, payload, payload_size);

		poll_count++;
	}
}


void multiplayer_joined_game_setup_apply(int StartingMoney){

	__POINTER__ 	racer_ptrs[4];
	__BYTE__ 		racers_payload[MP_RACERS_PAYLOAD_SIZE];
	const cardata_t * 	cdp;
	racer_t * 		racer_list;
	racer_t * 		current_racer;
	racer_t * 		local_racer;
	int 			selected_idx;
	int 			local_idx;
	int 			n;
	char 			last_line[0x96];


	racer_list = racers_table;
	cdp = car_data_table;


	menu_row_enabled[0][0] = 0;
	menu_row_enabled[2][0] = 1;	// Initialize A New Game
	menu_row_enabled[2][1] = 1;	// Join An Existing Game
	menu_row_enabled[2][2] = 0;	// Network Connection -- can't toggle it while already joined to a game
	strcpy(menu_row_labels[2][0], "Continue Current Game");
	menu_boxes[2].row_i = 0;
	strcpy(menu_row_labels[2][1], "Abort Current Game");
	career_progress_gate_update();

	multiplayer_sync_wait_for_ack(4, mp_player_count, 0, 0);
	player_race_slot = multiplayer_sync_payloads_collect(0, 0);
	selected_idx = player_race_slot;
	local_idx = player_racer_idx;
	current_racer = &racer_list[selected_idx];
	local_racer = &racer_list[local_idx];

	if(selected_idx != local_idx) memcpy(current_racer, local_racer, sizeof(racer_t));

	player_racer_idx = selected_idx;
	race_series_idx = 0;
	multiplayer_in_game = 0;
	race_count_in_series = 0;
	inconceivable_event_pending = 0;
	reaper_event_pending = 0;
	current_racer->points = 0;
	current_racer->damage = 0;
	current_racer->engine = 0;
	current_racer->tires = 0;
	current_racer->armor = 0;
	current_racer->car = 0;
	current_racer->money = StartingMoney;
	current_racer->rank = 1;
	current_racer->refund = cdp[0].price;

	n = -1;
	while(++n < 4){
		
		racer_slot_order[n] = n;
	}

	// the host's second local player: after the network players
	mp_local_racer_idx = mp_player_count;
	if((mp_cpu_host != 0)&&(mp_local_count != 0)) multiplayer_local_racer_make(&racer_list[mp_local_racer_idx], current_racer);

	// everybody's record (and the host's second player's), in sync order
	multiplayer_racers_payload_build(racers_payload, current_racer);
	multiplayer_racers_payloads_prepare(racer_ptrs);
	multiplayer_sync_wait_for_ack(1, mp_player_count, racers_payload, MP_RACERS_PAYLOAD_SIZE);
	multiplayer_sync_payloads_collect(MP_RACERS_PAYLOAD_SIZE, racer_ptrs);
	multiplayer_racers_payloads_apply(racer_slot_order);
	multiplayer_cpu_racers_setup();	// the CPU cars' drivers, behind the ranked players (multiplayer_cpu_cars.c)

	strcat(strcat(strcpy(last_line, "-- Prepare for the first track, "), track_display_names[mp_track_list[race_series_idx+1]]), ".");
	dRChatbox_push(last_line, 0);

	chatbox_render_minimized();
	VESA101_PRESENTBOTTOMSCREEN();
}
