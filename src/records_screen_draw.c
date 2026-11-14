#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



void records_screen_draw_page(__DWORD__ records_page_index){

	char 		text[0x48], min_str[0x14], sec_str[0x14], sec100_str[0x14];
	__DWORD__ 	offset;
	__BYTE__ 	px;
	int 		i, j, n, x, y;


	offset = 0x14c80;
	while(offset != 0x19500){

		memcpy(VESA101_ACTIVESCREEN_PTR+offset+0xe1, VESA101_BACKGROUND+offset+0xe1, 0x17d);
		offset += MENU_W;
	}

	offset = 0x20300;
	while(offset != 0x34800){

		memcpy(VESA101_ACTIVESCREEN_PTR+offset+0xe0, VESA101_BACKGROUND+offset+0xe0, 0x170);
		offset += MENU_W;
	}

	j = -1;
	while(++j < 0x44){

		i = -1;
		while(++i < MENU_W){

			if((px = bpk_recobar[MENU_XY(i, j)]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(i, j+132)] = px;
		}
	}

	strcpy(text, track_display_names[records_page_index]);
	x = 0x1559d-(font_text_width_ui(text)>>1);
	y = x/MENU_W;
	x = x%MENU_W;
	font_print_at_xy(FONT_BIG3A, text, x, y);

	n = -1;
	while(++n < 6){

		strcpy(text, car_data_table[5-n].name);
		strupr_watcom106(text);
		x = 0x208e4+0x3700*n;
		y = x/MENU_W;
		x = x%MENU_W;
		font_print_at_xy(FONT_MED1A, text, x, y);
		strcpy(text, race_records[5-n][records_page_index].name);
		strupr_watcom106(text);
		x = 0x20968+0x3700*n;
		y = x/MENU_W;
		x = x%MENU_W;
		font_print_at_xy(FONT_MED1A, text, x, y);
		itoa_watcom106(race_records[5-n][records_page_index].min, min_str, 0xa);
		itoa_watcom106(race_records[5-n][records_page_index].sec, sec_str, 0xa);
		itoa_watcom106(race_records[5-n][records_page_index].sec100, sec100_str, 0xa);

		// pad single digits with a leading zero
		if(strlen(min_str) == 1){

			min_str[2] = 0;
			min_str[1] = min_str[0];
			min_str[0] = '0';
		}

		if(strlen(sec_str) == 1){
				
			sec_str[2] = 0;
			sec_str[1] = sec_str[0];
			sec_str[0] = '0';
		}

		if(strlen(sec100_str) == 1){

			sec100_str[2] = 0;
			sec100_str[1] = sec100_str[0];
			sec100_str[0] = '0';
		}

		strcpy(text, min_str);
		strcat(text, ":");
		strcat(text, sec_str);
		strcat(text, ".");
		strcat(text, sec100_str);
		x = 0x20a02+0x3700*n;
		y = x/MENU_W;
		x = x%MENU_W;
		font_print_at_xy(FONT_MED1A, text, x, y);
	}
}
