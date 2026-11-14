#include "drally.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"

rgb24_t dummy_pal[0x200];

void player_palette_apply(void){
	
	__DWORD__ 	n;
	rgb24_t * 	p_pal;
	racer_t *	racer_list;
	racer_t *	player_racer;
	int		player_idx;
	int		player_color;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	player_color = player_racer->color;
	palette_menu_load();

	if(!(p_pal = ((rgb24_t *)pal_copper))) p_pal = dummy_pal;

	palette_gradient_range_set(p_pal[player_color].r, p_pal[player_color].g, p_pal[player_color].b);

	if(!(p_pal = ((rgb24_t *)pal_copper))) p_pal = dummy_pal;

	palette_gradient_accent_set(p_pal[player_color].r, p_pal[player_color].g, p_pal[player_color].b);
	
	if(!(p_pal = ((rgb24_t *)pal_bgcop))) p_pal = dummy_pal;

	n = -1;
	while(++n < 0x20){

		palette_active[0xc0+n].r = ((0x400*n*p_pal[copper_palette_scroll].r)&~0xffff)/0x64;
		palette_active[0xc0+n].g = ((0x400*n*p_pal[copper_palette_scroll].g)&~0xffff)/0x64;
		palette_active[0xc0+n].b = ((0x400*n*p_pal[copper_palette_scroll].b)&~0xffff)/0x64;
	}

	n = -1;
	while(++n < 0x10){

		palette_active[0x10+n].r = ((palette_original[0x10+n].r*palette_pulse_scale+0x8000)&~0xffff)/0x64;
		palette_active[0x10+n].g = ((palette_original[0x10+n].g*palette_pulse_scale+0x8000)&~0xffff)/0x64;
		palette_active[0x10+n].b = ((palette_original[0x10+n].b*palette_pulse_scale+0x8000)&~0xffff)/0x64;
	}
}
