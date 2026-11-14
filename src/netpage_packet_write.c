#include "drally.h"
#include "netpage.h"


void netpage_packet_write(__POINTER__ data_buf, __BYTE__ data_size, __BYTE__ packet_type){

	int 	n;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		npg_writeb(net_send_page, 0xa*packet_type);
		npg_writeb(net_send_page, 0xa*packet_type+1);

		n = -1;
		while(++n < data_size) npg_writeb(net_send_page, data_buf[n]);

		npg_writeb(net_send_page, data_size);
		npg_writeb(net_send_page, 0xa*packet_type+2);
		npg_writeb(net_send_page, 0xa*packet_type+3);
		multiplayer_net_receive();
	}
#endif // DR_MULTIPLAYER
}
