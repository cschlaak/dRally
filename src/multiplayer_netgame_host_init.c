#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drmemory.h"
#include "drally_structs_fixed.h"
#include "drally_keyboard.h"
#include "netpage.h"
#include "sfx.h"
#include "multiplayer_cpu.h"


#if defined(DR_MULTIPLAYER)

// The host's dialog on the menu screen: the game's details, the player list
// (4 rows 0x10 apart: the host, then joined players, the second local player,
// CPU cars), the help text.
#define BOX_X			0x58
#define BOX_Y			0x68
#define LIST_Y			(BOX_Y+0x76)
#define NAME_X			(BOX_X+0x2c)
#define LIST_W			0x190
#define LIST_H			0x40

#define PACKET_SIZE		0x1f
#define NAME_LEN		10			// a racer's name (player_profile_setup_dialog.c), 11 bytes with the 0

// The joined players' names, 11 bytes each, in step with mp_player_ids[]
// (multiplayer_player_list_sort() sorts both).
#define JOINER_NAME(n)	((char *)bpk_15x150_buf+11*(n))

static __BYTE__ key_is_enter(__DWORD__ key){

	return (key == DR_SCAN_ENTER)||(key == DR_SCAN_KP_ENTER);
}

/*
	Listens to the other hosts' game announcements for a while: which of the
	4 netgame slots are taken. (The original indexed its slot table with the
	packet's slot byte unchecked, so a bogus one wrote into the stack frame
	behind it; only slots 0..3 exist.)
*/
static void netgame_slots_scan(__POINTER__ packet, __BYTE__ slot_taken[4]){

	int 	n;

	memset(slot_taken, 0, 4);

	n = -1;
	while(++n < 0x46){

		frame_tasks_and_multiplayer_poll();

		// slot, command: 1 = open, 2 = started, 0 = closed
		if((netpage_packet_read(packet, 0xa) != 0)&&(packet[0] < 4)){

			if((packet[1] == 1)||(packet[1] == 2)) slot_taken[packet[0]] = 1;
			if(packet[1] == 0) slot_taken[packet[0]] = 0;
		}

		if((netpage_packet_read(packet, 0x12) != 0)&&(packet[0] < 4)){

			if(packet[1] == 1) slot_taken[packet[0]] = 1;
			if(packet[1] == 0) slot_taken[packet[0]] = 0;
		}
	}
}

// The first free netgame slot, 4 = none.
static __DWORD__ netgame_slot_free(const __BYTE__ slot_taken[4]){

	__DWORD__ 	n;

	n = -1;
	while(++n < 4) if(slot_taken[n] == 0) return n;

	return 4;
}

static void netgame_all_reserved_message(void){

	menu_box_draw(4, 0);
	ui_dialog_frame_draw(0x46, 0xc6, 0x1e2, 0x58, 1);
	font_print_at_xy(FONT_BIG3A, "All netgames are reserved!", 81, 208);
	font_print_at_xy(FONT_BIG3A, "Press any key to continue.", 81, 240);
	VESA101_PRESENTSCREEN();
	input_poll_key();
	input_poll_char();

	while(1){

		if(input_poll_key() != 0) break;
	}

	input_poll_key();
	input_poll_char();
}

/*
	The game announcement, sent to the lobby every 4th frame: slot, command
	(1 = open; netgame_started() sends 2, netgame_closed() 0), host name,
	money text, track count, track list, weapons.
*/
static void netgame_announcement_build(__POINTER__ packet, __DWORD__ slot, const racer_t * host, const char * money_text){

	int 	n;

	packet[0] = slot;
	packet[1] = 1;

	n = -1;
	while(++n < 11) packet[n+2] = host->name[n];

	n = -1;
	while(++n < 7) packet[n+13] = money_text[n];

	n = -1;
	while(++n < 9) packet[n+21] = mp_track_list[n+1];

	packet[20] = (__BYTE__)num_selected_tracks;
	packet[30] = UseWeapons;
}

