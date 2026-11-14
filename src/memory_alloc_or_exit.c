#include "drally.h"
#include "drmemory.h"


__POINTER__ allocateMemory(__DWORD__ size){

    __POINTER__  ptr;
 
    if(!(ptr = dRMemory_alloc(size))){

        dRally_System_clean();
        __VGA3_SETMODE();
        printf("DEATH RALLY Error: Cannot allocate memory!\n");
        printf("Please consult DRHELP.EXE for more information on how to resolve this problem.\n");

#if defined(DR_MULTIPLAYER)
        if(MULTIPLAYER_ACTIVE != 0) multiplayer_net_disconnect();
#endif // DR_MULTIPLAYER

        exit(0x70);
    }

    return ptr;
}
