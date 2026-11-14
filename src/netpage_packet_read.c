#include "drally.h"
#include "netpage.h"

#define pg(v)	((v)&0xfff)


int netpage_packet_read(__POINTER__ packet_out, int packet_type){

    __DWORD__   payload_len;
	int 	i, n;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

        multiplayer_net_receive();

		i = -1;
		while(++i < 0x3e8){

			payload_len = net_recv_page->data[pg(net_recv_page->write_p-i-3)];

			if(net_recv_page->data[pg(net_recv_page->write_p-i-1)] == (0xa*packet_type+3)){

				if(net_recv_page->data[pg(net_recv_page->write_p-i-2)] == (0xa*packet_type+2)){

					if(net_recv_page->data[pg(net_recv_page->write_p-i-payload_len-4)] == (0xa*packet_type+1)){

						if(net_recv_page->data[pg(net_recv_page->write_p-i-payload_len-5)] == (0xa*packet_type)){

							n = -1;
							while(++n < (int)payload_len){

								packet_out[n] = net_recv_page->data[pg(net_recv_page->write_p-i-payload_len+n-3)];
							}

							net_recv_page->data[pg(net_recv_page->write_p-i-1)] = 0;
							net_recv_page->data[pg(net_recv_page->write_p-i-2)] = 0;
							net_recv_page->data[pg(net_recv_page->write_p-i-3)] = 0;
							net_recv_page->data[pg(net_recv_page->write_p-i-payload_len-4)] = 0;
							net_recv_page->data[pg(net_recv_page->write_p-i-payload_len-5)] = 0;

							n = -1;
							while(++n < (int)payload_len){

								net_recv_page->data[pg(net_recv_page->write_p-i-payload_len+n-3)] = 0;
							}

        					return 1;
						}
					}
				}
			}
		}
	}
#endif // DR_MULTIPLAYER
    return 0;
}
