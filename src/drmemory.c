#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "drally.h"
#include "drmemory.h"


typedef enum MEM_TYPE {
    NO_MEMORY, DOS4G_MEMORY
} MemoryType;

#pragma pack(1)

typedef struct AllocBase {
    __POINTER__     linear;     // +0
    __DWORD__       nbytes;     // +4
} AllocBase;

typedef struct AllocEntry {
	__BYTE__ 	    type;		// +0
	__POINTER__     linear;		// +1
	__DWORD__ 	    nbytes;		// +5
	__DWORD__ 	    handle;		// +9
	__WORD__ 	    selector;	// +0dh
	__WORD__ 	    segment;	// +0fh
	__BYTE__ 	    lock;		// +11h
} AllocEntry;

#define MEM_REGISTRY_SIZE   0x10000

static AllocBase mem_alloc_base;


__POINTER__ dRMemory_alloc(size_t size){

    __POINTER__          alloc;
    __DWORD__           n;
    AllocEntry *    ptr;

    ptr = (AllocEntry *)mem_alloc_base.linear;

    n = 0;
    while(ptr[n].type&&(n < (MEM_REGISTRY_SIZE/sizeof(AllocEntry)))) n++;

    if(n == (MEM_REGISTRY_SIZE/sizeof(AllocEntry))) esp_fatal_error(0xd);

    if(size >= 0x100000){

        size |= 0xfff;
        size++;
    }

    if((alloc = malloc(size)) != (__POINTER__)0){

        ptr[n].linear = alloc;
        ptr[n].nbytes = (__DWORD__)size;
        ptr[n].type = DOS4G_MEMORY;
    }

    return ptr[n].linear;
}

void dRMemory_free(__POINTER__ mem){

    __DWORD__           n;
    AllocEntry *    ptr;

    ptr = (AllocEntry *)mem_alloc_base.linear;

    n = 0;
    while((n < (MEM_REGISTRY_SIZE/sizeof(AllocEntry)))&&(mem != ptr[n].linear)) n++;

    if(n == (MEM_REGISTRY_SIZE/sizeof(AllocEntry))) esp_fatal_error(0xe);

    switch(ptr[n].type){
    case NO_MEMORY:
        esp_fatal_error(0xe);
        break;
    case DOS4G_MEMORY:
        free(ptr[n].linear);
        break;
    default:
        break;
    }

    ptr[n].type = NO_MEMORY;
}

__POINTER__ dRMemory_resize(__POINTER__ mem, size_t size){

    // Deliberately keeps the block as it is: the callers shrink-to-fit and most ignore the
    // result, so a realloc() that moved the block would leave them with a dangling pointer.
    (void)size;
    return mem;
}

void dRally_Memory_init(void){

    __POINTER__  alloc;
    size_t  size = MEM_REGISTRY_SIZE;

    if(size >= 0x100000){
    
        size |= 0xfff;
        size++;
    }

    alloc = malloc(size);

    if(alloc == 0) esp_fatal_error(4);
    
    mem_alloc_base.linear = alloc;
    mem_alloc_base.nbytes = (__DWORD__)size;

    memset(mem_alloc_base.linear, 0, size);
}

void dRally_Memory_clean(void){

    __DWORD__           n;
    AllocEntry *    ptr;


    if((ptr = (AllocEntry *)mem_alloc_base.linear) != (AllocEntry *)0){    

        n = 0;
        while(n < (MEM_REGISTRY_SIZE/sizeof(AllocEntry))){

            if(ptr[n].type != NO_MEMORY) dRMemory_free(ptr[n].linear);
            n++;
        }

        free(mem_alloc_base.linear);
        memset(&mem_alloc_base, 0, sizeof(AllocBase));
    }
}
