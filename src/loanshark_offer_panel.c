#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"



static const char40 loanshark_info_text[5][6] = {
	[0] = {
		[0] = "[Loan of $12,000 granted.",
		[1] = "",
		[2] = "You have 3 races to pay me back the",
		[3] = "[$18,000{. Fair is fair [<GRIN>{.",
		[4] = "",
		[5] = "Press [ESC{ to go back to the shop."
	},
	[1] = {
		[0] = "[Loan of $9,000 granted.",
		[1] = "",
		[2] = "You have 3 races to pay me back the",
		[3] = "[$13,500{. Fair is fair [<GRIN>{.",
		[4] = "",
		[5] = "Press [ESC{ to go back to the shop."
	},
	[2] = {
		[0] = "[Loan of $6,000 granted.",
		[1] = "",
		[2] = "You have 3 races to pay me back the",
		[3] = "[$9,000{. Fair is fair [<GRIN>{.",
		[4] = "",
		[5] = "Press [ESC{ to go back to the shop."
	},
	[3] = {
		[0] = "[Loan of $3,000 granted.",
		[1] = "",
		[2] = "You have 3 races to pay me back the",
		[3] = "[$4,500{. Fair is fair [<GRIN>{.",
		[4] = "",
		[5] = "Press [ESC{ to go back to the shop."
	},
	[4] = {
		[0] = "[Loan of $1,500 granted.",
		[1] = "",
		[2] = "You have 3 races to pay me back the",
		[3] = "[$2,250{. Fair is fair [<GRIN>{.",
		[4] = "",
		[5] = "Press [ESC{ to go back to the shop."
	}
};


static int loanshark_offer_index(const racer_t * racer){

	return 5-racer->car;
}

// UNDERGROUND LOANSHARK INFO BOX UPDATE
void loanshark_offer_panel_draw(void){

	int 		offer_index;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;

	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	offer_index = loanshark_offer_index(player_racer);
	VESA101_16X16_FORMAT_PRINT(loanshark_info_text[offer_index][0], 170, 124);
	VESA101_16X16_FORMAT_PRINT(loanshark_info_text[offer_index][1], 170, 140);
	VESA101_16X16_FORMAT_PRINT(loanshark_info_text[offer_index][2], 170, 156);
	VESA101_16X16_FORMAT_PRINT(loanshark_info_text[offer_index][3], 170, 172);
	VESA101_16X16_FORMAT_PRINT(loanshark_info_text[offer_index][4], 170, 188);
	VESA101_16X16_FORMAT_PRINT(loanshark_info_text[offer_index][5], 170, 204);
}

void loanshark_offer_denied_panel_draw(void){

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);

	VESA101_16X16_FORMAT_PRINT("[Loan denied, Vagabond driver.",     170, 124);
	VESA101_16X16_FORMAT_PRINT("",                                   170, 140);
	VESA101_16X16_FORMAT_PRINT("This is a business, not a charity.", 170, 156);
	VESA101_16X16_FORMAT_PRINT("We don't invest in unproven wild",   170, 172);
	VESA101_16X16_FORMAT_PRINT("cards. So buzz off, bug.",           170, 188);
	VESA101_16X16_FORMAT_PRINT("",                                   170, 204);
}
