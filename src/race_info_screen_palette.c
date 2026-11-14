#include "drally.h"
#include "drally_structs_free.h"

static palette_rgb_t race_palette_fixed[0x100];





static __DWORD__ palette_channel_to_fixed(__BYTE__ channel_value){

	return ((__DWORD__)channel_value << 0x10) / 63;
}

static __BYTE__ palette_color_fade_out(__DWORD__ base_value, __DWORD__ fade_scale, __DWORD__ channel_target){

	base_value = fade_scale / 0x10000 * base_value;
	channel_target <<= 0x10;
	channel_target -= base_value;
	channel_target += 0x8000;
	channel_target = (int)channel_target>>0x10;

	return channel_target&0xff;
}

void race_info_palette_zero_and_load(void){

	int 		n;


	n = -1;
	while(++n < 0x100){

		__DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);
		race_palette_fixed[n].r = palette_channel_to_fixed(race_palette[n].r);
		race_palette_fixed[n].g = palette_channel_to_fixed(race_palette[n].g);
		race_palette_fixed[n].b = palette_channel_to_fixed(race_palette[n].b);
	}
}

// RACE F1 INFOSCREENS COLORS
void race_info_palette_apply(void){

	int 		n;

	n = -1;
	while(++n < 0x100){

		race_palette_fixed[n].r = palette_channel_to_fixed(race_palette[n].r);
		race_palette_fixed[n].g = palette_channel_to_fixed(race_palette[n].g);
		race_palette_fixed[n].b = palette_channel_to_fixed(race_palette[n].b);
	}
}

// RACE, INFO SCREEN FADE IN
void race_info_screen_fade_in(void){



	info_screen_fade_step++;

	palette_scaled_set(race_palette_fixed, 0, 0x100, 0x10000*info_screen_fade_step);
}

// RACE, INFO SCREEN FADE OUT
void race_info_screen_fade_out(void){

	__DWORD__ 	rr, gg, bb;
	int 		n;


	info_screen_fade_step++;

	n = -1;
	while(++n < 0x100){

		rr = palette_color_fade_out(race_palette_fixed[n].r, 0x10000*info_screen_fade_step, race_palette[n].r);
		gg = palette_color_fade_out(race_palette_fixed[n].g, 0x10000*info_screen_fade_step, race_palette[n].g);
		bb = palette_color_fade_out(race_palette_fixed[n].b, 0x10000*info_screen_fade_step, race_palette[n].b);

		__DISPLAY_SET_PALETTE_COLOR(bb, gg, rr, n);
	}
}
