#include "drally.h"
#include "netpage.h"
#include "net_transport.h"


// Messages taken in per receive call (the original's 16 IPX receive
// buffers): keeps the receive pages from being flooded in one go.
#define NET_RECEIVE_BATCH	0x10

static void net_message_send(int size){
#if defined(DR_MULTIPLAYER)
    if(!net_transport_send(NET_CHANNEL_LOBBY+mp_channel_base+mp_net_session_id, net_send_buf, size)) MP_ERROR = 0xca;
#endif // DR_MULTIPLAYER
}

// Sends everything written to net_send_page, in messages of at most
// mp_max_packet_size bytes, to all players of the session.
void multiplayer_net_flush_send_buffer(void){

    int     packet_bytes;

	packet_bytes = 0;
    while(!npg_done(net_send_page)){

        if(CONNECTION_TYPE == 2){

			net_send_buf[packet_bytes++] = npg_peekb(net_send_page, 0);

            if(packet_bytes >= (int)mp_max_packet_size){

				net_message_send(packet_bytes);
				packet_bytes = 0;	// (the decompiled original kept counting, resending and overrunning net_send_buf)
			}
        }

		npg_skipb(net_send_page, 1);
    }

    if(packet_bytes > 0) net_message_send(packet_bytes);
}

// Appends what the other players sent to net_recv_page, then sends ours.
void multiplayer_net_receive(void){

    __BYTE__    sender[NET_PLAYER_ID_SIZE];
    __BYTE__    message[NET_MAX_MESSAGE];
    int 	n, size, byte_index;

	if(CONNECTION_TYPE == 2){

#if defined(DR_MULTIPLAYER)
        n = -1;
        while((++n < NET_RECEIVE_BATCH)&&((size = net_transport_receive(sender, message, sizeof(message))) > 0)){

            byte_index = -1;
            while(++byte_index < size) npg_writeb(net_recv_page, message[byte_index]);
		}
#endif // DR_MULTIPLAYER
	}

	multiplayer_net_flush_send_buffer();
}
