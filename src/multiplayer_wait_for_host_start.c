#include "drally.h"
#include "netpage.h"
#include "drmemory.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "multiplayer_cpu.h"



__DWORD__ multiplayer_wait_for_host_start(__DWORD__ panel_x, __DWORD__ panel_y, __DWORD__ channel_id){
	
	__DWORD__ 	token, salt, cursor_x, cursor_y;
	__BYTE__ 	key;
	__POINTER__ tx_pkt, rx_pkt;
	racer_t * 	racers;
	racer_t * 	player_racer;
	int 		player_idx;
	int 		n;


	racers = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racers[player_idx];

	tx_pkt = allocateMemory(0x1f);
	rx_pkt = allocateMemory(0x1f);
	ui_dialog_frame_draw(panel_x, panel_y, 0x14e, 0x51, 1);
	font_render_text(bpk_f_sma3a, &font_props_small, "Waiting for other players...", MENU_XY(panel_x+40, panel_y+13));
	font_render_text(bpk_f_sma3a, &font_props_small, "Press ESC to leave netgame", MENU_XY(panel_x+40, panel_y+30));
	VESA101_PRESENTSCREEN();

	// The original added the byte read from address salt (mov bl, [eax]) each
	// step; the low byte of salt stands in for it.
	token = __GET_TIMER_TICKS();
	salt = 0;
	do {
		token += salt&0xff;
		salt += 2;
	} while((int)salt < 0x7530);

	/* Packet type 1: announce this client and its pseudo-random session token. */
	tx_pkt[0] = 1;
	tx_pkt[1] = (__BYTE__)token;
	tx_pkt[2] = (__BYTE__)(token>>8);
	tx_pkt[3] = (__BYTE__)(token>>0x10);
	tx_pkt[4] = (__BYTE__)(token>>0x18);

	n = -1;
	while(++n < 0xb) tx_pkt[5+n] = player_racer->name[n];

	netpage_packet_write(tx_pkt, 0x1e, channel_id+0xb);
	memset(net_recv_page->data, 0, sizeof(net_recv_page->data));
	net_recv_page->read_p = net_recv_page->write_p;
	cursor_x = panel_x+0xf;
	cursor_y = panel_y+0x13;

	while(1){

		/* Keep polling for host control packets while allowing local ESC abort. */
		key = input_poll_key();
		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		cursor_animate_present(cursor_x, cursor_y);

		// host packet: channel id, command (0 = closed, 2 = started), player
		// count, CPU car count, the CPU cars' roster entries (3), second
		// local player (0/1)
		if((netpage_packet_read(rx_pkt, 0xa) != 0)&&(rx_pkt[0] == channel_id)){

			if(rx_pkt[1] == 0){

				font_render_text(bpk_f_sma3a, &font_props_small, "Host closed the game!", MENU_XY(panel_x+40, panel_y+47));
				VESA101_PRESENTSCREEN();
				cursor_clear_present(cursor_x, cursor_y);

				n = -1;
				while(++n < 0x28) frame_tasks_and_multiplayer_poll();

				memset(net_recv_page->data, 0, sizeof(net_recv_page->data));
				dRMemory_free(rx_pkt);
				dRMemory_free(tx_pkt);
				return 2;
			}

			if(rx_pkt[1] == 2){

				mp_received_player_count = rx_pkt[2];
				mp_cpu_count = rx_pkt[3];
				mp_cpu_roster[0] = rx_pkt[4];
				mp_cpu_roster[1] = rx_pkt[5];
				mp_cpu_roster[2] = rx_pkt[6];
				mp_local_count = (rx_pkt[7] != 0);
				mp_cpu_host = 0;
				font_render_text(bpk_f_sma3a, &font_props_small, "Host started the game!", MENU_XY(panel_x+40, panel_y+47));
				VESA101_PRESENTSCREEN();
				cursor_clear_present(cursor_x, cursor_y);

				n = -1;
				while(++n < 0x28) frame_tasks_and_multiplayer_poll();

				memset(net_recv_page->data, 0, sizeof(net_recv_page->data));
				dRMemory_free(rx_pkt);
				dRMemory_free(tx_pkt);
				return 1;
			}
		}

		if(key == 1) break;	// ESC
	}

	tx_pkt[0] = 0;
	netpage_packet_write(tx_pkt, 0x1e, channel_id+0xb);
	memset(net_recv_page->data, 0, sizeof(net_recv_page->data));
	net_recv_page->read_p = net_recv_page->write_p;
	dRMemory_free(rx_pkt);
	dRMemory_free(tx_pkt);
	return 0;
}
