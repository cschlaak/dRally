#include "drally.h"

#if defined(DR_MULTIPLAYER)
#include "netpage.h"
#endif // DR_MULTIPLAYER


void netpage_write_repeated_byte(__BYTE__ byte_value){
#if defined(DR_MULTIPLAYER)
	int 		repeat_count;

	if(MULTIPLAYER_ACTIVE != 0){

		repeat_count = -1;
		while(++repeat_count < 10) npg_writeb(net_send_page, byte_value);

		multiplayer_net_flush_send_buffer();
	}
#endif // DR_MULTIPLAYER
}
