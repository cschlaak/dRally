#include "drally.h"


void menu_track_preview_blit(void){

	const int row_count = 0x14;
	const int row_width = 0x168;
	const int screen_stride = MENU_W;
	const int dst_start = 0xfa00;
	const int dst_x_offset = 0x108;

	for (int row_index = 0; row_index < row_count; row_index++) {
		const int src_offset = row_width*row_index;
		const int dst_offset = dst_start + screen_stride*row_index + dst_x_offset;
		memcpy(VESA101_ACTIVESCREEN_PTR+dst_offset, menu_bpa_license3_buf+src_offset, row_width);
	}
}
