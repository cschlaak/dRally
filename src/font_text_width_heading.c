#include "drally.h"
#include "drally_fonts.h"


__DWORD__ font_text_width_heading(const char * text){

	int 	char_index, total_width;


	total_width = 0;
	char_index = -1;
	while(text[++char_index]) total_width += font_props_medium.props[text[char_index]-0x20];

	return total_width;
}
