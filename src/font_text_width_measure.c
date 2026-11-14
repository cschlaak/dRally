#include "drally.h"
#include "drally_fonts.h"


int font_text_width_measure(const char * text){

	int 	char_index, total_width;

	total_width = 0;
	char_index = -1;
	while(text[++char_index]) total_width += font_props_small.props[text[char_index]-0x20];

	return total_width;
}
