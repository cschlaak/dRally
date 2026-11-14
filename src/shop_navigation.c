#include "drally.h"
#include "sfx.h"



// SHOP UP
void shop_navigate_up(void){

	if(shop_section == 1){

		dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
		shop_section = 0;
		shop_car_market_panel_draw();
		ui_copper_frame_clear(0xa, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0, 0x73, 0x80, 0x72);
		VESA101_PRESENTSCREEN();
	}
}

// SHOP DOWN
void shop_navigate_down(void){

	if(shop_section == 0){

		dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);
		shop_section = 1;
		shop_upgrade_panel_draw(UPGRADE_ENGINE, 0);
		ui_copper_frame_clear(0, 0x73, 0x80, 0x72);
		ui_copper_frame_draw(0xa, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
	}
}

// SHOP LEFT
void shop_navigate_left(void){

	const int preview_height = 0x40;
	const int arrow_width = 0x10;
	const int row_stride = MENU_W;
	__BYTE__ 	pixel;

	dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);

	switch(shop_section){
	case 0:
		shop_selected_car_idx = (shop_selected_car_idx+5)%6;
		shop_car_market_panel_draw();

		for (int row_index = 0; row_index < preview_height; row_index++) {

			for (int col_index = 0; col_index < arrow_width; col_index++) {

				if((pixel = bpk_arrows1d[arrow_width*(row_index+0x80)+col_index]) != 0) {
					VESA101_ACTIVESCREEN_PTR[row_stride*(row_index+0x8d)+col_index] = pixel;
				}
			}
		}

		VESA101_PRESENTSCREEN();
		shop_car_market_panel_draw();
		shop_car_selector_animate();

		for (int row_index = 0; row_index < preview_height; row_index++) {

			for (int col_index = 0; col_index < arrow_width; col_index++) {

				if((pixel = bpk_arrows1d[arrow_width*row_index+col_index]) != 0) {
					VESA101_ACTIVESCREEN_PTR[row_stride*(row_index+0x8d)+col_index] = pixel;
				}
			}
		}

		VESA101_PRESENTSCREEN();
		break;
	case 1:
		shop_section = 0;
		shop_car_market_panel_draw();
		ui_copper_frame_clear(0xa, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0, 0x73, 0x80, 0x72);
		VESA101_PRESENTSCREEN();
		break; 
	case 2:
		shop_section = 1;
		shop_upgrade_panel_draw(UPGRADE_ENGINE, 0);
		ui_copper_frame_clear(0x72, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0xa, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	case 3:
		shop_section = 2;
		shop_upgrade_panel_draw(UPGRADE_TIRE, 0);
		ui_copper_frame_clear(0xda, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0x72, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	case 4:
		shop_section = 3;
		shop_upgrade_panel_draw(UPGRADE_ARMOR, 0);
		ui_copper_frame_clear(0x142, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0xda, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	case 5:
		shop_section = 4;
		shop_repair_panel_draw();
		ui_copper_frame_clear(0x1aa, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0x142, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	default:
		break;
	}
}

// SHOP RIGHT
void shop_navigate_right(void){

	const int preview_height = 0x40;
	const int arrow_width = 0x10;
	const int row_stride = MENU_W;
	__BYTE__ 	pixel;


	if((int)shop_section < 5) dRally_Sound_pushEffect(1, SFX_CLICK_3, 0, sfx_volume, 0x28000, 0x8000);

	switch(shop_section){
	case 0:
		shop_selected_car_idx = (shop_selected_car_idx+1)%6;

		shop_car_market_panel_draw();

		for (int row_index = 0; row_index < preview_height; row_index++) {

			for (int col_index = 0; col_index < arrow_width; col_index++) {

				pixel = bpk_arrows1d[arrow_width*(row_index+0xc0)+col_index];
				if(pixel != 0) VESA101_ACTIVESCREEN_PTR[row_stride*(row_index+0x8d)+col_index+0x70] = pixel;
			}
		}

		VESA101_PRESENTSCREEN();
		shop_car_selector_animate();
	
		for (int row_index = 0; row_index < preview_height; row_index++) {

			for (int col_index = 0; col_index < arrow_width; col_index++) {

				pixel = bpk_arrows1d[arrow_width*(row_index+0x40)+col_index];
				if(pixel != 0) VESA101_ACTIVESCREEN_PTR[row_stride*(row_index+0x8d)+col_index+0x70] = pixel;
			}
		}

		VESA101_PRESENTSCREEN();
		break;
	case 1:
		shop_section = 2;
		shop_upgrade_panel_draw(UPGRADE_TIRE, 0);
		ui_copper_frame_clear(0xa, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0x72, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	case 2:
		shop_section = 3;
		shop_upgrade_panel_draw(UPGRADE_ARMOR, 0);
		ui_copper_frame_clear(0x72, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0xda, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	case 3:
		shop_section = 4;
		shop_repair_panel_draw();
		ui_copper_frame_clear(0xda, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0x142, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	case 4:
		shop_section = 5;
		shop_continue_panel_draw();
		ui_copper_frame_clear(0x142, 0xf3, 0x6c, 0x72);
		ui_copper_frame_draw(0x1aa, 0xf3, 0x6c, 0x72);
		VESA101_PRESENTSCREEN();
		break;
	default:
		break;
	}
}
