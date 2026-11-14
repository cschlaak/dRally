#include "drally.h"
#include "drmemory.h"
#include "bpk.h"
#include "assets.h"



__POINTER__ dRally_Assets_loadRaw(const char * bpa, const char * name, int size){

	__POINTER__ 	rslt;

	rslt = allocateMemory(size);
	bpa_read_entry(bpa, rslt, (size_t)size, name);

	return rslt;
}

__POINTER__ dRally_Assets_loadDecode(const char * bpa, const char * name, int size){

    __POINTER__ 	rslt, encoded;
    size_t encoded_size;

    encoded = bpa_read_entry_alloc(bpa, name, &encoded_size);
	rslt = allocateMemory(size);
    bpk_decode2_safe(rslt, (size_t)size, encoded, encoded_size);
    dRMemory_free(encoded);

	return rslt;
}

__POINTER__ getAssets(int asset_id){

    switch(asset_id){
    case MENU_BASES4:
        return bpk_bases4;
    case MENU_MAXI1F:
        return bpk_maxi1f;
    default:
        break;
    }

    return (__POINTER__)0;
}
