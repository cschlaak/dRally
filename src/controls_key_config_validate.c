#include "drally.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_free.h"
#include "sfx.h"



static const __BYTE__ ReservedKeys[0xf] = { 
	DR_SCAN_P,
	DR_SCAN_TAB,
	DR_SCAN_F1,
	DR_SCAN_F2,
	DR_SCAN_F3,
	DR_SCAN_F4,
	DR_SCAN_F5,
	DR_SCAN_F6,
	DR_SCAN_F7,
	DR_SCAN_F8,
	DR_SCAN_F9,
	DR_SCAN_F10,
	DR_SCAN_F11,
	DR_SCAN_F12,
	DR_SCAN_ESCAPE
};

static __DWORD__ InvalidConfiguration(void){

	const char * msg = "Invalid key configuration!";

	memcpy(VESA101_ScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	ui_dialog_frame_draw(0x1a, 0xc2 , 0x253, 0x56, 1);
	font_print_at_xy(FONT_BIG3A, msg, 322-font_text_half_width_ui(msg), 203);
	font_print_at_xy(FONT_BIG3A, "Press any key to re-enter.", 95, 235);
	VESA101_PRESENTSCREEN();
	dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
	input_poll_key();
	input_poll_char();
	while(input_poll_key() == 0);
	input_poll_key();
	input_poll_char();
	memcpy(VESA101_ACTIVESCREEN_PTR, VESA101_ScreenBufferA, MENU_W*MENU_H);
	VESA101_PRESENTSCREEN();
	return 1;
}

__DWORD__ controls_key_config_validate(void){

	int 	n;

	n = -1;
	while(++n < 0xf){

		if(kb_control.turbo_boost == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.horn == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.steer_left == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.steer_right == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.brake == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.drop_mine == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.accelerate == ReservedKeys[n]) return InvalidConfiguration();
		if(kb_control.machine_gun == ReservedKeys[n]) return InvalidConfiguration();
	}

	if(kb_control.machine_gun == kb_control.accelerate) return InvalidConfiguration();
	if(kb_control.machine_gun == kb_control.drop_mine) return InvalidConfiguration();
	if(kb_control.machine_gun == kb_control.brake) return InvalidConfiguration();
	if(kb_control.machine_gun == kb_control.steer_right) return InvalidConfiguration();
	if(kb_control.machine_gun == kb_control.steer_left) return InvalidConfiguration();
	if(kb_control.machine_gun == kb_control.horn) return InvalidConfiguration();
	if(kb_control.machine_gun == kb_control.turbo_boost) return InvalidConfiguration();
	if(kb_control.accelerate == kb_control.drop_mine) return InvalidConfiguration();
	if(kb_control.accelerate == kb_control.brake) return InvalidConfiguration();
	if(kb_control.accelerate == kb_control.steer_right) return InvalidConfiguration();
	if(kb_control.accelerate == kb_control.steer_left) return InvalidConfiguration();
	if(kb_control.accelerate == kb_control.horn) return InvalidConfiguration();
	if(kb_control.accelerate == kb_control.turbo_boost) return InvalidConfiguration();
	if(kb_control.drop_mine == kb_control.brake) return InvalidConfiguration();
	if(kb_control.drop_mine == kb_control.steer_right) return InvalidConfiguration();
	if(kb_control.drop_mine == kb_control.steer_left) return InvalidConfiguration();
	if(kb_control.drop_mine == kb_control.horn) return InvalidConfiguration();
	if(kb_control.drop_mine == kb_control.turbo_boost) return InvalidConfiguration();
	if(kb_control.brake == kb_control.steer_right) return InvalidConfiguration();
	if(kb_control.brake == kb_control.steer_left) return InvalidConfiguration();
	if(kb_control.brake == kb_control.horn) return InvalidConfiguration();
	if(kb_control.brake == kb_control.turbo_boost) return InvalidConfiguration();
	if(kb_control.steer_right == kb_control.steer_left) return InvalidConfiguration();
	if(kb_control.steer_right == kb_control.horn) return InvalidConfiguration();
	if(kb_control.steer_right == kb_control.turbo_boost) return InvalidConfiguration();
	if(kb_control.steer_left == kb_control.horn) return InvalidConfiguration();
	if(kb_control.steer_left == kb_control.turbo_boost) return InvalidConfiguration();
	if(kb_control.horn == kb_control.turbo_boost) return InvalidConfiguration();

	return 0;
}
