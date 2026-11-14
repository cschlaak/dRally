#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"



static const char40 market_item_info_text[4][6] = {
	[0] = {
		[0] = "[Mines",
		[1] = "",
		[2] = "Sow these seeds of destruction",
		[3] = "after a blind bend where headlight",
		[4] = "eyes are tire-smoke tired.",
		[5] = ""
	},
	[1] = {
		[0] = "[Spiked Bumpers",
		[1] = "",
		[2] = "Nothing wakes you up like an enemy",
		[3] = "car, closing in to give you",
		[4] = "a sharp kiss with spiked bumpers.",
		[5] = ""
	},
	[2] = {
		[0] = "[Rocket Fuel",
		[1] = "",
		[2] = "This nectar in the veins of your",
		[3] = "vehicle takes you right into",
		[4] = "orbit, real speedy like.",
		[5] = ""
	},
	[3] = {
		[0] = "[Sabotage",
		[1] = "",
		[2] = "Do you have bad luck always riding",
		[3] = "shotgun? Time for that golden",
		[4] = "racer boy to get some. Right?",
		[5] = ""
	}
};

static const char40 purchase_result_text[4][6] = {
	[0] = {
		[0] = "[8 Mines loaded into your car",
		[1] = "",
		[2] = "Now those rival wheels will reap",
		[3] = "only burning engine death, and",
		[4] = "that road will be all yours.",
		[5] = ""
	},
	[1] = {
		[0] = "[Spiked bumpers installed",
		[1] = "",
		[2] = "Now you are saying: 'Stay back or",
		[3] = "you sorry, you dead.' Now that's",
		[4] = "the attitude.",
		[5] = ""
	},
	[2] = {
		[0] = "[Rocket Fuel bought",
		[1] = "",
		[2] = "Warning! We're talking 'bout a",
		[3] = "backdraft barbecue party here.",
		[4] = "[Using the fuel causes damage!{",
		[5] = ""
	},
	[3] = {
		[0] = "[Sabotage in progress",
		[1] = "",
		[2] = "Sweet deal. Now your arch-racing-",
		[3] = "rival will tailslide down that",
		[4] = "vile road to wreckhood oblivion.",
		[5] = ""
	}
};

// The market's text box: six lines in the 16x16 font.
static void market_text_box_draw(const char40 * lines){

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	VESA101_16X16_FORMAT_PRINT(lines[0], 170, 124);
	VESA101_16X16_FORMAT_PRINT(lines[1], 170, 140);
	VESA101_16X16_FORMAT_PRINT(lines[2], 170, 156);
	VESA101_16X16_FORMAT_PRINT(lines[3], 170, 172);
	VESA101_16X16_FORMAT_PRINT(lines[4], 170, 188);
	VESA101_16X16_FORMAT_PRINT(lines[5], 170, 204);
}

// MARKET STUFF INFO BOX DESCRIPTION
void market_item_info_box_draw(int itemIndex){

	market_text_box_draw(market_item_info_text[itemIndex]);
}

// what the item bought does
void market_purchase_result_panel_draw(int itemIndex){

	market_text_box_draw(purchase_result_text[itemIndex]);
}
