#include "drally.h"



static void damage_digit_blit(__POINTER__ glyph_sheet, __DWORD__ glyph_width, __DWORD__ glyph_height, __DWORD__ glyph_row, __DWORD__ digit_index, __DWORD__ dst_offset){

	int 		pixel_x, pixel_y;
	__BYTE__ 	pixel;

	__BYTE__* s = glyph_sheet + glyph_width * glyph_height * (glyph_row + digit_index);
	__BYTE__* d = BACKBUFFER + dst_offset;
	pixel_y = glyph_height;
	do {
		pixel_x = glyph_width;
		do {
			if ((pixel = *s++) != 0) *d = pixel;
			d++;
		} while (--pixel_x);
		d += RACE_BB_STRIDE - glyph_width;	// native BACKBUFFER; glyph sizes/offsets are native too
	} while (--pixel_y);
}

// DAMAGE %
__DWORD__ hud_damage_percentage_draw(__POINTER__ glyph_sheet, __DWORD__ glyph_width, __DWORD__ glyph_height, int damage_value, __DWORD__ glyph_row, __DWORD__ dst_offset, int alignment_shift, __DWORD__ hundreds_offset){

	if(damage_value < 0) damage_value = 0;

	if((damage_value >= 0)&&(damage_value < 0xa)){			// 0...9

		if(alignment_shift > 0){
		
			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, 0, dst_offset-alignment_shift);
			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value, dst_offset+glyph_width-alignment_shift);
			
			return dst_offset+2*glyph_width-alignment_shift;
		}
		else {

			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value, dst_offset);

			return dst_offset+glyph_width;
		}
	}

	if((damage_value > 9)&&(damage_value < 0x64)){			// 10...99

		if(alignment_shift > 0){
			
			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value/10, dst_offset-alignment_shift);
			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value%10, dst_offset-alignment_shift+glyph_width);

			return dst_offset-alignment_shift+2*glyph_width;
		}
		else {

			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value/10, dst_offset+alignment_shift);
			damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value%10, dst_offset+alignment_shift+glyph_width);

			return dst_offset+alignment_shift+2*glyph_width;
		}
	}

	if((damage_value > 0x63)&&(damage_value < 0x3e8)){		// 100...999

		damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, damage_value/100, dst_offset+hundreds_offset);
		damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, (damage_value%100)/10, dst_offset+hundreds_offset+glyph_width);
		damage_digit_blit(glyph_sheet, glyph_width, glyph_height, glyph_row, (damage_value%100)%10, dst_offset+hundreds_offset+2*glyph_width);

		return dst_offset+hundreds_offset+3*glyph_width;
	}

	return dst_offset;
}
