#include "drally.h"
#include "drally_fonts.h"

static __DWORD__ waiting_blink_tick = 0;



void multiplayer_waiting_blink_update(void){

	const __DWORD__ blink_on_tick = 0xf;
	const __DWORD__ blink_off_tick = 0x1e;
	const __DWORD__ message_offset = 0x102be;
	const __DWORD__ message_rect_offset = 0xfb08;
	const __DWORD__ message_rect_width = 0x168;
	const __DWORD__ message_rect_height = 0x14;

	waiting_blink_tick++;

	if(waiting_blink_tick == blink_on_tick){

		menu_track_preview_blit();
		font_render_text(bpk_f_sma3a, &font_props_small, "Waiting for other players...", message_offset);
		VESA101_PRESENTRECTANGLE(message_rect_offset, VESA101_ACTIVESCREEN_PTR+message_rect_offset, message_rect_width, message_rect_height);
	}

	if(waiting_blink_tick == blink_off_tick){

		menu_track_preview_blit();
		font_render_text(bpk_f_sma3b, &font_props_small, "Waiting for other players...", message_offset);
		VESA101_PRESENTRECTANGLE(message_rect_offset, VESA101_ACTIVESCREEN_PTR+message_rect_offset, message_rect_width, message_rect_height);
		waiting_blink_tick = 0;
	}
}
