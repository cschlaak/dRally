#include "bpa.h"
#include "watcom106.h"
#include "drmemory.h"

// A .BPA file starts with this table: 255 (obfuscated) names and sizes, then the data.
#pragma pack(push,1)
typedef struct bpa_entry_s {
    __BYTE__        name[0xd];
    __DWORD__       size;
} bpa_entry_t;
typedef struct bpa_s {
    __DWORD__       n;
    bpa_entry_t     fat[255];
} bpa_header_t;
#pragma pack(pop)

struct BPA {
    char            file[32];
    FILE *          fd;
    bpa_header_t    header;
    int             entry;
};


static BPA BPAContext;

static void BPA_decodeEntryName(char * s){

    int 	n;

    if(s){
	
        n = -1;
        while(s[++n]&&(n<0xd)) s[n] -= 0x75-3*n;
    }
}

static int bpa_sanity(BPA * bpa){

    int     ok, i;
    __DWORD__   n;
    size_t  size;
    size_t  save_position;

    ok = (bpa == (BPA *)0) ? BPA_FAILED : BPA_OK;

    if(ok == BPA_OK){

        if(bpa->header.n>>8){

            bpa->header.n &= 0xff;   
            ok = BPA_MALFORMED;
        }

        save_position = ftell(bpa->fd);
        fseek(bpa->fd, 0, SEEK_END);
        size = ftell(bpa->fd);
        if(size < sizeof(bpa_header_t)) ok = BPA_FAILED;
        size -= sizeof(bpa_header_t);
    }

    n = -1;
    if(ok != BPA_FAILED){

        fseek(bpa->fd, (long)save_position, SEEK_SET);

        while(++n < 255){

            if(n < bpa->header.n){

                if(bpa->header.fat[n].size == 0){
                    
                    ok = BPA_MALFORMED;
                }

                if(bpa->header.fat[n].size > size){

                    ok = BPA_FAILED;
                    break;
                }

                size -= bpa->header.fat[n].size;

                if(bpa->header.fat[n].name[0xc] != 0){

                    ok = BPA_FAILED;
                    break;
                }
            }
            else {
                
                if(bpa->header.fat[n].size != 0){
                    
                    ok = BPA_MALFORMED;
                    break;
                }

                i = -1;
                while(++i < 0xd){

                    if(bpa->header.fat[n].name[i] != 0){

                        ok = BPA_MALFORMED;
                        break;
                    }
                }
            }
        }

        if((ok != BPA_FAILED)&&(size > 0)) ok = BPA_MALFORMED;
    }

    switch(ok){
    case BPA_OK:
        break;
    case BPA_MALFORMED:
        printf("[%s] Looks like a malformed BPA\n", bpa->file);
        break;
    default:
        printf("[%s] Doesn't look like a valid BPA\n", bpa->file);
        break;
    }

    return ok;
}

BPA * bpa_open(const char * bpa_fname){

    __DWORD__   n;
    BPA *   bpa;

    bpa = &BPAContext;
    memset(bpa, 0, sizeof(BPA));

    strcpy(bpa->file, bpa_fname);
    bpa->entry = 0;
    
    if((bpa->fd = fopen(bpa_fname, "rb")) != (FILE *)0){
    
        fread(&bpa->header, 1, sizeof(bpa_header_t), bpa->fd);
        bpa->header.n = SDL_Swap32LE(bpa->header.n);
        for (__DWORD__ i = 0; i < bpa->header.n; i++)
        {
            bpa->header.fat[i].size = SDL_Swap32LE(bpa->header.fat[i].size);
        }
    }
    
    if(bpa_sanity(bpa) == BPA_FAILED){

        bpa_close(bpa);
        return (BPA *)0;
    }

    n = -1;
    while(++n < bpa->header.n) BPA_decodeEntryName(bpa->header.fat[n].name);

    return bpa;
}

void bpa_read(BPA * bpa, __POINTER__ dst){

    if(bpa != (BPA *)0){

        if(bpa->entry == bpa->header.n){

            printf("[%s] There is nothing to read!\n", bpa->file);
            return;
        }

        if(dst){
            
            fread(dst, 1, bpa_entry_size(bpa), bpa->fd);
        }
        else {

            fseek(bpa->fd, (long)bpa_entry_size(bpa), SEEK_CUR);
        }

        bpa->entry++;
    }
}

__POINTER__ bpa_read_alloc(BPA * bpa, size_t * size){
    __POINTER__ dst;

    if((bpa == (BPA *)0)||(bpa->entry == bpa->header.n)) return (__POINTER__)0;
    *size = bpa_entry_size(bpa);
    if((dst = dRMemory_alloc(*size)) != (__POINTER__)0) bpa_read(bpa, dst);
    return dst;
}

static int bpa_seek_entry(BPA * bpa, const char * bpa_entry, int quiet){

    int     offset;
    __DWORD__   n;
    char    entry_name[0xd];

    if(bpa == (BPA *)0) return 0;

    strupr_watcom106(strcpy(entry_name, bpa_entry));

    offset = sizeof(bpa_header_t);
    n = -1;
    while((++n < bpa->header.n)&&strcmp(bpa->header.fat[n].name, entry_name)) offset += bpa->header.fat[n].size;

    bpa->entry = n;
    fseek(bpa->fd, offset, SEEK_SET);

    if(n == bpa->header.n){

        if(!quiet) printf("[%s] BPA doesn't contain %s!\n", bpa->file, entry_name);
        return 0;
    }

    return 1;
}

void bpa_search(BPA * bpa, const char * bpa_entry){

    bpa_seek_entry(bpa, bpa_entry, 0);
}

// bpa_search() for an entry that may be missing: 1 if it's there.
int bpa_find(BPA * bpa, const char * bpa_entry){

    return bpa_seek_entry(bpa, bpa_entry, 1);
}

size_t bpa_entry_size(BPA * bpa){

    if(bpa == (BPA *)0) return 0;
    if(bpa->entry == bpa->header.n) return 0;

    return bpa->header.fat[bpa->entry].size;
}

void bpa_close(BPA * bpa){

    if(bpa != (BPA *)0){

        if(bpa->fd) fclose(bpa->fd);

        memset(bpa, 0, sizeof(BPA));
    }
}

