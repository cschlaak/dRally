#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_keyboard.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"
#include "sfx.h"
#include "multiplayer_cpu.h"


static int shop_player_is_points_leader(const racer_t * racer_list, int player_idx){

	int racer_n;
	__DWORD__ best_other_points;

	best_other_points = 0;
	racer_n = -1;
	while(++racer_n < 0x14){

		if((racer_n != player_idx)&&((int)best_other_points < (int)racer_list[racer_n].points)){

			best_other_points = racer_list[racer_n].points;
		}
	}

	return ((int)best_other_points < (int)racer_list[player_idx].points);
}

static void shop_draw_yes_no_labels(int yes_selected){

	if(yes_selected != 0){

		font_print_at_xy(FONT_BIG3A, "yes", 240, 185);
		font_print_at_xy(FONT_BIG3B, "no", 410, 185);
	}
	else {

		font_print_at_xy(FONT_BIG3B, "yes", 240, 185);
		font_print_at_xy(FONT_BIG3A, "no", 410, 185);
	}
}

// The car the player picks in the market, one frame of its animation.
static void shop_selected_car_animate(void){

	frame96_blit(0x10, 0x8d, car_anim_frame, bpk_car_frames[shop_selected_car_idx]);
	VESA101_PRESENTRECTANGLE(MENU_XY(16, 141), VESA101_ACTIVESCREEN_PTR+MENU_XY(16, 141), 0x60, 0x40);
	car_anim_frame++;
}

// What the old car and its upgrades are worth: a quarter of what was spent, less its repair, rounded down to 10.
static __DWORD__ shop_trade_in_value(const racer_t * player_racer){

	__DWORD__ 	trade_in, repair_unit, repair_cost;
	char 		num_str[0x14];

	/* Trade-in starts from 25% of accumulated refund value. */
	trade_in = (player_racer->refund+3)/4;
	/* Repair depreciation is applied before buy-back value is shown. */
	repair_unit = (int)car_data_table[player_racer->car].price_repair/10;
	repair_cost = player_racer->damage*repair_unit;

	if(UseWeapons != 0) repair_cost = (int)repair_cost/4;

	trade_in -= repair_cost;
	if((int)trade_in < 0) trade_in = 0;

	/* Keep legacy behavior: round trade-in down to nearest 10. */
	itoa_watcom106(trade_in, num_str, 10);
	num_str[strlen(num_str)-1] = '0';
	return atoi(num_str);
}

// "Purchase it ?" -- the yes/no question about the selected car: 1 for yes.
static int shop_buy_car_confirm(__DWORD__ trade_in, const cardata_t * selected_car_data){

	char 		text[0x3c];
	char 		num_str[0x14];
	__DWORD__ 	cursor_offset;
	__DWORD__ 	no_selected;
	__DWORD__ 	dialog_done;
	int 		n;

	dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	itoa_watcom106(trade_in, num_str, 0xa);
	font_print_at_xy(FONT_SMA3C, strcat(strcat(strcpy(text, "You would get a $"), num_str), " refund"), 170, 124);
	font_print_at_xy(FONT_SMA3C, strcpy(text, "from your old car and upgrades."), 170, 140);

	if((int)(selected_car_data->price-trade_in) >= 0){

		itoa_watcom106(selected_car_data->price-trade_in, num_str, 0xa);
		font_print_at_xy(FONT_SMA3C, strcat(strcat(strcat(strcpy(text, selected_car_data->name), " would cost "), "$") , num_str), 170, 156);
		font_print_at_xy(FONT_SMA3C, strcpy(text, "Purchase it ?"), 170, 172);
	}
	else {

		itoa_watcom106(trade_in-selected_car_data->price, num_str, 0xa);
		font_print_at_xy(FONT_SMA3C, strcat(strcat(strcpy(text, "Money returned: "), "$"), num_str), 170, 156);
		font_print_at_xy(FONT_SMA3C, strcat(strcat(strcpy(text, "Buy a "), selected_car_data->name), " ?"), 170, 172);
	}

	shop_draw_yes_no_labels(1);
	VESA101_PRESENTSCREEN();

	no_selected = 0;
	dialog_done = 0;
	while(dialog_done == 0){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		shop_selected_car_animate();
		cursor_offset = 0xaa*no_selected+0x1e0d9;	// the spinning tire next to yes / no

		if((int)car_anim_frame > 0x3f) car_anim_frame = 0;

		n = -1;
		while(++n < 0x14) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(cursor_offset, n), 0xc4, 0x14);
		menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+cursor_offset, bpk_cursor+0x190*cursor_anim_frame, 0x14, 0x14);

		VESA101_PRESENTRECTANGLE(MENU_XY(165, 192), VESA101_ACTIVESCREEN_PTR+MENU_XY(165, 192), 0x14f, 0x1c);
		cursor_anim_frame++;

		if((int)cursor_anim_frame > 0x31) cursor_anim_frame = 0;

		switch(input_poll_key()){
		case DR_SCAN_ESCAPE:
			no_selected = 1;
			dialog_done = -1;
			break;
		case DR_SCAN_ENTER:
		case DR_SCAN_KP_ENTER:
			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			dialog_done = -1;
			break;
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_Y:
		case DR_SCAN_LEFT:
		case DR_SCAN_KP_4:
			if(no_selected == 1) dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);

			no_selected = 0;
			n = -1;
			while(++n < 0x19) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(168, n+192), 0xc4, 0x14f);

			shop_draw_yes_no_labels(1);
			break;
		case DR_SCAN_N:
		case DR_SCAN_RIGHT:
		case DR_SCAN_KP_6:
			if(no_selected == 0) dRally_Sound_pushEffect(1, SFX_CLICK_2, 0, sfx_volume, 0x28000, 0x8000);

			no_selected = 1;
			n = -1;
			while(++n < 0x19) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(168, n+192), 0xc4, 0x14f);

			shop_draw_yes_no_labels(0);
			break;
		default:
			break;
		}
	}

	return no_selected == 0;
}

