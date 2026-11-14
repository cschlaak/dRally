#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"





static int repair_base_cost(const racer_t * racer){

	int baseCost;

	baseCost = (__DWORD__)car_data_table[racer->car].price_repair;
	if(UseWeapons != 0) baseCost /= 2;

	return baseCost;
}

static int repair_total_cost(const racer_t * racer){

	if((int)racer->damage >= 10) return repair_base_cost(racer);
	return (repair_base_cost(racer)/10)*racer->damage;
}

static int repair_message_index(int damage){

	if(damage == 0) return 0xb;
	if(damage < 10) return 0xa;
	if(damage < 20) return 0x9;
	if(damage < 30) return 0x8;
	if(damage < 40) return 0x7;
	if(damage < 50) return 0x6;
	if(damage < 60) return 0x5;
	if(damage < 70) return 0x4;
	if(damage < 80) return 0x3;
	if(damage < 90) return 0x2;
	if(damage < 100) return 0x1;
	return 0;
}

static const char40 repair_message_text[12][6] = {
	[0] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "This used to be a car, huh? Carry",
		[3] = "the rest of it in here & we'll see",
		[4] = "what can be done.",
		[5] = ""
	},
	[1] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Sorry, this vehicle is gone for",
		[3] = "good... Just kidding. Medic, fast!",
		[4] = "We've got a driver in shock.",
		[5] = ""
	},
	[2] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Don't tell me. You parked your car",
		[3] = "in a nuclear test zone? These",
		[4] = "holes need some gum, start chewing.",
		[5] = ""
	},
	[3] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Who helped you tow this piece of",
		[3] = "junk over the finish line? No",
		[4] = "sweat, this can be fixed.",
		[5] = ""
	},
	[4] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "So. Your car's sorry ass got blown",
		[3] = "clean off. Acme glue will fix your",
		[4] = "mishap-ridden day at the races.",
		[5] = ""
	},
	[5] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "As Mr. Nukem sometimes puts it:",
		[3] = "'Uh-oh, that's gotta hurt.' This",
		[4] = "calls for a screwdriver & aspirin.",
		[5] = ""
	},
	[6] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Your conveyance's methylated",
		[3] = "spirit receptacle has developed a",
		[4] = "chronic hernia, or something...",
		[5] = ""
	},
	[7] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "This is no time to rest in pieces.",
		[3] = "The race awaits! She'll be back on",
		[4] = "her wheels in no time.",
		[5] = ""
	},
	[8] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Take five, driver. A straight &",
		[3] = "simple sledgehammer job here.",
		[4] = "These percussions, gotta love 'em.",
		[5] = ""
	},
	[9] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Nothing a fresh paint-job can't",
		[3] = "fix. You'll be back on the track",
		[4] = "in a pit-stop minute.",
		[5] = ""
	},
	[10] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Got your wax coat scratched? Want",
		[3] = "to be your shining best? Hey, what-",
		[4] = "ever lights up your dashboard.",
		[5] = ""
	},
	[11] = {
		[0] = "[Repair",
		[1] = "",
		[2] = "Perfect is perfect. What ain't",
		[3] = "broken, can't be fixed. Come back",
		[4] = "after you've taken in some.",
		[5] = ""
	}
};

// SHOP REPAIR
void shop_repair_panel_draw(void){

	char 		damage_text[0x28];
	char 		repair_price_text[0x14];
	int 		repair_message_id;
	int 		total_repair_cost;
	racer_t * 	racer_list;
	racer_t * 	player_racer;


	racer_list = racers_table;
	player_racer = &racer_list[player_racer_idx];
	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(328, 253), bpk_bases4+0x6c00, 0x60, 0x60);

	frame96_blit(0x148, 0x10d, shop_repair_anim_frame, bpk_repaani);
	total_repair_cost = repair_total_cost(player_racer);

	if((int)player_racer->damage >= 0xa){

		font_render_text(bpk_f_med1a, &font_props_medium, "10", MENU_XY(410-font_text_width_heading("10"), 255));
	}
	else {

		itoa_watcom106(player_racer->damage, damage_text, 0xa);
		font_render_text(bpk_f_med1a, &font_props_medium, damage_text, MENU_XY(410-font_text_width_heading(damage_text), 255));
	}

	itoa_watcom106(total_repair_cost, damage_text, 0xa);
	strcat(strcpy(repair_price_text, "$"), damage_text);
	font_render_solid(repair_price_text, MENU_XY(font_text_width_solid(repair_price_text)+328, 335));
	
	repair_message_id = repair_message_index(player_racer->damage);

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	VESA101_16X16_FORMAT_PRINT(repair_message_text[repair_message_id][0], 170, 124);
	VESA101_16X16_FORMAT_PRINT(repair_message_text[repair_message_id][1], 170, 140);
	VESA101_16X16_FORMAT_PRINT(repair_message_text[repair_message_id][2], 170, 156);
	VESA101_16X16_FORMAT_PRINT(repair_message_text[repair_message_id][3], 170, 172);
	VESA101_16X16_FORMAT_PRINT(repair_message_text[repair_message_id][4], 170, 188);
	VESA101_16X16_FORMAT_PRINT(repair_message_text[repair_message_id][5], 170, 204);
}
