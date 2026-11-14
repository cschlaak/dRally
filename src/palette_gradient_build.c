#include "drally.h"
#include "drally_structs_free.h"

void palette_gradient_build(int palette_index, float red, float green, float blue){

	int 	step;

	step = -1;
	while(++step < 5){

		track_palette[palette_index+step].r = (int)((0.18*(double)step+0.1)*(double)red);
		track_palette[palette_index+step].g = (int)((0.18*(double)step+0.1)*(double)green);
		track_palette[palette_index+step].b = (int)((0.18*(double)step+0.1)*(double)blue);

		track_palette[palette_index+step+5].r = (int)(12.6*(double)step+(1.0-0.2*(double)step)*(double)red);
		track_palette[palette_index+step+5].g = (int)(12.6*(double)step+(1.0-0.2*(double)step)*(double)green);
		track_palette[palette_index+step+5].b = (int)(12.6*(double)step+(1.0-0.2*(double)step)*(double)blue);
	}
}
