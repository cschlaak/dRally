#include "drally.h"
#include "drally_structs_free.h"
#include "netpage.h"
#include "multiplayer_cpu.h"

static __DWORD__ mp_last_recv_tick[4];
static __DWORD__ mp_state_packet_tick = 0;



static int netpage_wait_for_marker_timeout(NetPage * npg, int offset){

    __DWORD__   timed_out, deadline;

    deadline = 2+__GET_FRAME_COUNTER();

    timed_out = 0;
    while(1){

        if((npg_peekb(npg, offset) == 0xff)||(timed_out != 0)) break;

        multiplayer_net_receive_packets();

        if(__GET_FRAME_COUNTER() > deadline){
            
            timed_out = 1;
            npg_override(npg, 0);
        }//i
    }//w

    return timed_out;
}


void race_multiplayer_state_receive(void){

    int             input_tick, car_index;
    NetPage *       car_page;
    car_state_t *  car_state_list;


    car_state_list = racers;
	mp_recv_ready = 0;

    car_index = -1;
    while(++car_index < NUM_OF_CARS){

        mp_recv_car_idx = car_index;

        car_page = net_player_recv_pages[mp_recv_car_idx];

        // (the host drives its CPU cars and second player itself; everyone else gets them like a player's)
        if((car_index != MY_CAR_IDX)&&!multiplayer_host_car_here(car_index)){

            input_tick = -1;
            while(++input_tick < 0x10) car_state_list[car_index].Ctrls[input_tick] = 0;

            ctrl_buf_idx = 0;
            mp_state_packet_ready = 0;
            race_sync_counter = 0x10;
            mp_state_packet_tick = 0;
            
            if(getCounter(5) > 0){

                while(1){

                    if(((int)ctrl_buf_idx >= 0x10)||(mp_race_state != 0)||((int)race_sync_counter <= 0)||(mp_race_end_flag != 0)) break;
                    race_sync_counter--;
                    multiplayer_net_receive_packets();

                    if(car_page->read_p == car_page->write_p){

                        display_wait_cycles(4);
                    }
                    else {

                        mp_last_recv_tick[car_index] = getCounter(3);

                        if(car_page->data[car_page->read_p&0xfff] <= 0x7f){

                            car_state_list[car_index].Ctrls[ctrl_buf_idx] = car_page->data[car_page->read_p&0xfff];
                            npg_override(car_page, 0);
                            mp_state_packet_tick = ctrl_buf_idx;
                            ctrl_buf_idx++;
                        }
                        else {

                            if(car_page->data[car_page->read_p&0xfff] == 0xfe){

                                if(netpage_wait_for_marker_timeout(car_page, 0x12) != 1) racer_state_packet_read();
                            }

                            if((car_page->data[car_page->read_p&0xfff] == 0xd3)||(car_page->data[car_page->read_p&0xfff] == 0xc5)){

                                if(netpage_wait_for_marker_timeout(car_page, 7) != 1) car_page->read_p += 8;
                            }

                            if(car_page->data[car_page->read_p&0xfff] == 0xfd){
                                
                                mp_race_state = 1;
                                npg_override(car_page, 0);
                            }

                            if(car_page->data[car_page->read_p&0xfff] == 0xfc){
                                
                                mp_race_end_flag = 1;
                                npg_override(car_page, 0);
                            }
                        }//i
                    }//i

                    if((int)ctrl_buf_idx >= getCounter(5)) break;
                }//w
            }//i

            while(1){

                if(npg_done(car_page)) break;

                if(car_page->data[car_page->read_p&0xfff] <= 0x7f){
            
                    if((car_page->data[car_page->read_p&0xfff]&0x10) != 0) car_state_list[car_index].Ctrls[mp_state_packet_tick] |= 0x10;
                    if((car_page->data[car_page->read_p&0xfff]&0x20) != 0) car_state_list[car_index].Ctrls[mp_state_packet_tick] |= 0x20;
                    if((car_page->data[car_page->read_p&0xfff]&0x40) != 0) car_state_list[car_index].Ctrls[mp_state_packet_tick] |= 0x40;

                    npg_override(car_page, 0);
                }
                else {

                    if(car_page->data[car_page->read_p&0xfff] == 0xfe){

                        if(netpage_wait_for_marker_timeout(car_page, 0x12) != 1) racer_state_packet_read();
                    }
                    else {

                        if((car_page->data[car_page->read_p&0xfff] == 0xd3)||(car_page->data[car_page->read_p&0xfff] == 0xc5)){

                            if(netpage_wait_for_marker_timeout(car_page, 7) != 1) car_page->read_p += 8;
                        }
                        else {

                            if(car_page->data[car_page->read_p&0xfff] == 0xfd){

                                mp_race_state = 1;
                               
                            }
                            else {

                                if(car_page->data[car_page->read_p&0xfff] == 0xfc) mp_race_end_flag = 1;
                            }

                            npg_override(car_page, 0);
                        }
                    }//i
                }//i
            }//W

            racer_state_packet_apply_for_car(car_index);
            car_page->read_p = car_page->write_p;
        }//i
    }//w

    car_index = -1;
    while(++car_index < NUM_OF_CARS){

        if((car_index != MY_CAR_IDX)&&!multiplayer_host_car_here(car_index)&&((int)(mp_last_recv_tick[car_index]+700) < getCounter(3))) mp_race_end_flag = 1;
    }

	mp_recv_ready = 1;
}
