#include "drally.h"


void multiplayer_wait_for_tick(__DWORD__ target_tick){

	target_tick += __GET_TIMER_TICKS();

    while(target_tick > __GET_TIMER_TICKS());
}