// After buying a car: its colour, picked on the copper slider (arrows, Enter).
static void shop_car_color_pick(racer_t * player_racer){

	char 		text[0x3c];
	__BYTE__ 	key;
	int 		n;

	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(188, 195), bpk_slidcop2, 0x126, 0x10);
	font_print_at_xy(FONT_SMA3C, strcpy(text, "Use arrows to change the color"), 170, 124);
	font_print_at_xy(FONT_SMA3C, strcpy(text, "of your car and press Enter"), 170, 140);
	font_print_at_xy(FONT_SMA3C, strcpy(text, "when finished."), 170, 156);
	VESA101_PRESENTSCREEN();

	key = 0;
	while(1){

		if((key == DR_SCAN_KP_ENTER)||(multiplayer_in_game != 0)) break;
		key = input_poll_key();

		switch(key){
		case DR_SCAN_F1:
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0) chatbox_window_refresh();
#endif // DR_MULTIPLAYER
			break;
		case DR_SCAN_KP_4:
		case DR_SCAN_LEFT:
			if((int)player_racer->color > 0) player_racer->color -= 2;
			break;
		case DR_SCAN_KP_6:
		case DR_SCAN_RIGHT:
			if((int)player_racer->color < 0xfd) player_racer->color += 2;
			break;
		default:
			break;
		}

		palette_gradient_apply(
			pal_copper[3*player_racer->color+0],
			pal_copper[3*player_racer->color+1],
			pal_copper[3*player_racer->color+2]
		);

		n = -1;
		while(++n < 0x18) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(182, n+191), 0xc4, 0x126);
		menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(188, 195), bpk_slidcop2, 0x126, 0x10);
		menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(player_racer->color+202, 191), bpk_slidcur3, 0xa, 0x18);

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		VESA101_PRESENTRECTANGLE(
			MENU_XY(player_racer->color+200, 191),
			VESA101_ACTIVESCREEN_PTR+MENU_XY(188, 191)+player_racer->color+0xc,
			0xe,
			0x18);
		shop_selected_car_animate();

		if((int)car_anim_frame > 0x3f) car_anim_frame = 0;

		if(key == DR_SCAN_ENTER) break;
	}
}

// BUY NEW CAR
static void shop_buy_car(racer_t * player_racer, __DWORD__ trade_in){

	const cardata_t * 	selected_car_data;

	selected_car_data = &car_data_table[shop_selected_car_idx];

	if(menu_money_account_check(selected_car_data->price-trade_in) != 0) return;

	if(!shop_buy_car_confirm(trade_in, selected_car_data)){

		shop_car_market_panel_draw();
		VESA101_PRESENTSCREEN();
		return;
	}

	dRally_Sound_pushEffect(5, SFX_NEW_CAR_BOUGHT, 0, sfx_volume, 0x24000, 0x8000);
	player_racer->car = shop_selected_car_idx;
	player_racer->damage = 0;
	player_racer->engine = 0;
	player_racer->tires = 0;
	player_racer->armor = 0;
	player_racer->money -= selected_car_data->price-trade_in;
	player_racer->refund = selected_car_data->price;
	panel_player_status_draw();
	shop_upgrade_panel_draw(UPGRADE_ENGINE, 0);
	shop_upgrade_panel_draw(UPGRADE_ARMOR, 0);
	shop_upgrade_panel_draw(UPGRADE_TIRE, 0);
	shop_repair_panel_draw();
	shop_car_market_panel_draw();

	shop_car_color_pick(player_racer);

	if((int)player_racer->car >= 5){

		shop_selected_car_idx = 5;
	}
	else {

		shop_selected_car_idx = player_racer->car+1;
	}

	shop_car_purchase_update();
	shop_anim_delay = 0x136;
	VESA101_PRESENTSCREEN();
}

