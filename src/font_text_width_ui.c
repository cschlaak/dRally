#include "drally.h"
#include "drally_fonts.h"


int font_text_width_ui(const char * text){
	
	int 	char_index, text_length, total_width;


	total_width = 0;
	text_length = (int)strlen(text);

	char_index = -1;
	while(++char_index < text_length) total_width += font_props_big.props[text[char_index]-0x20];

	return total_width;
}
