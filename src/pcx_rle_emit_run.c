#include "drally.h"


__DWORD__ pcx_rle_emit_run(__DWORD__ run_value, __DWORD__ run_count){

        if(run_count != 0){

                if((run_count != 1)||(run_value&0xc0)){

                        if(fputc(run_count|0xc0, pcx_file) != EOF){

                                if(fputc(run_value, pcx_file) != EOF) return 2;
                        }
                }
                else {

                        if(fputc(run_value, pcx_file) != EOF) return 1;
		}
	}

	return 0;
}
