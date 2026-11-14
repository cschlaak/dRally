#include "drally.h"


// RACE RESULTS, PRESS ANY KEY TO CONTINUE BG
void race_results_continue_prompt_bg_restore(void){

	const int row_count = 0x10;
	const int row_width = 0x110;
	const int src_start = 0x18810;
	const int dst_start = 0x46c80;
	const int dst_x_offset = 0x162;
	const int screen_stride = MENU_W;

	for (int row_index = 0; row_index < row_count; row_index++) {
		const int src_offset = src_start + row_width*row_index;
		const int dst_offset = dst_start + screen_stride*row_index + dst_x_offset;
		memcpy(VESA101_ACTIVESCREEN_PTR+dst_offset, bpk_resupok1+src_offset, row_width);
	}
}
