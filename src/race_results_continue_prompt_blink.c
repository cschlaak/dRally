#include "drally.h"
#include "drally_fonts.h"

static __DWORD__ continue_prompt_blink_tick = 0;



// RACE RESULTS, PRESS ANY KEY TO CONTINUE BLINKING
void race_results_continue_prompt_blink_update(void){

	const __DWORD__ blink_on_tick = 0x1e;
	const __DWORD__ blink_cycle_tick = 0x3c;
	const __DWORD__ prompt_rect_offset = 0x46b62;
	const __DWORD__ prompt_rect_width = 0x10e;
	const __DWORD__ prompt_rect_height = 0x10;


	continue_prompt_blink_tick++;

	if(continue_prompt_blink_tick == blink_on_tick){

		race_results_continue_prompt_bg_restore();
		font_print_at_xy(FONT_SMA3B, "Press any key to continue...", 366, 452);
		VESA101_PRESENTRECTANGLE(prompt_rect_offset, VESA101_ACTIVESCREEN_PTR+prompt_rect_offset, prompt_rect_width, prompt_rect_height);
	}

	if(continue_prompt_blink_tick == blink_cycle_tick){

		race_results_continue_prompt_bg_restore();
		font_print_at_xy(FONT_SMA3A, "Press any key to continue...", 366, 452);
		VESA101_PRESENTRECTANGLE(prompt_rect_offset, VESA101_ACTIVESCREEN_PTR+prompt_rect_offset, prompt_rect_width, prompt_rect_height);
		continue_prompt_blink_tick = 0;
	}
}
