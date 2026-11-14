#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



static int loanshark_repayment_due(__DWORD__ loansharkType){

	switch(loansharkType){
	case 0:
		return 18000;
	case 1:
		return 13500;
	case 2:
		return 9000;
	case 3:
		return 4500;
	case 4:
		return 2250;
	default:
		return 0;
	}
}

__DWORD__ loanshark_repayment_event_apply(void){

	int 		i, j;
	int 		repayment_due;
	int 		debt_overdue;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	repayment_due = loanshark_repayment_due(player_racer->loanshark_type);
	debt_overdue = ((int)player_racer->money < repayment_due);
	ui_dialog_frame_draw(0x21, 0x83, 0x1e2, 0xe6, 1);

	j = -1;
	while(++j < 0x60){

		i = -1;
		while(++i < 0x60) VESA101_ACTIVESCREEN_PTR[MENU_XY(i+45, j+184)] = bpk_dealer2b[0x60*j+i];
	}

	if(debt_overdue){

		VESA101_16X16_FORMAT_PRINT("",                                          128, 136);
		VESA101_16X16_FORMAT_PRINT("     [It's pay-back time, driver.",         128, 152);
		VESA101_16X16_FORMAT_PRINT("",                                          128, 168);
		VESA101_16X16_FORMAT_PRINT("     Tut tut, hotshot, [I can't see my",    128, 184);
		VESA101_16X16_FORMAT_PRINT("     [money anywhere.{ I ain't amused,",    128, 200);
		VESA101_16X16_FORMAT_PRINT("     joker. A deal is a deal. I got a",     128, 216);
		VESA101_16X16_FORMAT_PRINT("     reputation to look after. Too bad.",   128, 232);
		VESA101_16X16_FORMAT_PRINT("     Nothing personal, but [I got to hurt", 128, 248);
		VESA101_16X16_FORMAT_PRINT("     [you some now.{ Hurt 'im, boyz.",      128, 264);
		VESA101_16X16_FORMAT_PRINT("",                                          128, 280);

		player_penalty_apply();
	}
	else {

		VESA101_16X16_FORMAT_PRINT("",                                          128, 136);
		VESA101_16X16_FORMAT_PRINT("     [It's pay-back time, driver.",         128, 152);
		VESA101_16X16_FORMAT_PRINT("",                                          128, 168);
		VESA101_16X16_FORMAT_PRINT("     This is what I like to see, a guy",    128, 184);
		VESA101_16X16_FORMAT_PRINT("     who keeps his part of the bargain.",   128, 200);
		VESA101_16X16_FORMAT_PRINT("     Ah, the sweet smell of money. Come",   128, 216);
		VESA101_16X16_FORMAT_PRINT("     to papa, my babies. [Real nice doing", 128, 232);
		VESA101_16X16_FORMAT_PRINT("     [business with you{, thunderboy.{",    128, 248);
		VESA101_16X16_FORMAT_PRINT("     Thanks, and good racing riddance.",    128, 264);
		VESA101_16X16_FORMAT_PRINT("",                                          128, 280);

		player_racer->money -= repayment_due;
	}

	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);

	return 0;
}
