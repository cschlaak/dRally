#include "drally.h"
#include "drally_structs_free.h"

static __DWORD__ drug_effect_angle = 0;

	// The world view starts at screen column 0 (the side panel is a
	// half-size overlay drawn after this effect -- see race_view.c).
	static const int view_x = 0;
	// Race-context only (the drug pickup effect is only ever active during a
	// race), so this targets the race view's own native-resolution buffer,
	// not the classic VGA13_ACTIVESCREEN cinem.c/attract-mode/intro use --
	// see drally_display.h's RACE_VGA13 comment.
	//
	// The original worked on 2x2 classic-pixel cells (100 rows x
	// (320-view_x)/2 columns, 16-bit W() writes). The native
	// version keeps the finer look of the 2x port: one cell per classic
	// pixel (200 rows x (320-view_x) columns), each drawn as an
	// RS_X(1) x RS_Y(1) native block. All cell/offset/bounds math below is in
	// classic-pixel units (shift_x/shift_y: the trig-table wobble displacement
	// in classic pixels); only the final copy scales to native. The angle
	// stepping / trig-table indexing is resolution-independent and matches
	// the 2x port exactly.

// DRUGGED
void race_drug_effect_distortion(void){

	__DWORD__ 	phase_x;	// unsigned on purpose: it can go "negative" and is reduced with an unsigned %
	int 	i, j, k, m, angle, phase_y, shift_x, shift_y, src_col, src_row, sub_row;
	__BYTE__ *	dst;
	static __BYTE__ *	src_screen;	// copy of the composed (zoomed world + HUD) frame


	if(!src_screen) src_screen = (__BYTE__ *)malloc(RACE_SCREEN_W*RACE_SCREEN_H);
	if(!src_screen) return;
	memcpy(src_screen, RACE_VGA13_ACTIVESCREEN, RACE_SCREEN_W*RACE_SCREEN_H);

	drug_effect_angle += 3;
	drug_effect_angle %= 360;


	m = drug_effect_angle;
	j = -1;
	while(++j < 200){

		m += 2*(trig_lookup_table[2*drug_effect_angle]+2000);
		m %= 0x5a000;

		angle = drug_effect_angle+0x4b;
		phase_x = 0x100*trig_lookup_table[2*drug_effect_angle+j+1];

		k = 0x140-view_x;

		i = -1;
		while(++i < k){

			angle++;
			angle %= 360;

			phase_y = 0x100*trig_lookup_table[angle]+m;
			shift_y = trig_lookup_table[(phase_y>>0xa)+360]>>7;
			shift_x = trig_lookup_table[((int)phase_x>>0xa)+360]>>8;

			phase_x += 2*(trig_lookup_table[drug_effect_angle+125]+2000);
			phase_x %= 0x5a000;

			src_col = shift_x+view_x+i;
			src_row = shift_y+j;
			dst = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*RS_Y(j)+RS_X(view_x+i);

			if((src_col < view_x)||(src_col >= 0x140)||(src_row < 0)||(src_row >= 0xc8)){

				sub_row = -1;
				while(++sub_row < RACE_SCALE_Y) memset(dst+RACE_SCREEN_W*sub_row, 0, RS_X(1));
			}
			else {

				sub_row = -1;
				while(++sub_row < RACE_SCALE_Y) memcpy(dst+RACE_SCREEN_W*sub_row, src_screen+RACE_SCREEN_W*(RS_Y(src_row)+sub_row)+RS_X(src_col), RS_X(1));
			}
		}
	}
}
