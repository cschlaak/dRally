#include "drally.h"



void cdrom_ini_read(void){

    FILE *  fd;

    if(!(fd = strupr_fopen("CDROM.INI", "rb"))){

        // no CDROM.INI: the data files are looked for next to the executable
        return;
    }

    fscanf(fd, "%s", cdrom_drive_path);
    fclose(fd);

    if(cdrom_drive_path[strlen(cdrom_drive_path)-1] != '/') strcat(cdrom_drive_path, "/");
}
