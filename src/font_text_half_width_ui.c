#include "drally.h"
#include "drally_fonts.h"


int font_text_half_width_ui(const char * text){

	int 	char_index, width;


	width = 0;

	char_index = -1;
	while(text[++char_index]) width += font_props_big.props[text[char_index]-0x20];

	return width/2;
}
