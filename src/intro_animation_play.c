#include "drally.h"



void intro_animation_play_startup(void){

    char     buffer[0x64];

    strcat(strcpy(buffer, cdrom_drive_path), "sanim.haf");

    if(GET_FILE_SIZE(buffer)){

        cinem_play_with_music("sanim.haf", 1, "tr0-mus.cmf", 2, "sanim-e.cmf", 1, 0x78);
        
        dRally_Sound_release();
    }
}