// The host's dialog without the player list's other rows.
static void netgame_dialog_draw(const racer_t * host, const char * money_text){

	char 	text[0x50];
	char 	num_text[0x50];
	int 	n, i, j;

	ui_dialog_frame_draw(BOX_X, BOX_Y, 0x1c2, 0x106, 1);
	font_print_at_xy(FONT_SMA3C, strcat(strcpy(text, host->name), "'s game"), BOX_X+0x5d, BOX_Y+0x28);
	font_print_at_xy(FONT_SMA3C, strcat(strcpy(text, "Selected tracks: "), itoa_watcom106(num_selected_tracks, num_text, 10)), BOX_X+0x5d, BOX_Y+0x38);
	font_print_at_xy(FONT_SMA3C, strcat(strcpy(text, "Starting money: $"), money_text), BOX_X+0x5d, BOX_Y+0x48);
	font_print_at_xy(FONT_SMA3C, strcat(strcpy(text, "Weapon mode: "), (UseWeapons == 0)?"Off":"On"), BOX_X+0x5d, BOX_Y+0x58);

	// the host's face, framed
	j = -1;
	while(++j < 0x40){

		i = -1;
		while(++i < 0x40) VESA101_ACTIVESCREEN_PTR[MENU_XY(BOX_X+i+23, BOX_Y+j+39)] = bpk_faces[host->face][0x40*j+i];
	}

	n = -1;
	while(++n < 65){

		VESA101_ACTIVESCREEN_PTR[MENU_XY(BOX_X+87, BOX_Y+n+39)] = 9;
		VESA101_ACTIVESCREEN_PTR[MENU_XY(BOX_X+23, BOX_Y+n+39)] = 0xc4;
		VESA101_ACTIVESCREEN_PTR[MENU_XY(BOX_X+24, BOX_Y+n+39)] = 0xc4;
	}

	n = -1;
	while(++n < 60) VESA101_ACTIVESCREEN_PTR[MENU_XY(BOX_X+n+27, BOX_Y+104)] = 9;

	VESA101_ACTIVESCREEN_PTR[MENU_XY(BOX_X+87, BOX_Y+104)] = 0xf;

	font_print_at_xy(FONT_SMA3A, "Initializing a new netgame", BOX_X+0x64, BOX_Y+0xa);
	font_print_at_xy(FONT_SMA3A, "Press ENTER when all players have arrived", BOX_X+0x14, BOX_Y+0xc0);
	font_print_at_xy(FONT_SMA3A, "or press ESC to close your game.", BOX_X+0x14, BOX_Y+0xd0);
	font_print_at_xy(FONT_SMA3A, "UP / DOWN adds / removes a CPU car.", BOX_X+0x14, BOX_Y+0xe0);
	font_print_at_xy(FONT_SMA3A, "W / S adds / removes a player on WASD.", BOX_X+0x14, BOX_Y+0xf0);

	font_print_at_xy(FONT_SMA3A, host->name, NAME_X, LIST_Y);
	font_print_at_xy(FONT_SMA3A, "1.", BOX_X+0x27-font_text_width_measure("1."), LIST_Y+0x00);
	font_print_at_xy(FONT_SMA3A, "2.", BOX_X+0x27-font_text_width_measure("2."), LIST_Y+0x10);
	font_print_at_xy(FONT_SMA3A, "3.", BOX_X+0x27-font_text_width_measure("3."), LIST_Y+0x20);
	font_print_at_xy(FONT_SMA3A, "4.", BOX_X+0x27-font_text_width_measure("4."), LIST_Y+0x30);
	VESA101_PRESENTSCREEN();
}

/*
	The join (1) / leave (0) requests on the game's channel: command, 4-byte
	player id, name. A joining player takes a free row, and a CPU car's place
	when the game is full -- else the second local player's. Returns whether
	the list changed.
*/
static __BYTE__ netgame_join_requests(__POINTER__ packet, __DWORD__ channel, __DWORD__ * player_count){

	char 		name[NAME_LEN+1];
	__DWORD__ 	id;
	__BYTE__ 	changed;
	int 		n;

	changed = 0;

	while(netpage_packet_read(packet, channel) != 0){

		id = D(packet+1);

		if(packet[0] == 1){

			// (the original strcpy'd the 11 bytes on until a 0, past them if there was none)
			memcpy(name, packet+5, NAME_LEN);
			name[NAME_LEN] = 0;

			n = -1;
			while(++n < 4){

				if(!((id == mp_player_ids[0])||(id == mp_player_ids[1])||(id == mp_player_ids[2])||(id == mp_player_ids[3])||(mp_player_ids[n] != 0))){

					strcpy(JOINER_NAME(n), name);
					mp_player_ids[n] = id;
					changed = 1;
					(*player_count)++;

					if(*player_count+mp_local_count+mp_cpu_count > 4){

						if(mp_cpu_count > 0){

							mp_cpu_count--;
						}
						else {

							mp_local_count = 0;
						}
					}
					break;
				}
			}
		}
		else if(packet[0] == 0){

			if(id != mp_player_ids[0]){

				n = 0;
				while(++n < 4){

					if(id == mp_player_ids[n]){

						JOINER_NAME(n)[0] = 0;
						mp_player_ids[n] = 1;	// (sic) not 0: the row isn't given to a new player
						changed = 1;
						(*player_count)--;
						break;
					}
				}
			}
			else {

				JOINER_NAME(0)[0] = 0;
				mp_player_ids[0] = 0;
				changed = 1;
				(*player_count)--;
			}
		}
	}

	return changed;
}

