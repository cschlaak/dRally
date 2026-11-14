#include "drally.h"
#include "drmemory.h"
#include "drally_structs_free.h"
#include "race_loose_assets.h"

	// Race-context only (F1 info screen only ever shows mid-race), so this
	// targets the race view's own native buffer -- see drally_display.h's
	// RACE_VGA13 comment.

	static __BYTE__ race_key_label_table[0xf00];
	static __POINTER__ saved_screen;


// Native text position from a classic 320-wide screen offset (row*0x140+col,
// the original game's constants): same row/col, scaled.
#define INFO_SCREEN_AT(classic_offset)	(RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*RS_Y((classic_offset)/0x140)+RS_X((classic_offset)%0x140))

// Loads a 320x200 (classic) info-screen background straight from its
// native loose GIF (see race_loose_assets.h) into the native screen.
static void race_info_screen_bg_load(int id){

	race_loose_image_load(id, RACE_VGA13_ACTIVESCREEN);
}

// 0x3f frames of palette fade (in or out).
static void race_info_screen_fade_frames(void (*fade_step)(void)){

	int 	n;

	n = -1;
	while(++n < 0x3f){

		timing_wait_one_frame();
		fade_step();
	}
}

// Polls input until any key is down in kmap[].
static void race_info_screen_wait_key(void){

	__DWORD__ 	key_sum;
	int 		n;

	key_sum = 0;
	while(1){

		__GET_FRAME_COUNTER();

		n = -1;
		while(++n < 0x100) key_sum += kmap[n];

		if(key_sum != 0) break;
	}
}

