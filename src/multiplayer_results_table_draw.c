#include "drally.h"
#include "watcom106.h"
#include "drmemory.h"
#include "bpk.h"
#include "multiplayer_cpu.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"




void multiplayer_results_table_draw(void){

	char 		number_str[20];
	char 		line_buf[80];
	char *		name_prefix;
	int 		x, y, col, row, rank_pos;
	int 		player_idx;
	__BYTE__ 	px;
	racer_t * 	racers;
	__POINTER__ encoded;
	size_t encoded_size;

	const int panel_h = 0x117;
	const int panel_w = 0x1e9;
	const int panel_off = 0xd4cb;
	const int row_off = 0x6180;


	racers = racers_table;
	player_idx = player_racer_idx;
	encoded = bpa_read_entry_alloc("MENU.BPA", "mp-res.bpk", &encoded_size);
	bpk_decode2_safe(bpk_entry_temp_buf, 0x54b57 /* sizeof(bpk_entry_temp_buf) */, encoded, encoded_size);
	dRMemory_free(encoded);

	row = -1;
	while(++row < panel_h){

		col = -1;
		while(++col < panel_w){

			if((px = bpk_entry_temp_buf[panel_w*row+col]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(panel_off+col, row)] = px;
		}
	}

	rank_pos = -1;
	while(++rank_pos < multiplayer_ranked_count()){

		col = (multiplayer_ranked_count()-(rank_pos+1));
		name_prefix = (player_idx != col)?"{":"[";

		y = (x = 0x1e7ea+row_off*rank_pos)/MENU_W;
		x = x%MENU_W;
		VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(line_buf, name_prefix), itoa_watcom106(rank_pos+1, number_str, 0xa)), "."), x, y);
		y = (x = 0x1e824+row_off*rank_pos)/MENU_W;
		x = x%MENU_W;
		VESA101_16X16_FORMAT_PRINT(strcat(strcpy(line_buf, name_prefix), racers[col].name), x, y);
		y = (x = 0x1e8f4+row_off*rank_pos)/MENU_W;
		x = x%MENU_W;
		VESA101_16X16_FORMAT_PRINT(strcat(strcpy(line_buf, name_prefix), itoa_watcom106(racers[col].points, number_str, 0xa)), x, y);
		y = (x = 0x1e94b+row_off*rank_pos)/MENU_W;
		x = x%MENU_W;
		VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(line_buf, name_prefix), "$"), itoa_watcom106(racers[col].income, number_str, 0xa)), x, y);
	}
}