static void click_or_bummer(__BYTE__ ok){

	dRally_Sound_pushEffect(1, ok ? SFX_CLICK_3 : SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
}

/*
	UP adds a CPU car while a row is free, DOWN removes the last one; W adds a
	second player on this keyboard (WASD) while a row is free, S removes it.
	Returns whether the list changed.
*/
static __BYTE__ netgame_lobby_keys(__DWORD__ key, __DWORD__ player_count, const racer_t * host){

	__BYTE__ 	changed, ok;

	changed = 0;

	if((key == DR_SCAN_UP)||(key == DR_SCAN_KP_8)){

		if((ok = (player_count+mp_local_count+mp_cpu_count < 4)) != 0){

			mp_cpu_roster[mp_cpu_count] = (__BYTE__)multiplayer_cpu_roster_pick(host->face);
			mp_cpu_count++;
			changed = 1;
		}

		click_or_bummer(ok);
	}

	if((key == DR_SCAN_DOWN)||(key == DR_SCAN_KP_2)){

		if((ok = (mp_cpu_count > 0)) != 0){

			mp_cpu_count--;
			changed = 1;
		}

		click_or_bummer(ok);
	}

	if(key == DR_SCAN_W){

		if((ok = ((mp_local_count == 0)&&(player_count+mp_cpu_count < 4))) != 0){

			mp_local_count = 1;
			changed = 1;
		}

		click_or_bummer(ok);
	}

	if(key == DR_SCAN_S){

		if((ok = (mp_local_count != 0)) != 0){

			mp_local_count = 0;
			changed = 1;
		}

		click_or_bummer(ok);
	}

	return changed;
}

// The player list: the host, the joined players, the second local player, the CPU cars.
static void netgame_player_list_draw(const racer_t * host){

	char 	text[0x50];
	int 	row, i, k;

	row = -1;
	while(++row < LIST_H) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(NAME_X, LIST_Y+row), 0xc4, LIST_W);

	multiplayer_player_list_sort(0, 3);
	font_print_at_xy(FONT_SMA3A, host->name, NAME_X, LIST_Y);

	i = 1;
	k = -1;
	while(++k < 4){

		if((strlen(JOINER_NAME(3-k)) > 0)&&(i < 4)){

			font_print_at_xy(FONT_SMA3A, JOINER_NAME(3-k), NAME_X, LIST_Y+0x10*i);
			i++;
		}
	}

	if((mp_local_count != 0)&&(i < 4)){

		multiplayer_local_name(text, host->name);
		strcat(text, " (WASD)");
		font_print_at_xy(FONT_SMA3A, text, NAME_X, LIST_Y+0x10*i);
		i++;
	}

	k = -1;
	while((++k < (int)mp_cpu_count)&&(i < 4)){

		strcat(strcpy(text, multiplayer_cpu_roster_name(mp_cpu_roster[k])), " (CPU)");
		font_print_at_xy(FONT_SMA3B, text, NAME_X, LIST_Y+0x10*i);
		i++;
	}

	VESA101_PRESENTRECTANGLE(MENU_XY(NAME_X, LIST_Y), VESA101_ACTIVESCREEN_PTR+MENU_XY(NAME_X, LIST_Y), LIST_W, LIST_H);
}

// Sends one line to everybody's chat box (and shows it in ours).
static void netgame_chat_line(const char * line){

	dRChatbox_push((char *)line, 0);
	chatbox_render_minimized();
	VESA101_PRESENTBOTTOMSCREEN();
	netpage_packet_write((__POINTER__)line, (__BYTE__)(strlen(line)+1), 6);
}

// ENTER: tell the lobby, move to the game's session, go to the shop.
static void netgame_started(__POINTER__ announce, __POINTER__ request, __DWORD__ slot, __DWORD__ player_count, const racer_t * host){

	char 	line[0x96];
	char 	text[0x50];

	strcat(strcat(strcpy(line, "-- "), host->name), "'s game started with ");
	strcat(strcat(line, itoa_watcom106(player_count+mp_local_count, text, 0xa)), " players, ");
	strcat(strcat(line, itoa_watcom106(mp_cpu_count, text, 0xa)), " CPU cars and ");
	strcat(strcat(line, itoa_watcom106(num_selected_tracks, text, 0xa)), " track(s).");
	netgame_chat_line(line);

	dRMemory_free(announce);
	dRMemory_free(request);
	multiplayer_net_disconnect();
	mp_net_session_id = slot+1;
	if(multiplayer_net_init() == 0) multiplayer_error_exit();
	mp_player_count = player_count;
	mp_cpu_host = 1;
	MULTIPLAYER_ACTIVE = 1;

	if(CONNECTION_TYPE == 2) system_exit_callback_set(&mp_net_sync_tick);

	multiplayer_joined_game_setup_apply(MP_MONEY);
	shop_main();
	multiplayer_race_active = 1;
}

