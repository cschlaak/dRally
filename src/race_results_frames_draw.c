#include "drally.h"
#include "watcom106.h"
#include "multiplayer_cpu.h"
#include "drally_fonts.h"


// RACE RESULTS FRAMES
void race_results_frames_draw(void){

	const int frame_width = 0xca;
	const int frame_height = 0x4a;
	const int frame_base_x = 0x185;
	const int frame_base_y = 29;
	const int screen_row_stride = MENU_W;
	int 		player_count;
	int 		column_spacing;
	__BYTE__ 	pixel;
	__BYTE__ 	text_buf[0x18];


	player_count = 4;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) player_count = multiplayer_ranked_count();
#endif // DR_MULTIPLAYER

	// Legacy spacing expression simplifies to 429/(player_count + 1).
	column_spacing = 429/(player_count+1);

	for (int frame_index = 1; frame_index <= player_count; frame_index++) {

		for (int row_index = 0; row_index < frame_height; row_index++) {
			for (int col_index = 0; col_index < frame_width; col_index++) {
				if((pixel = bpk_placing[frame_width*row_index+col_index]) != 0) {
					VESA101_ACTIVESCREEN_PTR[screen_row_stride*(column_spacing*frame_index+row_index+frame_base_y)+frame_base_x+col_index] = pixel;
				}
			}
		}

		itoa_watcom106(frame_index, text_buf+0x14, 0xa);
		font_print_at_xy(FONT_BIG3A, text_buf+0x14, (frame_index==1)?0x191:0x18c, column_spacing*frame_index+36);
	}
}
