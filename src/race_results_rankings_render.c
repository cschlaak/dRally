#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



// RESULTS DISPLAY RANKINGS
void race_results_rankings_render(int racer_count){

	const int row_height = 0x12;
	const int rank_box_width = 0x1f;
	const int name_box_width = 0x65;
	const int points_box_width = 0x35;
	const int row_offset_step = 0x2f80;
	const int screen_stride = MENU_W;
	int 		player_idx;
	char 		buff[0x30];
	__BYTE__ 	pixel;
	racer_t * 	racer_list;

	racer_list = racers_table;
	player_idx = player_racer_idx;

	for (int racer_index = 0; racer_index < racer_count; racer_index++) {

		const int row_base_offset = 0xd980 + row_offset_step*racer_index;

		if(player_idx == racer_index){

			for (int row_index = 0; row_index < row_height; row_index++) {
				for (int col_index = 0; col_index < rank_box_width; col_index++) {
					if((pixel = bpk_p_rank[rank_box_width*row_index+col_index]) != 0) {
						VESA101_ACTIVESCREEN_PTR[row_base_offset+0x1d+screen_stride*row_index+col_index] = pixel;
					}
				}

				for (int col_index = 0; col_index < name_box_width; col_index++) {
					if((pixel = bpk_p_name[name_box_width*row_index+col_index]) != 0) {
						VESA101_ACTIVESCREEN_PTR[row_base_offset+0x3d+screen_stride*row_index+col_index] = pixel;
					}
				}

				for (int col_index = 0; col_index < points_box_width; col_index++) {
					if((pixel = bpk_p_pist[points_box_width*row_index+col_index]) != 0) {
						VESA101_ACTIVESCREEN_PTR[row_base_offset+0xa3+screen_stride*row_index+col_index] = pixel;
					}
				}
			}
		}
		else {

			for (int row_index = 0; row_index < row_height; row_index++) {
				for (int col_index = 0; col_index < rank_box_width; col_index++) {
					if((pixel = bpk_rankinf1[rank_box_width*row_index+col_index]) != 0) {
						VESA101_ACTIVESCREEN_PTR[row_base_offset+0x1d+screen_stride*row_index+col_index] = pixel;
					}
				}

				for (int col_index = 0; col_index < name_box_width; col_index++) {
					if((pixel = bpk_rankinf2[name_box_width*row_index+col_index]) != 0) {
						VESA101_ACTIVESCREEN_PTR[row_base_offset+0x3d+screen_stride*row_index+col_index] = pixel;
					}
				}

				for (int col_index = 0; col_index < points_box_width; col_index++) {
					if((pixel = bpk_rankinf3[points_box_width*row_index+col_index]) != 0) {
						VESA101_ACTIVESCREEN_PTR[row_base_offset+0xa3+screen_stride*row_index+col_index] = pixel;
					}
				}
			}
		}

		strcat(itoa_watcom106(racer_list[racer_index].rank, buff, 0xa), ".");
		font_render_text(bpk_f_med1a, &font_props_medium, buff, MENU_XY(row_offset_step*racer_index-font_text_width_heading(buff)+62, 90));
		strupr_watcom106(strcpy(buff, racer_list[racer_index].name));
		font_render_text(bpk_f_med1a, &font_props_medium, buff, MENU_XY(row_offset_step*racer_index+66, 89));
		itoa_watcom106(racer_list[racer_index].points, buff, 0xa);
		font_render_text(bpk_f_med1a, &font_props_medium, buff, MENU_XY(row_offset_step*racer_index-font_text_width_heading(buff)+200, 89));
	}
}
