#include "drally.h"
#include "watcom106.h"
#include "drally_fonts.h"
#include "pxl.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"



static __DWORD__ shop_price_text_ptr(int price, char * price_text){

	strcpy(price_text, "$");
	return font_text_width_solid(itoa_watcom106(price, price_text+1, 0xa)-1)+0x20590;
}


// SHOP NEXT CAR AFTER BUY UPDATE
void shop_car_purchase_update(void){

	char 		price_text[20];
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	const cardata_t * 	owned_car_data;
	pxl_2D 		source_image;
	pxl_2D 		destination_image;
	int 		player_idx;
	int 		preview_car_idx;
	int 		line_index;
	const int bought_text_lines = 6;
	const int car_x = 0x10;
	const int car_y = 0x8d;
	const int info_x = 170;
	const int info_y = 124;
	const int info_line_step = 16;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	preview_car_idx = shop_selected_car_idx;
	player_racer = &racer_list[player_idx];
	owned_car_data = &car_data_table[player_racer->car];
	pxlSet(&destination_image, VESA101_ACTIVESCREEN_PTR, 640, 480);
	pxlSetPosition(&destination_image, 16, 125);

	pxlSet(&source_image, bpk_carbas2, 96, 96);
	pxlCopy(&destination_image, &source_image, PXL_ENTIRE);

	pxlSet(&source_image, bpk_carname+0x600*preview_car_idx, 96, 16);
	pxlCopy(&destination_image, &source_image, PXL_ENTIRE);

	frame96_blit(car_x, car_y, car_anim_frame, bpk_car_frames[preview_car_idx]);
	font_render_solid(price_text, shop_price_text_ptr(car_data_table[preview_car_idx].price, price_text));
	ui_dialog_frame_draw(0x90, 0x72, 0x180, 0x77, 1);
	for(line_index = 0; line_index < bought_text_lines; line_index++){

		VESA101_16X16_FORMAT_PRINT(owned_car_data->txt_bought[line_index], info_x, info_y+info_line_step*line_index);
	}

	pxlSet(&source_image, bpk_arrows1d, 16, 256);
	pxlSetChroma(&source_image, 0);
	
	pxlSetRectangle(&source_image, 16, 64);
	pxlSetPosition(&destination_image, 0, 141);
	pxlCopy(&destination_image, &source_image, PXL_RECTANGLE|PXL_CHROMA);
	pxlSetPosition(&destination_image, 112, 141);
	pxlSetPosition(&source_image, 0, 64);
	pxlCopy(&destination_image, &source_image, PXL_RECTANGLE|PXL_CHROMA);
}
