#include "drally.h"
#include "drmemory.h"

// The sound player's own arena: one block, handed out front to back.
static struct alloc {
    __POINTER__  next;
    __POINTER__  end;
    __POINTER__  start;
} alloc;

__POINTER__ sound_memory_alloc(__DWORD__ size){

    __POINTER__ rslt;

    rslt = dRMemory_alloc(size);
    alloc.next = rslt;
    alloc.start = rslt;
    alloc.end = rslt+size;

    return rslt;
}

__POINTER__ sound_memory_realloc(__DWORD__ size){

    __POINTER__ rslt;

    rslt = alloc.next;
    if((size+alloc.next) > alloc.end) esp_fatal_error(0x17);
    alloc.next += size;

    return rslt;
}

void sound_memory_free_all(void){

    if(alloc.next == alloc.start){
    
        dRMemory_free(alloc.start);
    }
    else {
            
        dRMemory_resize(alloc.start, alloc.next - alloc.start);
    }
}
