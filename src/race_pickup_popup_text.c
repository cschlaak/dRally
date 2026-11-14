#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"




void race_pickup_popup_text(void){

	int 			n, x, y;
	char 			buffer[8];
	car_setup_t * 	car_setup_list;


	car_setup_list = car_setup;

	n = -1;
	while(++n < 0xf){

		if(((int)PICKUP_SLOT(n).popup_timer > 0)&&((int)car_setup_list[0].MoneyPerPickup > 0)){

			x = WORLD_VIEW_X+PICKUP_SLOT(n).x-TRX_VIEWPORT_TL_X;
			y = PICKUP_SLOT(n).y+((int)PICKUP_SLOT(n).popup_timer>>3)-TRX_VIEWPORT_TL_Y-4;

			if((x >= -18 + WORLD_VIEW_X)&&(x < WORLD_SCREEN_W)&&(y >= 6)&&(y < WORLD_SCREEN_H)){

				// Native font (RS_X(6) x RS_Y(6)), scaled position -- x already has
				// WORLD_VIEW_X folded in (world-space test above
				// unchanged), so scaling the whole x+0x60/y-6 expression
				// scales both parts together.
				switch(PICKUP_SLOT(n).popup_type-1){
				case 2:
					backbuffer_text6x6_native_draw_xy(itoa_watcom106(car_setup_list[0].MoneyPerPickup, strcpy(buffer, "$")+1, 0xa)-1, RS_X(x+0x60), RS_Y(y-6));
					break;
				case 6:
					backbuffer_text6x6_native_draw_xy(itoa_watcom106(0xa*car_setup_list[0].MoneyPerPickup, strcpy(buffer, "$")+1, 0xa)-1, RS_X(x+0x60), RS_Y(y-6));
					break;
				case 4:
				case 7:
					backbuffer_text6x6_native_draw_xy(strcat(itoa_watcom106(PICKUP_SLOT(n).popup_value, buffer, 0xa), "%"), RS_X(x+0x60), RS_Y(y-6));
					break;
				default:
					break;
				}
			}

			PICKUP_SLOT(n).popup_timer -= frame_tick_delta;
		}
	}
}