// INFO SCREEN
void race_info_screen_controls(void){

	char 	line[0x3c];



	strcpy(race_key_label_table+0x00f, "..........ESC");
	strcpy(race_key_label_table+0x01e, "............1");
	strcpy(race_key_label_table+0x02d, "............2");
	strcpy(race_key_label_table+0x03c, "............3");
	strcpy(race_key_label_table+0x04b, "............4");
	strcpy(race_key_label_table+0x05a, "............5");
	strcpy(race_key_label_table+0x069, "............6");
	strcpy(race_key_label_table+0x078, "............7");
	strcpy(race_key_label_table+0x087, "............8");
	strcpy(race_key_label_table+0x096, "............9");
	strcpy(race_key_label_table+0x0a5, "............0");
	strcpy(race_key_label_table+0x0b4, "........MINUS");
	strcpy(race_key_label_table+0x0c3, "........EQUAL");
	strcpy(race_key_label_table+0x0d2, "....BACKSPACE");
	strcpy(race_key_label_table+0x0e1, "..........TAB");
	strcpy(race_key_label_table+0x0f0, "............Q");
	strcpy(race_key_label_table+0x0ff, "............W");
	strcpy(race_key_label_table+0x10e, "............E");
	strcpy(race_key_label_table+0x11d, "............R");
	strcpy(race_key_label_table+0x12c, "............T");
	strcpy(race_key_label_table+0x13b, "............Y");
	strcpy(race_key_label_table+0x14a, "............U");
	strcpy(race_key_label_table+0x159, "............I");
	strcpy(race_key_label_table+0x168, "............O");
	strcpy(race_key_label_table+0x177, "............P");
	strcpy(race_key_label_table+0x186, ".LEFT BRACKET");
	strcpy(race_key_label_table+0x195, "RIGHT BRACKET");
	strcpy(race_key_label_table+0x1a4, "........ENTER");
	strcpy(race_key_label_table+0x1b3, ".LEFT CONTROL");
	strcpy(race_key_label_table+0x1c2, "............A");
	strcpy(race_key_label_table+0x1d1, "............S");
	strcpy(race_key_label_table+0x1e0, "............D");
	strcpy(race_key_label_table+0x1ef, "............F");
	strcpy(race_key_label_table+0x1fe, "............G");
	strcpy(race_key_label_table+0x20d, "............H");
	strcpy(race_key_label_table+0x21c, "............J");
	strcpy(race_key_label_table+0x22b, "............K");
	strcpy(race_key_label_table+0x23a, "............L");
	strcpy(race_key_label_table+0x249, "....SEMICOLON");
	strcpy(race_key_label_table+0x258, ".........TICK");
	strcpy(race_key_label_table+0x267, "...APOSTROPHE");
	strcpy(race_key_label_table+0x276, "...LEFT SHIFT");
	strcpy(race_key_label_table+0x285, "....BACKSLASH");
	strcpy(race_key_label_table+0x294, "............Z");
	strcpy(race_key_label_table+0x2a3, "............X");
	strcpy(race_key_label_table+0x2b2, "............C");
	strcpy(race_key_label_table+0x2c1, "............V");
	strcpy(race_key_label_table+0x2d0, "............B");
	strcpy(race_key_label_table+0x2df, "............N");
	strcpy(race_key_label_table+0x2ee, "............M");
	strcpy(race_key_label_table+0x2fd, "........COMMA");
	strcpy(race_key_label_table+0x30c, ".......PERIOD");
	strcpy(race_key_label_table+0x31b, "........SLASH");
	strcpy(race_key_label_table+0x32a, "..RIGHT SHIFT");
	strcpy(race_key_label_table+0x339, "..KEYPAD-STAR");
	strcpy(race_key_label_table+0x348, ".....LEFT ALT");
	strcpy(race_key_label_table+0x357, "........SPACE");
	strcpy(race_key_label_table+0x366, ".....CAPSLOCK");
	strcpy(race_key_label_table+0x375, "...........F1");
	strcpy(race_key_label_table+0x384, "...........F2");
	strcpy(race_key_label_table+0x393, "...........F3");
	strcpy(race_key_label_table+0x3a2, "...........F4");
	strcpy(race_key_label_table+0x3b1, "...........F5");
	strcpy(race_key_label_table+0x3c0, "...........F6");
	strcpy(race_key_label_table+0x3cf, "...........F7");
	strcpy(race_key_label_table+0x3de, "...........F8");
	strcpy(race_key_label_table+0x3ed, "...........F9");
	strcpy(race_key_label_table+0x3fc, "..........F10");
	strcpy(race_key_label_table+0x40b, "......NUMLOCK");
	strcpy(race_key_label_table+0x41a, "...SCROLLLOCK");
	strcpy(race_key_label_table+0x429, ".....KEYPAD-7");
	strcpy(race_key_label_table+0x438, ".....KEYPAD-8");
	strcpy(race_key_label_table+0x447, ".....KEYPAD-9");
	strcpy(race_key_label_table+0x456, ".KEYPAD-MINUS");
	strcpy(race_key_label_table+0x465, ".....KEYPAD-4");
	strcpy(race_key_label_table+0x474, ".....KEYPAD-5");
	strcpy(race_key_label_table+0x483, ".....KEYPAD-6");
	strcpy(race_key_label_table+0x492, "..KEYPAD-PLUS");
	strcpy(race_key_label_table+0x4a1, ".....KEYPAD-1");
	strcpy(race_key_label_table+0x4b0, ".....KEYPAD-2");
	strcpy(race_key_label_table+0x4bf, ".....KEYPAD-3");
	strcpy(race_key_label_table+0x4ce, ".....KEYPAD-0");
	strcpy(race_key_label_table+0x4dd, "...KEYPAD-DEL");
	strcpy(race_key_label_table+0x4ec, ".......SYSREQ");
	strcpy(race_key_label_table+0x519, "..........F11");
	strcpy(race_key_label_table+0x528, "..........F12");
	strcpy(race_key_label_table+0x924, ".KEYPAD-ENTER");
	strcpy(race_key_label_table+0x933, "RIGHT CONTROL");
	strcpy(race_key_label_table+0xa9b, ".KEYPAD-SLASH");
	strcpy(race_key_label_table+0xab9, ".....PRINTSCR");
	strcpy(race_key_label_table+0xac8, "....RIGHT ALT");
	strcpy(race_key_label_table+0xba9, ".........HOME");
	strcpy(race_key_label_table+0xbb8, ".....UP ARROW");
	strcpy(race_key_label_table+0xbc7, "......PAGE UP");
	strcpy(race_key_label_table+0xbe5, "...LEFT ARROW");
	strcpy(race_key_label_table+0xc03, "..RIGHT ARROW");
	strcpy(race_key_label_table+0xc21, "..........END");
	strcpy(race_key_label_table+0xc30, "...DOWN ARROW");
	strcpy(race_key_label_table+0xc3f, "....PAGE DOWN");
	strcpy(race_key_label_table+0xc4e, "..........INS");
	strcpy(race_key_label_table+0xc5d, "..........DEL");
	
	// Native save/restore of whatever's currently on RACE_VGA13 (too big for
	// the shared bpk_entry_temp_buf scratch at native resolution).
	saved_screen = allocateMemory(RACE_SCREEN_W*RACE_SCREEN_H);
	memcpy(saved_screen, RACE_VGA13_ACTIVESCREEN, RACE_SCREEN_W*RACE_SCREEN_H);
	memcpy(race_palette, track_palette, 0x300);
	info_screen_fade_step = 0;
	race_info_palette_apply();

	race_info_screen_fade_frames(race_info_screen_fade_out);

	race_info_screen_bg_load(RL_KEYCOM3);
	bpa_read_entry("ENGINE.BPA", (__POINTER__)race_palette, 0x300 /* sizeof(race_palette) */, "KEYCOM3.PAL");
	race_text6x6_draw(INFO_SCREEN_AT(0x0a3c), RACE_SCREEN_W, "     GLOBAL KEY-DEFINITIONS");
	race_text6x6_draw(INFO_SCREEN_AT(0x193c), RACE_SCREEN_W, "   TAB.............STATUS BAR");
	race_text6x6_draw(INFO_SCREEN_AT(0x20bc), RACE_SCREEN_W, "   F1.............INFO SCREEN");
	race_text6x6_draw(INFO_SCREEN_AT(0x283c), RACE_SCREEN_W, "   F2............MUSIC ON/OFF");
	race_text6x6_draw(INFO_SCREEN_AT(0x2fbc), RACE_SCREEN_W, "   F3..............SFX ON/OFF");
	race_text6x6_draw(INFO_SCREEN_AT(0x373c), RACE_SCREEN_W, "   F4................TEXTURES");
	race_text6x6_draw(INFO_SCREEN_AT(0x3ebc), RACE_SCREEN_W, "   F5.................SHADOWS");
	race_text6x6_draw(INFO_SCREEN_AT(0x463c), RACE_SCREEN_W, "   P....................PAUSE");
	race_text6x6_draw(INFO_SCREEN_AT(0x5a3c), RACE_SCREEN_W, "      KEYBOARD DEFINITIONS");
	race_text6x6_draw(INFO_SCREEN_AT(0x693c), RACE_SCREEN_W, strcat(strcpy(line, "   ACCELERATE..."), race_key_label_table+0xf*kb_control.accelerate));
	race_text6x6_draw(INFO_SCREEN_AT(0x70bc), RACE_SCREEN_W, strcat(strcpy(line, "   BRAKE........"), race_key_label_table+0xf*kb_control.brake));
	race_text6x6_draw(INFO_SCREEN_AT(0x783c), RACE_SCREEN_W, strcat(strcpy(line, "   STEER LEFT..."), race_key_label_table+0xf*kb_control.steer_left));
	race_text6x6_draw(INFO_SCREEN_AT(0x7fbc), RACE_SCREEN_W, strcat(strcpy(line, "   STEER RIGHT.."), race_key_label_table+0xf*kb_control.steer_right));
	race_text6x6_draw(INFO_SCREEN_AT(0x873c), RACE_SCREEN_W, strcat(strcpy(line, "   TURBO BOOST.."), race_key_label_table+0xf*kb_control.turbo_boost));
	race_text6x6_draw(INFO_SCREEN_AT(0x8ebc), RACE_SCREEN_W, strcat(strcpy(line, "   MACHINE GUN.."), race_key_label_table+0xf*kb_control.machine_gun));
	race_text6x6_draw(INFO_SCREEN_AT(0x963c), RACE_SCREEN_W, strcat(strcpy(line, "   DROP MINE...."), race_key_label_table+0xf*kb_control.drop_mine));
	race_text6x6_draw(INFO_SCREEN_AT(0x9dbc), RACE_SCREEN_W, strcat(strcpy(line, "   HORN........."), race_key_label_table+0xf*kb_control.horn));
	info_screen_fade_step = 0;
	race_info_palette_apply();

	race_info_screen_fade_frames(race_info_screen_fade_in);

	memset(kmap, 0, 0x100);
	race_info_screen_wait_key();

	info_screen_fade_step = 0;
	race_info_palette_apply();

	race_info_screen_fade_frames(race_info_screen_fade_out);

	race_info_screen_bg_load(RL_INFO2);
	bpa_read_entry("ENGINE.BPA", (__POINTER__)race_palette, 0x300 /* sizeof(race_palette) */, "INFO2.PAL");
	info_screen_fade_step = 0;
	race_info_palette_apply();
		
	race_info_screen_fade_frames(race_info_screen_fade_in);

	memset(kmap, 0, 0x100);
		
	race_info_screen_wait_key();

	info_screen_fade_step = 0;
	race_info_palette_apply();

	race_info_screen_fade_frames(race_info_screen_fade_out);

	memcpy(RACE_VGA13_ACTIVESCREEN, saved_screen, RACE_SCREEN_W*RACE_SCREEN_H);
	dRMemory_free(saved_screen);
	memcpy(race_palette, track_palette, 0x300);
	info_screen_fade_step = 0;
	race_info_palette_apply();

	race_info_screen_fade_frames(race_info_screen_fade_in);

	memset(kmap, 0, 0x100);
}
