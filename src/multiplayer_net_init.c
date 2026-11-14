#include "drally.h"
#include "drmemory.h"
#include "netpage.h"
#include "net_transport.h"
#include "dos.h"



// Sets up network play for the current session (mp_net_session_id: 0 in the
// lobby, else the joined game's), on the connection made by
// multiplayer_connection_setup() -- see net_transport.h.
__DWORD__ multiplayer_net_init(void){

    __DWORD__   salt;
    int     n;
    struct dostime_t now;


	if(!(   net_recv_page = (NetPage *)dRMemory_alloc(sizeof(NetPage)))) return (CONNECTION_TYPE = !(MP_ERROR = 0x64));
    npg_zero(net_recv_page);

	n = -1;
	while(++n < 4){

		if(!(net_player_recv_pages[n] = (NetPage *)dRMemory_alloc(sizeof(NetPage)))) return (CONNECTION_TYPE = !(MP_ERROR = 0x64));
		npg_zero(net_player_recv_pages[n]);
	}

	if(!(   net_send_page = (NetPage *)dRMemory_alloc(sizeof(NetPage)))) return (CONNECTION_TYPE = !(MP_ERROR = 0x64));
	npg_zero(net_send_page);

    if(CONNECTION_TYPE == 2){

#if defined(DR_MULTIPLAYER)
        if(!(net_local_id = dRMemory_alloc(NET_PLAYER_ID_SIZE))) return (CONNECTION_TYPE = !(MP_ERROR = 0x64));
        if(!(net_send_buf = dRMemory_alloc(0x7d0))) return (CONNECTION_TYPE = !(MP_ERROR = 0x64));

        if(!net_transport_connected()) return (CONNECTION_TYPE = !(MP_ERROR = 0x65));

		net_transport_local_id(net_local_id);
		net_transport_listen(NET_CHANNEL_LOBBY+mp_channel_base+mp_net_session_id);
		mp_max_packet_size = NET_MAX_MESSAGE;
#endif // DR_MULTIPLAYER
	}

	_dos_gettime(&now);
	mp_session_timestamp = now.hour<<0x18;
	mp_session_timestamp += now.minute<<0x10;
	mp_session_timestamp += now.second<<8;
	mp_session_timestamp += now.hsecond;

	// The original added the byte read from address eax (B(eax)) each step;
	// the low byte of eax stands in for it.
    salt = 0;
	n = -1;
	while(++n < 0x7530){

		salt += 2;
		mp_session_timestamp += salt&0xff;
    }

	n = -1;
	while(++n < 10) net_player_timestamps[n] = 0;
	net_player_timestamps[0] = mp_session_timestamp;

    return 1;
}
