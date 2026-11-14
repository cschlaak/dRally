#include "drally.h"
#include "net_transport.h"


// One race control byte to all players of the session, at once (not through
// net_send_page).
void multiplayer_send_race_event(__DWORD__ msg_byte){
#if defined(DR_MULTIPLAYER)
    __BYTE__    event_byte;

    if(CONNECTION_TYPE == 2){

        event_byte = (__BYTE__)msg_byte;

        if(!net_transport_send(NET_CHANNEL_LOBBY+mp_channel_base+mp_net_session_id, &event_byte, 1)) MP_ERROR = 0xca;
    }
#endif // DR_MULTIPLAYER
}
