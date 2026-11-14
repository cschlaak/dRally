#include "drally.h"

// 	extern 	DISPLAY_WAIT_IF_DISABLED
// 	extern 	DISPLAY_WAIT_IF_ENABLED

void display_wait_cycles(int cycle_count){

    int     cycle_index;

    if(cycle_count > 0){

        cycle_index = -1;
        while(++cycle_index < cycle_count){

            //call 	DISPLAY_WAIT_IF_DISABLED
            //call 	DISPLAY_WAIT_IF_ENABLED
        }
    }
}
