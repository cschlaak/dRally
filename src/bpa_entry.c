#include "drally.h"
#include "watcom106.h"
#include "bpa.h"

void bpa_read_entry(const char * bpa_fname, __POINTER__ dst, size_t dst_size, const char * bpa_entry){

    char    err[0x50];
    char    u_bpa_fname[32];
    BPA *   bpa;

    strupr_watcom106(strcpy(u_bpa_fname, bpa_fname));
    bpa = bpa_open(u_bpa_fname);
    bpa_search(bpa, bpa_entry);

    if(bpa_entry_size(bpa) != 0){
        /*
            The on-disk FAT entry size is fully attacker/asset-controlled (a
            corrupted, tampered-with, or simply mismatched BPA can claim any
            size), while [dst] is always a fixed-capacity buffer supplied by
            the caller. Refuse to fread() more than it can hold instead of
            silently overflowing it.
        */
        if(bpa_entry_size(bpa) > dst_size){
            sprintf(err, "BPA entry [%s] size %u exceeds destination buffer %u", bpa_entry, (__DWORD__)bpa_entry_size(bpa), (__DWORD__)dst_size);
            bpa_close(bpa);
            asset_fatal_error(err);
        }

        bpa_read(bpa, dst);
        bpa_close(bpa);
    }
    else {

        strcpy(err, "Problems with [");
        strcat(err, bpa_fname);
        strcat(err, "] ");
        strcat(err, bpa_entry);
        strcat(err, " file!");
        bpa_close(bpa);
        asset_fatal_error(err);
    }
}

__POINTER__ bpa_read_entry_alloc(const char * bpa_fname, const char * bpa_entry, size_t * size){
    char u_bpa_fname[32];
    BPA * bpa;
    __POINTER__ dst;

    strupr_watcom106(strcpy(u_bpa_fname, bpa_fname));
    bpa = bpa_open(u_bpa_fname);
    bpa_search(bpa, bpa_entry);
    if(bpa_entry_size(bpa) == 0){
        bpa_close(bpa);
        asset_fatal_error("BPA entry is empty or missing");
    }

    dst = bpa_read_alloc(bpa, size);
    bpa_close(bpa);
    if(dst == (__POINTER__)0) asset_fatal_error("Unable to allocate BPA entry");
    return dst;
}

void asset_fatal_error(const char * err){

	__VGA3_SETMODE();
	printf("DEATH RALLY Error: %s\n", err);
	printf("Please consult DRHELP.EXE for more information on how to resolve this problem.\n");
	exit(0x70);
}
