#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "sfx.h"
#include "watcom106.h"



// MONEY ACCOUNT CHECK
__DWORD__ menu_money_account_check(int value){

	int 		n;
	char 		text[0x40];
	char 		shortfall_str[0x14];
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	if(value <= (int)player_racer->money) return 0;

	n = -1;
	while(++n < 80) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(170, n+140), 0xc4, 347);

	itoa_watcom106(value-player_racer->money, shortfall_str, 10);
	strcat(strcat(strcpy(text, "honey. [You are $"), shortfall_str), " [short.");

	VESA101_16X16_FORMAT_PRINT("No dough, no go, bro. No money,",  170, 156);
	VESA101_16X16_FORMAT_PRINT(text,                                     170, 172);
	VESA101_16X16_FORMAT_PRINT("Gotta earn it. Go do it already.", 170, 188);

	VESA101_PRESENTSCREEN();
	dRally_Sound_pushEffect(0x2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
	shop_anim_delay = 0x136;

	return 1; 
}