// ESC: tell the lobby the game is closed.
static void netgame_closed(__POINTER__ announce, __POINTER__ request, const racer_t * host){

	char 	line[0x96];

	strcat(strcat(strcpy(line, "-- "), host->name), " closed the netgame.");
	netgame_chat_line(line);

	mp_cpu_count = 0;
	mp_local_count = 0;
	announce[1] = 0;
	netpage_packet_write(announce, PACKET_SIZE, 0xa);
	net_recv_page->read_p = net_recv_page->write_p;
	memset(net_recv_page->data, 0, 0x1000);
	input_poll_key();
	input_poll_char();
	dRMemory_free(announce);
	dRMemory_free(request);
}

#endif // DR_MULTIPLAYER


/// Network Initialize Game: the host's lobby. 1 if the game was started.
__DWORD__ multiplayer_get_player_count(void){

#if defined(DR_MULTIPLAYER)
	__BYTE__ 		slot_taken[4];
	char 			money_text[12];		// itoa(MP_MONEY): at most 7 digits (5 typed, 7 from another host)
	char 			line[0x96];
	__POINTER__ 	announce, request;
	racer_t * 		host;
	__DWORD__ 		slot, player_count, key, frame_count, redraw;
	int 			n;


	host = &racers_table[player_racer_idx];
	announce = allocateMemory(PACKET_SIZE);
	request = allocateMemory(PACKET_SIZE);
	itoa_watcom106(MP_MONEY, money_text, 0xa);
	panel_background_with_bars_draw(0, 371, 639, 109);
	chatbox_render_minimized();
	menu_box_draw(4, 0);
	ui_dialog_frame_draw(233, 233, 136, 100, 1);
	font_print_at_xy(FONT_BIG3A, "Wait...", 250, 264);
	VESA101_PRESENTSCREEN();
	net_recv_page->read_p = net_recv_page->write_p;

	netgame_slots_scan(announce, slot_taken);

	if((slot = netgame_slot_free(slot_taken)) > 3){

		netgame_all_reserved_message();
		dRMemory_free(announce);		// (the original kept both)
		dRMemory_free(request);
		return 0;
	}

	strcat(strcat(strcpy(line, "-- "), host->name), " has initialized a new netgame.");
	dRChatbox_push(line, 0);
	netpage_packet_write(line, (__BYTE__)(strlen(line)+1), 6);
	chatbox_render_minimized();
	VESA101_PRESENTBOTTOMSCREEN();
	player_count = 1;
	mp_cpu_count = 0;
	mp_local_count = 0;

	n = -1;
	while(++n < 4) JOINER_NAME(n)[0] = 0;

	memset(mp_player_ids, 0, sizeof(mp_player_ids));

	netgame_announcement_build(announce, slot, host, money_text);
	netgame_dialog_draw(host, money_text);

	net_recv_page->read_p = net_recv_page->write_p;
	input_poll_key();
	input_poll_char();
	key = -1;
	frame_count = 0;
	redraw = 1;

	while(1){

		if(key_is_enter(key)) break;

		frame_tasks_and_multiplayer_poll();
		frame_count++;

		if(netgame_join_requests(request, slot+0xb, &player_count)) redraw = 1;
		if((frame_count%4) == 0) netpage_packet_write(announce, PACKET_SIZE, 0xa);

		key = input_poll_key();
		if(netgame_lobby_keys(key, player_count, host)) redraw = 1;

		if(player_count+mp_local_count == 4) key = DR_SCAN_ENTER;

		if(key_is_enter(key)){

			if((int)(player_count+mp_local_count+mp_cpu_count) > 1){

				// started: + player count, CPU car count and their roster
				// entries, second local player (0/1)
				announce[1] = 2;
				announce[2] = player_count;
				announce[3] = mp_cpu_count;
				announce[4] = mp_cpu_roster[0];
				announce[5] = mp_cpu_roster[1];
				announce[6] = mp_cpu_roster[2];
				announce[7] = mp_local_count;
				netpage_packet_write(announce, PACKET_SIZE, 0xa);
			}
			else {

				key = -1;	// nobody to race against yet
			}
		}

		if(redraw != 0){

			netgame_player_list_draw(host);
			redraw = 0;
		}

		if(key == DR_SCAN_ESCAPE) break;
	}

	font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
	font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
	chatbox_render_minimized();

	if(key_is_enter(key)){

		netgame_started(announce, request, slot, player_count, host);
		return 1;
	}

	netgame_closed(announce, request, host);
	return 0;
#else
	return 0;
#endif
}
