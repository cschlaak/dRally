#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "watcom106.h"




static const char40 loanshark_panel_text[5][6] = {
	[0] = {
		[0] = "[Borrow $12,000 - Pay $18,000",
		[1] = "",
		[2] = "With better gear you'd already be",
		[3] = "on the top, eh? So how does a",
		[4] = "short-term loan of [$12,000{ sound?",
		[5] = ""
	},
	[1] = {
		[0] = "[Borrow $9,000 - Pay $13,500",
		[1] = "",
		[2] = "With better gear you'd already be",
		[3] = "on the top, eh? So how does a",
		[4] = "short-term loan of [$9,000{ sound?",
		[5] = ""
	},
	[2] = {
		[0] = "[Borrow $6,000 - Pay $9,000",
		[1] = "",
		[2] = "With better gear you'd already be",
		[3] = "on the top, eh? So how does a",
		[4] = "short-term loan of [$6,000{ sound?",
		[5] = ""
	},
	[3] = {
		[0] = "[Borrow $3,000 - Pay $4,500",
		[1] = "",
		[2] = "With better gear you'd already be",
		[3] = "on the top, eh? So how does a",
		[4] = "short-term loan of [$3,000{ sound?",
		[5] = ""
	},
	[4] = {
		[0] = "[Borrow $1,500 - Pay $2,250",
		[1] = "",
		[2] = "With better gear you'd already be",
		[3] = "on the top, eh? So how does a",
		[4] = "short-term loan of [$1,500{ sound?",
		[5] = ""
	}
};

static int loan_offer_index(const racer_t * racer){

	int offerIndex;

	offerIndex = 5-racer->car;
	if(racer->car == 0) offerIndex = 4;

	return offerIndex;
}

static int loanshark_repayment_amount(const racer_t * racer){

	int installmentsPaid;

	installmentsPaid = racer->loanshark_counter-1;

	switch(racer->loanshark_type){
	case 0:
		return (int)((((double)installmentsPaid/3.0)*6000.0)+12000.0);
	case 1:
		return (int)((((double)installmentsPaid/3.0)*4500.0)+9000.0);
	case 2:
		return (int)((((double)installmentsPaid/3.0)*3000.0)+6000.0);
	case 3:
		return (int)((((double)installmentsPaid/3.0)*1500.0)+3000.0);
	case 4:
		return (int)((((double)installmentsPaid/3.0)*750.0)+1500.0);
	default:
		return 0;
	}
}

// LOANSHARK STUFF
void market_loanshark_panel_draw(void){

	char 		repaymentText[0x50];
	char 		headerLine[0x14];
	racer_t * 	racers;
	racer_t * 	playerRacer;
	int 		player_idx;
	int 		offerIndex;

	racers = racers_table;
	player_idx = player_racer_idx;
	playerRacer = &racers[player_idx];
	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	offerIndex = loan_offer_index(playerRacer);

	if(playerRacer->loanshark_counter == -1){

		VESA101_16X16_FORMAT_PRINT(loanshark_panel_text[offerIndex][0], 170, 124);
		VESA101_16X16_FORMAT_PRINT(loanshark_panel_text[offerIndex][1], 170, 140);
		VESA101_16X16_FORMAT_PRINT(loanshark_panel_text[offerIndex][2], 170, 156);
		VESA101_16X16_FORMAT_PRINT(loanshark_panel_text[offerIndex][3], 170, 172);
		VESA101_16X16_FORMAT_PRINT(loanshark_panel_text[offerIndex][4], 170, 188);
		VESA101_16X16_FORMAT_PRINT(loanshark_panel_text[offerIndex][5], 170, 204);
	}
	else {

		itoa_watcom106(loanshark_repayment_amount(playerRacer), repaymentText, 10);

		VESA101_16X16_FORMAT_PRINT(strcat(strcat(strcpy(headerLine, "[Pay back $"), repaymentText), "."), 170, 124);
		VESA101_16X16_FORMAT_PRINT("",                                                        170, 140);
		VESA101_16X16_FORMAT_PRINT("Petrol brain, you owe me. You'd",                         170, 156);
		VESA101_16X16_FORMAT_PRINT("better be here to pay me back, or",                       170, 172);
		VESA101_16X16_FORMAT_PRINT("else we have nothing to discuss.",                        170, 188);
		VESA101_16X16_FORMAT_PRINT("",                                                        170, 204);
	}
}
