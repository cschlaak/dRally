#include "drally.h"

// The original asked DPMI for the free memory; there is always enough.
__DWORD__ DPMI_GET_FREE_MEMORY_INFORMATION(void){

	return 0x57b0cc;
}


void memory_requirements_check(void){

    if(DPMI_GET_FREE_MEMORY_INFORMATION() < 0x57b0cc){

        printf("\n");
        printf("You don't have enough free XMS/EMS memory to run Death Rally. The DOS MEM\n");
        printf("command should report 6,500K (or 6.7 megs) free extended or expanded memory.\n");
        printf("Please consult DRHELP.EXE for more information on how to resolve this problem.\n");
        dRally_System_clean();
        exit(0x70);
    }
}
