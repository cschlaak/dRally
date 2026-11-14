#include "drally.h"
#include "drally_structs_free.h"
#include "netpage.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drmemory.h"
#include "sfx.h"

#pragma pack(1)

static void netgame_entry_clear(int entry_index){

    memset(&netgames_list[entry_index], 0, sizeof(netgame_entry_t));
}

static void netgame_entries_apply_clear(__POINTER__ packet_data){

    int     slot_index;

    slot_index = -1;
    while(++slot_index < 4) netgame_entry_clear((packet_data == NULL)?slot_index:packet_data[0]);
}

static void netgame_entry_copy_from_packet(__POINTER__ packet_data){

    memcpy(&netgames_list[packet_data[0]], packet_data+2, sizeof(netgame_entry_t));
}

static void netgame_entry_mark_unavailable(__POINTER__ packet_data){ netgames_list[packet_data[0]].name[0] = (char)0xff; }


void netgames_browser_loop_run(void){
#if defined(DR_MULTIPLAYER)
    // The original stack frame, kept with its layout: slot_state[] is indexed
    // by an unchecked packet byte, so a bogus slot number lands in the fields
    // behind it.
    struct {
        __DWORD__   joined;         // +00 joined a game that was started
        __BYTE__    slot_state[4];  // +04 per netgame: 0 none, 1 open, 2 started
        __DWORD__   join_result;    // +08 multiplayer_wait_for_host_start()
        __DWORD__   box_y;          // +0c
        __DWORD__   box_x;          // +10
        __DWORD__   __14;
        __DWORD__   text_ofs;       // +18 screen offset of the "Looking for" line
        __DWORD__   key;            // +1c
        __BYTE__    selected;       // +20 selected netgame slot
        __BYTE__    __21[3];
        __BYTE__    redraw;         // +24
        __BYTE__    __25[3];
    } frame;
    __POINTER__ packet;
    __DWORD__   more_packets;
    int         i;


    packet = allocateMemory(0x64);
    frame.box_x = 0x50;
    frame.joined = 0;
    frame.box_y = 0x60;
    memset(frame.slot_state, 0, 4);

    netgame_entries_apply_clear(NULL);
    panel_background_with_bars_draw(0, 0x173, 0x27f, 0x6d);
    chatbox_render_minimized();
    menu_box_draw(0, 0);
    menu_box_draw(2, 0);
    ui_dialog_frame_draw(0xe9, 0xe9, 0x88, 0x64, 1);
    font_print_at_xy(FONT_BIG3A, "Wait...", 250, 264);
    VESA101_PRESENTSCREEN();
    net_recv_page->write_p = net_recv_page->read_p;

    i = -1;
    while(++i < 0x46){

        frame_tasks_and_multiplayer_poll();

        if(netpage_packet_read(packet, 0xa) != 0){

            switch(packet[1]){
            case 0:
                netgame_entries_apply_clear(packet);
                frame.slot_state[packet[0]] = 0;
                break;
            case 1:
                netgame_entry_copy_from_packet(packet);
                frame.slot_state[packet[0]] = 1;
                break;
            case 2:
                netgame_entry_mark_unavailable(packet);
                frame.slot_state[packet[0]] = 2;
                break;
            default:
                break;
            }
        }

        if(netpage_packet_read(packet, 0x12) != 0){

            switch(packet[1]){
            case 0:
                netgame_entries_apply_clear(packet);
                frame.slot_state[packet[0]] = 0;
                break;
            case 1:
                netgame_entry_mark_unavailable(packet);
                frame.slot_state[packet[0]] = 2;
                break;
            default:
                break;
            }
        }
    }

    input_poll_key();
    input_poll_char();
    net_recv_page->write_p = net_recv_page->read_p;
    frame.selected = 0;
    frame.redraw = 1;
    frame.text_ofs = MENU_XY(frame.box_x+20, frame.box_y+13);

    while(1){

        frame_tasks_and_multiplayer_poll();

        more_packets = 1;
        while(1){

            if(netpage_packet_read(packet, 0xa) == 0){

                more_packets = 0;
            }
            else {

                switch(packet[1]){
                case 0:
                    if((frame.slot_state[packet[0]] == 1)||(frame.slot_state[packet[0]] == 2)){

                        netgame_entries_apply_clear(packet);
                        frame.redraw = 1;
                        frame.slot_state[packet[0]] = 0;
                    }
                    break;
                case 1:
                    if((frame.slot_state[packet[0]] == 0)||(frame.slot_state[packet[0]] == 2)){

                        netgame_entry_copy_from_packet(packet);
                        frame.redraw = 1;
                        frame.slot_state[packet[0]] = 1;
                    }
                    break;
                case 2:
                    if((frame.slot_state[packet[0]] == 0)||(frame.slot_state[packet[0]] == 1)){

                        netgame_entry_mark_unavailable(packet);
                        frame.redraw = 1;
                        frame.slot_state[packet[0]] = 2;
                    }
                    break;
                default:
                    break;
                }
            }

            if(more_packets != 1) break;
        }

        more_packets = 1;
        while(1){
            
            if(netpage_packet_read(packet, 0x12) == 0){

                more_packets = 0;
            }
            else {

                switch(packet[1]){
                case 0:
                    if((frame.slot_state[packet[0]] == 1)||(frame.slot_state[packet[0]] == 2)){
                        
                        netgame_entries_apply_clear(packet);
                        frame.redraw = 1;
                        frame.slot_state[packet[0]] = 0;
                    }
                    break;
                case 1:
                    if((frame.slot_state[packet[0]] == 0)||(frame.slot_state[packet[0]] == 1)){

                        netgame_entry_mark_unavailable(packet);
                        frame.redraw = 1;
                        frame.slot_state[packet[0]] = 2;
                    }
                    break;
                default:
                    break;
                }
            }

            if(more_packets != 1) break;
        }

        frame.key = input_poll_key();

        switch(frame.key){
        case DR_SCAN_ENTER:
        case DR_SCAN_KP_ENTER:
            if((strlen(netgames_list[frame.selected].name) == 0)||((__BYTE__)netgames_list[frame.selected].name[0] == 0xff)){

                dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
            }
            else {

                dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);
                MP_MONEY = atoi(netgames_list[frame.selected].money);
                UseWeapons = netgames_list[frame.selected].weapons;
                num_selected_tracks = netgames_list[frame.selected].n_tracks;

                memcpy(mp_track_list+1, netgames_list[frame.selected].tracks, 9);
                memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*271);
                menu_box_draw(0, 0);
                menu_box_draw(2, 0);
                frame.join_result = multiplayer_wait_for_host_start(0x97, 0xc5, 0);

                if(frame.join_result == 1){

                    frame.key = DR_SCAN_ESCAPE;
                    frame.joined = 1;
                }
                else {
                
                    memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 96), VESA101_BACKGROUND+MENU_XY(0, 96), MENU_W*271);
                    menu_box_draw(0, 0);
                    menu_box_draw(2, 0);
                    ui_dialog_frame_draw(frame.box_x, frame.box_y, 0x1c2, 0x10d, 1);
                    font_print_at_xy(FONT_SMA3A, "Looking for netgames, press enter to join...", frame.text_ofs%MENU_W, frame.text_ofs/MENU_W);
                    frame.redraw = 1;
                }

                if(frame.join_result == 2){
                
                    netgame_entries_apply_clear(&frame.selected);
                    frame.slot_state[frame.selected] = 0;
                }
            }
            break;
        case DR_SCAN_KP_8:
        case DR_SCAN_UP: 
            if(frame.selected > 0){

                frame.selected--;
            }
            else {

                frame.selected = 3;
            }

            frame.redraw = 1;   // !!!
            dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
            break;
        case DR_SCAN_KP_2:
        case DR_SCAN_DOWN:
            if(frame.selected < 3){

                frame.selected++;
            }
            else {

                frame.selected = 0;
            }

            frame.redraw = 1;   // !!!
            dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
            break;
        default:
            break;
        }

        if(frame.key == DR_SCAN_ESCAPE) break;

        if(frame.redraw != 0){

            netgames_list_draw_panel(frame.box_x, frame.box_y, frame.selected);
            frame.redraw = 0;
        }

        if(frame.key == DR_SCAN_ESCAPE) break;
    }

    net_recv_page->write_p = net_recv_page->read_p;
    memset(net_recv_page->data, 0, sizeof(net_recv_page->data));
    input_poll_key();
    input_poll_char();
    dRMemory_free(packet);
    font_print_at_xy(FONT_SMA3B, "press   to enter chat mode", 35, 365);
    font_print_at_xy(FONT_SMA3A, "F1", 89, 365);
    chatbox_render_minimized();

    if(frame.joined != 0){
        
        multiplayer_net_disconnect();

        mp_net_session_id = frame.selected+1;

        if(multiplayer_net_init() == 0) multiplayer_error_exit();
        MULTIPLAYER_ACTIVE = 1;
        mp_player_count = mp_received_player_count;

        if(CONNECTION_TYPE == 2) system_exit_callback_set(&mp_net_sync_tick);

        multiplayer_joined_game_setup_apply(MP_MONEY);
        shop_main();
    	multiplayer_race_active = 1;
    }
#endif // DR_MULTIPLAYER
    return;
}
