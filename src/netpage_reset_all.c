#include "drally.h"
#include "netpage.h"



void netpage_reset_all(void){

	int 	n;;



	n = -1;
	while(++n < 4) npg_zero(net_player_recv_pages[n]);

	npg_zero(net_recv_page);
	npg_zero(net_send_page);
}
