#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "multiplayer_cpu.h"


static const __DWORD__ podium_palette_blocks[4] = { 0x40, 0x50, 0xe0, 0xf0 };

// RACE RESULTS, FACES, CARS, COLORS
void race_results_podium_render(__DWORD__ podium_size, __POINTER__ sorted_racer_ids){

	__BYTE__ 	ids[4];
	char 		text[0x14];
	__DWORD__ 	gap, top_y, row_h, rank_dst, name_dst, face_dst, car_src;
	int 		network, own_colours, n, row;
	__POINTER__ 	src;
	__POINTER__ 	dst;
	__POINTER__ 	palette;
	racer_t * 		racer_list;
	int 			player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	memcpy(ids, sorted_racer_ids, 0x4);

	// podium_size rows (79 px each) spread evenly over 350 px from y = 0x6c
	gap = (0x15e - 79*podium_size)/(podium_size+1);
	top_y = gap+0x6c;
	row_h = gap+0x4f;

	// screen byte offsets (640 px wide) of the first row's items
	face_dst = MENU_W*(top_y+3);
	name_dst = MENU_XY(495, top_y+57);
	rank_dst = MENU_XY(420, top_y+52);
	car_src = 0;	// podium-place frame (100x52) in the car's bpk_carres block

	n = -1;
	while(++n < (int)podium_size){

		// rank, right-aligned
		itoa_watcom106(racer_list[ids[n]].rank, text, 0xa);
		strcat(text, ".");
		font_render_text(bpk_f_med1a, &font_props_medium, text, rank_dst-font_text_width_heading(text));

		strcpy(text, racer_list[ids[n]].name);
		strupr_watcom106(text);
		font_render_text(bpk_f_med1a, &font_props_medium, text, name_dst);

		// face, 64x64
		src = bpk_faces[racer_list[ids[n]].face];
		dst = VESA101_ACTIVESCREEN_PTR+face_dst+0x1a6;
		row = -1;
		while(++row < 0x40) memcpy(MENU_XY(dst, row), src+0x40*row, 0x40);

		// car, 100x52
		src = bpk_carres+0x5140*racer_list[ids[n]].car+car_src;
		dst = VESA101_ACTIVESCREEN_PTR+MENU_XY(490, top_y+row_h*n);
		row = -1;
		while(++row < 0x34) memcpy(MENU_XY(dst, row), src+0x64*row, 0x64);

		face_dst += MENU_W*row_h;
		name_dst += MENU_W*row_h;
		rank_dst += MENU_W*row_h;
		car_src += 0x1450;
	}

	player_palette_apply();

	// the cars' colours, palette blocks 0x40/0x50/0xe0/0xf0 for places 1-4: the
	// player's own, a network race's players' too, in pal_copper; a CPU car's
	// and the career's AI cars' in pal_carcol (as the places 3 and 4 past the
	// race's cars, as the original)
	network = 0;
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) network = 1;
#endif // DR_MULTIPLAYER

	n = -1;
	while(++n < 4){

		own_colours = network&&((n < 2)||((int)podium_size > n))&&!multiplayer_cpu_car(ids[n]);
		palette = ((ids[n] == player_idx)||own_colours) ? pal_copper : pal_carcol;

		race_results_car_palette_build(
			podium_palette_blocks[n],
			(float)(double)palette[3*racer_list[ids[n]].color],
			(float)(double)palette[3*racer_list[ids[n]].color+0x1],
			(float)(double)palette[3*racer_list[ids[n]].color+0x2]);
	}
}
