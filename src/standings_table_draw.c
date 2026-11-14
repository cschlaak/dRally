#include "drally.h"
#include "watcom106.h"
#include "multiplayer_cpu.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



/*
	MULTIPLAYER RANKING TABLE (standings_flow_run(), after a network race):
	one row per player, best first -- rank, name and points on a MULSBG2
	plate. The ranked racers_table[0..] (multiplayer_ranked_count()) are sorted worst to best
	with .rank set (standings_flow_run()), so the rows go from the last racer
	down. Written from the original's assembly (___39634h); 640-wide VESA
	screen offsets as there.
*/
void standings_table_draw(void){

	char 		text[0x20];
	int 		count, gap, n, row;
	__DWORD__ 	row_top, row_step, plate_ofs, rank_ofs, name_ofs, points_ofs;
	racer_t * 	racer;

	count = multiplayer_ranked_count();
	gap = (0x15e - (count<<6))/(count+1);	// free space between the 64-pixel rows
	row_top = gap+0x6c;
	row_step = MENU_W*(gap+0x40);

	plate_ofs = MENU_W*row_top;
	rank_ofs = MENU_W*(row_top+0x10);
	name_ofs = MENU_XY(96, row_top+25);
	points_ofs = MENU_XY(226, row_top+25);	// right edge: the points are right-aligned

	n = -1;
	while(++n < count){

		racer = &racers_table[count-n-1];

		// plate, 0xb8 x 0x40, opaque
		row = -1;
		while(++row < 0x40) memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(plate_ofs+54, row), bpk_mulsbg2+0xb8*row, 0xb8);

		itoa_watcom106(racer->rank, text, 10);
		font_render_text(bpk_f_big3a, &font_props_big, text, rank_ofs+((racer->rank == 1) ? 0x46 : 0x42));	// a "1" is narrower

		strcpy(text, racer->name);
		strupr_watcom106(text);
		font_render_text(bpk_f_med1a, &font_props_medium, text, name_ofs);

		itoa_watcom106(racer->points, text, 10);
		font_render_text(bpk_f_med1a, &font_props_medium, text, points_ofs-font_text_width_heading(text));

		plate_ofs += row_step;
		rank_ofs += row_step;
		name_ofs += row_step;
		points_ofs += row_step;
	}
}