// BUY ENGINE / TIRES / ARMOR: the next level, if there is one and the money.
static void shop_buy_upgrade(int type, racer_t * player_racer){

	const cardata_t * 	car_data;
	int 				level, n_upgrades;
	__DWORD__ 			upgrade_price;

	car_data = &car_data_table[player_racer->car];
	level = (type == UPGRADE_ENGINE) ? (int)player_racer->engine : (type == UPGRADE_TIRE) ? (int)player_racer->tires : (int)player_racer->armor;
	n_upgrades = (type == UPGRADE_ENGINE) ? (int)car_data->n_engine_upgrades : (type == UPGRADE_TIRE) ? (int)car_data->n_tire_upgrades : (int)car_data->n_armor_upgrades;

	if(level >= n_upgrades){

		shop_upgrade_panel_draw(type, 0);
		VESA101_PRESENTSCREEN();
		return;
	}

	upgrade_price = (type == UPGRADE_ENGINE) ? car_data->price_engine_upgrades[level] : (type == UPGRADE_TIRE) ? car_data->price_tire_upgrades[level] : car_data->price_armor_upgrades[level];
	if(menu_money_account_check(upgrade_price) != 0) return;

	dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
	player_racer->money -= upgrade_price;
	player_racer->refund += upgrade_price;
	shop_upgrade_panel_draw(type, 1);
	shop_anim_delay = 0x136;
	if(type == UPGRADE_ENGINE) player_racer->engine++;
	else if(type == UPGRADE_TIRE) player_racer->tires++;
	else player_racer->armor++;
	panel_player_status_draw();
	VESA101_PRESENTSCREEN();
}

// REPAIR: up to 10 damage points per purchase.
static void shop_repair(racer_t * player_racer){

	__DWORD__ 	repair_cost;

	/* One repair purchase removes up to 10 damage points. */
	repair_cost = car_data_table[player_racer->car].price_repair;

	if((int)player_racer->damage < 10) repair_cost = player_racer->damage*repair_cost/10;

	if(UseWeapons != 0) repair_cost = (int)repair_cost/2;

	if((int)player_racer->damage <= 0) return;
	if(menu_money_account_check(repair_cost) != 0) return;

	dRally_Sound_pushEffect(1, SFX_ANVIL, 0, sfx_volume, 0x28000, 0x8000);

	if((int)player_racer->damage < 10){

		player_racer->damage = 0;
	}
	else {

		player_racer->damage -= 10;
	}

	player_racer->money -= repair_cost;
	player_racer->refund += repair_cost;
	panel_player_status_draw();
	shop_repair_panel_draw();
	VESA101_PRESENTSCREEN();
}

// CONTINUE: on to the underground market or the next race's sign-up (not with a wreck).
static void shop_continue(racer_t * player_racer, int player_idx){

	if((player_racer->damage == 100)&&(UseWeapons == 0)){

		ui_dialog_frame_draw(144, 114, 384, 119, 1);
		VESA101_16X16_FORMAT_PRINT("[Repair your car first.",             170, 124);
		VESA101_16X16_FORMAT_PRINT("",                                    170, 140);
		VESA101_16X16_FORMAT_PRINT("What'cha gonna do with that pile of", 170, 156);
		VESA101_16X16_FORMAT_PRINT("junk, carry it around? Let me spell", 170, 172);
		VESA101_16X16_FORMAT_PRINT("this out for you: R-E-P-A-I-R.",      170, 188);
		VESA101_PRESENTSCREEN();
		dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
		return;
	}

	underground_market_available = underground_market_pricing_update();
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) race_difficulty_idx = 0;
#endif // DR_MULTIPLAYER
	if((UseWeapons != 0)&&(underground_market_available != 0)){

		underground_main();
	}
	else {

		dRally_Sound_pushEffect(1, SFX_SIGNUP_ENGINE_ON, 0, sfx_volume, 0x28000, 0x8000);
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE != 0){

			race_prepare_to_race_show(multiplayer_ranked_count()+mp_cpu_count);	// players, then CPU cars
		}
		else {
#endif // DR_MULTIPLAYER
			if(shop_player_is_points_leader(racers_table, player_idx) != 0){

				final_challenge_signup_show();	// challenge adversary
			}
			else {

				signup_screen_show();	// sign up
			}
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) exit_to_next_screen = 1;
#endif // DR_MULTIPLAYER
}

// SHOP ENTER: Enter on the selected section.
void shop_enter_action(void){

	racer_t * 	player_racer;
	int 		player_idx;
	__DWORD__ 	trade_in;

	player_idx = player_racer_idx;
	player_racer = &racers_table[player_idx];
	trade_in = shop_trade_in_value(player_racer);

	switch(shop_section){
	case 0:
		shop_buy_car(player_racer, trade_in);
		break;
	case 1:
		shop_buy_upgrade(UPGRADE_ENGINE, player_racer);
		break;
	case 2:
		shop_buy_upgrade(UPGRADE_TIRE, player_racer);
		break;
	case 3:
		shop_buy_upgrade(UPGRADE_ARMOR, player_racer);
		break;
	case 4:
		shop_repair(player_racer);
		break;
	case 5:
		shop_continue(player_racer, player_idx);
		break;
	default:
		break;
	}
}
