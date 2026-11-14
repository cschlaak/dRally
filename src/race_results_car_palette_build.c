#include "drally.h"
#include "drally_structs_free.h"


static int palette_shadow_tint(double step_index, double base_channel){ return ((int)(base_channel*(0.1125*step_index+0.1))<<0x10)/100; }
static int palette_highlight_tint(double step_index, double base_channel){ return ((int)(base_channel*(1.0-0.125*step_index)+7.875*step_index)<<0x10)/100; }

// SOMETHING WITH RACE RESULTS CAR COLORS
void race_results_car_palette_build(__DWORD__ palette_offset, float color_r, float color_g, float color_b){

	const int gradient_steps = 8;

	for (int step_index = 0; step_index < gradient_steps; step_index++) {

		palette_active[palette_offset+step_index].r = palette_shadow_tint((double)step_index, (double)color_r);
		palette_active[palette_offset+step_index].g = palette_shadow_tint((double)step_index, (double)color_g);
		palette_active[palette_offset+step_index].b = palette_shadow_tint((double)step_index, (double)color_b);

		palette_active[palette_offset+gradient_steps+step_index].r = palette_highlight_tint((double)step_index, (double)color_r);
		palette_active[palette_offset+gradient_steps+step_index].g = palette_highlight_tint((double)step_index, (double)color_g);
		palette_active[palette_offset+gradient_steps+step_index].b = palette_highlight_tint((double)step_index, (double)color_b);
	}
}
