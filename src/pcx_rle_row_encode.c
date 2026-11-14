#include "drally.h"

// One row of the screenshot, run-length encoded through pcx_rle_emit_run().
void pcx_rle_row_encode(__BYTE__ * row_p, int row_size){

	int 	pixel_index;
	__BYTE__ 	previous_pixel, run_length;

	previous_pixel = row_p[0];
	run_length = 1;

	pixel_index = 0;
	while(++pixel_index < row_size){

		if(row_p[pixel_index] == previous_pixel){

			if(++run_length == 0x3f){

				if(!pcx_rle_emit_run(previous_pixel, 0x3f)) return;

				run_length = 0;
			}
		}
		else {

			if(run_length&&!pcx_rle_emit_run(previous_pixel, run_length)) return;

			run_length = 1;
			previous_pixel = row_p[pixel_index];
		}
	}

	if(run_length) pcx_rle_emit_run(previous_pixel, run_length);
}
