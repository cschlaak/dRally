#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "drally_structs_free.h"



void shop_car_market_panel_draw(void){

	char 	price_text[20];
	__BYTE__ 	pixel;
	const int screen_row_stride = MENU_W;
	const int panel_width = 0x60;
	const int panel_height = 0x60;
	const int title_rows = 0x10;
	const int arrow_height = 0x40;
	const int arrow_width = 0x10;


	for (int row_index = 0; row_index < panel_height; row_index++) {
		for (int col_index = 0; col_index < panel_width; col_index++) {
			VESA101_ACTIVESCREEN_PTR[MENU_XY(16, 125)+screen_row_stride*row_index+col_index] = bpk_carbas2[panel_width*row_index+col_index];
		}
	}

	for (int row_index = 0; row_index < title_rows; row_index++) {

		for (int col_index = 0; col_index < panel_width; col_index++) {
			VESA101_ACTIVESCREEN_PTR[MENU_XY(16, 125)+screen_row_stride*row_index+col_index] = bpk_carname[0x600*shop_selected_car_idx+panel_width*row_index+col_index];
		}
	}

	frame96_blit(0x10, 0x8d, car_anim_frame, bpk_car_frames[shop_selected_car_idx]);
	font_render_solid(price_text, MENU_XY(font_text_width_solid(itoa_watcom106(car_data_table[shop_selected_car_idx].price, strcpy(price_text, "$")+1, 0xa)-1)+16, 207));
	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);

	if(UseWeapons){

		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_winfo[0], 170, 124);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_winfo[1], 170, 140);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_winfo[2], 170, 156);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_winfo[3], 170, 172);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_winfo[4], 170, 188);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_winfo[5], 170, 204);
	}
	else {

		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_info[0], 170, 124);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_info[1], 170, 140);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_info[2], 170, 156);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_info[3], 170, 172);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_info[4], 170, 188);
		VESA101_16X16_FORMAT_PRINT(car_data_table[shop_selected_car_idx].txt_info[5], 170, 204);
	}

	for (int row_index = 0; row_index < arrow_height; row_index++) {
		for (int col_index = 0; col_index < arrow_width; col_index++) {
			if((pixel = bpk_arrows1d[arrow_width*row_index+col_index])) {
				VESA101_ACTIVESCREEN_PTR[MENU_XY(0, 141)+screen_row_stride*row_index+col_index] = pixel;
			}
		}
	}

	for (int row_index = 0; row_index < arrow_height; row_index++) {
		for (int col_index = 0; col_index < arrow_width; col_index++) {
			if((pixel = bpk_arrows1d[0x400+arrow_width*row_index+col_index])) {
				VESA101_ACTIVESCREEN_PTR[MENU_XY(112, 141)+screen_row_stride*row_index+col_index] = pixel;
			}
		}
	}
}
