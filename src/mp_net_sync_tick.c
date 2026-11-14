#include "drally.h"


void mp_net_sync_tick(void){

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE != 0)&&(CONNECTION_TYPE == 2)) multiplayer_net_broadcast_state(1, mp_net_session_id);
#endif // DR_MULTIPLAYER
}
