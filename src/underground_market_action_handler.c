#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "sfx.h"
#include "multiplayer_cpu.h"


enum {
	MARKET_TAB_LOAN_SHARK = 0,
	MARKET_TAB_MINES = 1,
	MARKET_TAB_SPIKED_BUMPERS = 2,
	MARKET_TAB_ROCKET_FUEL = 3,
	MARKET_TAB_SABOTAGE = 4,
	MARKET_TAB_CONTINUE = 5
};

static int loanshark_loan_amount(__DWORD__ loansharkType){

	switch(loansharkType){
	case 0:
		return 12000;
	case 1:
		return 9000;
	case 2:
		return 6000;
	case 3:
		return 3000;
	case 4:
		return 1500;
	default:
		return 0;
	}
}

static int loanshark_payback_amount(__DWORD__ loansharkType, __DWORD__ loansharkCounter){

	switch(loansharkType){
	case 0:
		return 12000-2000+2000*loansharkCounter;
	case 1:
		return 9000-1500+1500*loansharkCounter;
	case 2:
		return 6000-1000+1000*loansharkCounter;
	case 3:
		return 3000-500+500*loansharkCounter;
	case 4:
		return 1500-250+250*loansharkCounter;
	default:
		return 0;
	}
}

void underground_market_action_handle(void){

	int 		leader_points;
	int 		payback_amount;
	racer_t *	racer_list;
	racer_t *	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	
	switch(market_active_tab){
	case MARKET_TAB_LOAN_SHARK:
		/* First activation takes a loan; later activation repays with interest. */
		if((player_racer->loanshark_counter == -1)&&(player_racer->car != 0)){

			dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
			player_racer->loanshark_counter = 1;
			player_racer->loanshark_type = 5-player_racer->car;

			player_racer->money += loanshark_loan_amount(player_racer->loanshark_type);

			loanshark_offer_panel_draw();
			shop_anim_delay = 0x136;
			panel_player_status_draw();
			VESA101_PRESENTSCREEN();
		}
		else {

			if((player_racer->loanshark_counter == -1)&&(player_racer->car == 0)){

				dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
				shop_anim_delay = 0x136;
				loanshark_offer_denied_panel_draw();
				VESA101_PRESENTSCREEN();
			}

			if(player_racer->loanshark_counter != -1){

				payback_amount = loanshark_payback_amount(player_racer->loanshark_type, player_racer->loanshark_counter);

				if(payback_amount > (int)player_racer->money){

					dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
				}
				else {

					dRally_Sound_pushEffect(1, SFX_BUMMER, 0, sfx_volume, 0x28000, 0x8000);
					player_racer->loanshark_counter = -1;
					player_racer->loanshark_type = -1;
					player_racer->money -= payback_amount;
					shop_anim_delay = 0x136;
					market_loan_paid_back_panel_draw();
					panel_player_status_draw();
					VESA101_PRESENTSCREEN();
				}
			}
		}
		break;
	case MARKET_TAB_MINES:
		/* Purchase only if item is still available and player can afford it. */
		if((market_item_available[0] == 1)&&(menu_money_account_check(PriceMines) == 0)){

			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			market_item_available[0] = 0;
			player_racer->money -= PriceMines;
			market_item_panel_draw(MARKET_MINES);
			player_racer->mines = 8;
			market_purchase_result_panel_draw(0);
			shop_anim_delay = 0x136;
			panel_player_status_draw();
			VESA101_PRESENTSCREEN();
		}
		else {

			dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
		}
		break;
	case MARKET_TAB_SPIKED_BUMPERS:
		if((market_item_available[1] == 1)&&(menu_money_account_check(PriceSpikedBumpers) == 0)){

			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			market_item_available[1] = 0;
			player_racer->money -= PriceSpikedBumpers;
			market_item_panel_draw(MARKET_SPIKED_BUMPERS);
			player_racer->spikes = 1;
			market_purchase_result_panel_draw(1);
			shop_anim_delay = 0x136;
			panel_player_status_draw();
			VESA101_PRESENTSCREEN();
		}
		else {

			dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
		}
		break;
	case MARKET_TAB_ROCKET_FUEL:
		if((market_item_available[2] == 1)&&(menu_money_account_check(PriceRocketFuel) == 0)){

			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			market_item_available[2] = 0;
			player_racer->money -= PriceRocketFuel;
			market_item_panel_draw(MARKET_ROCKET_FUEL);
			player_racer->rocket_fuel = 1;
			market_purchase_result_panel_draw(2);
			shop_anim_delay = 0x136;
			panel_player_status_draw();
			VESA101_PRESENTSCREEN();
		}
		else {

			dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
		}
		break;
	case MARKET_TAB_SABOTAGE:
		if((market_item_available[3] == 1)&&(menu_money_account_check(PriceSabotage) == 0)){

			dRally_Sound_pushEffect(1, SFX_CLICK_4, 0, sfx_volume, 0x28000, 0x8000);
			market_item_available[3] = 0;
			player_racer->money -= PriceSabotage;
			market_sabotage_panel_draw();
			player_racer->sabotage = 1;
			market_purchase_result_panel_draw(3);
			shop_anim_delay = 0x136;
			panel_player_status_draw();
			VESA101_PRESENTSCREEN();
		}
		else {

			dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
		}
		break;
	case MARKET_TAB_CONTINUE:
		/* Player cannot continue with 100% damage; repair is mandatory. */
		if(player_racer->damage == 100){

			ui_dialog_frame_draw(144, 114, 384, 119, 1);
			VESA101_16X16_FORMAT_PRINT("[Repair your car first.",             170, 124);
			VESA101_16X16_FORMAT_PRINT("",                                    170, 140);
			VESA101_16X16_FORMAT_PRINT("What'cha gonna do with that pile of", 170, 156);
			VESA101_16X16_FORMAT_PRINT("junk, carry it around? Let me spell", 170, 172);
			VESA101_16X16_FORMAT_PRINT("this to you: R-E-P-A-I-R.",           170, 188);
			VESA101_PRESENTSCREEN();
			dRally_Sound_pushEffect(2, SFX_LAUGHTER, 0, sfx_volume, 0x25500, 0x8000);
		}
		else {

			dRally_Sound_pushEffect(1, SFX_SIGNUP_ENGINE_ON, 0, sfx_volume, 0x28000, 0x8000);

#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE != 0){

				race_prepare_to_race_show(multiplayer_ranked_count()+mp_cpu_count);	// players, then CPU cars
			}
			else {
#endif // DR_MULTIPLAYER
				leader_points = 0;
				for (int racer_index = 0; racer_index < 0x14; racer_index++) {

					if((racer_index != player_idx)&&((int)racer_list[racer_index].points > leader_points)) {
						leader_points = racer_list[racer_index].points;
					}
				}

				if(leader_points < (int)player_racer->points){

					final_challenge_signup_show();	// challenge adversary
				}
				else {
				
					signup_screen_show();	// sign up
				}
#if defined(DR_MULTIPLAYER)
			}
#endif // DR_MULTIPLAYER

			exit_to_next_screen = 1;
			market_active_tab = 4;
		}
		break;
	default:
		break;
	}
}
