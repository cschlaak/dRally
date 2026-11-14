#include "drally.h"
#include "watcom106.h"
#include "drmath.h"
#include "sfx.h"
#include "drally_structs_free.h"



// car_spin_sprites is now native (RS_X(40) x RS_Y(40) per frame) over the same
// 40x40 world-unit footprint each frame always had -- world_row/world_col
// stay world-space, but the pixel sample lands on the scaled coordinate at
// the native row stride (RACE_CAR_SPIN_PIXEL, race_scale.h).
static __BYTE__ car_sprite_pixel(__DWORD__ img_offset, int world_row, int world_col){

	return RACE_CAR_SPIN_PIXEL(car_spin_sprites, img_offset, world_row, world_col);
}

// pickups
void race_pickups_logic(void){

	int 			n, dx, dy, rat_a, rat_b, volume;
	car_setup_t * 	car_setup_list;
	car_state_t * 	car_state_list;

	
	car_state_list = racers;
	car_setup_list = car_setup;

	n = -1;
	while(++n < 0x10){

		dx = (int)(double)car_state_list[current_car_idx].XLocation-(int)PICKUP_SLOT(n).x;
		dy = (int)(double)car_state_list[current_car_idx].YLocation-(int)PICKUP_SLOT(n).y;

		if((dRMath_abs_i(dx) < 0x11)&&(dRMath_abs_i(dy) < 0x11)){
					
			if(((car_sprite_pixel(car_state_list[current_car_idx].ImgOffset, dy+0x12, dx+0x12) > 3)||(car_sprite_pixel(car_state_list[current_car_idx].ImgOffset, dy+0x12, dx+0x16) > 3))||((car_sprite_pixel(car_state_list[current_car_idx].ImgOffset, dy+0x16, dx+0x12) > 3)||(car_sprite_pixel(car_state_list[current_car_idx].ImgOffset, dy+0x16, dx+0x16) > 3))){

				if((int)PICKUP_SLOT(n).type > 0){
						
					if(current_car_idx != MY_CAR_IDX){

						rat_a = (int)((double)car_state_list[current_car_idx].XLocation-(double)car_state_list[MY_CAR_IDX].XLocation);
						rat_b = (int)((double)car_state_list[current_car_idx].YLocation-(double)car_state_list[MY_CAR_IDX].YLocation);
						volume = 0x9000-0x4b*dRMath_magnitude2_i(rat_a, rat_b);

						if(volume > 0x1000) dRally_Sound_pushEffect(0xa, SFX_MINE, 0, volume, 0x21000, 0x8000);
					}
					else {

						dRally_Sound_pushEffect(4, SFX_MINE, 0, 0x9000, 0x21000, 0x8000);
					}

					race_pickup_snapshot_restore(&PICKUP_SLOT(n));	// track pixels back where the icon was

					switch(PICKUP_SLOT(n).type-1){
					case 0:
						car_params[current_car_idx].Ammo += 0x7800;
						if((int)car_params[current_car_idx].Ammo > 0x19000) car_params[current_car_idx].Ammo = 0x19000;
						break;
					case 1:
						car_params[current_car_idx].Turbo += 0x3c00;
						if((int)car_params[current_car_idx].Turbo > 0x19000) car_params[current_car_idx].Turbo = 0x19000;
						break;
					case 2:
						car_params[current_car_idx].MoneyPickups++;
						break;
					case 3:
						car_state_list[current_car_idx].Drug = 0x230;
						if(current_car_idx == MY_CAR_IDX) dRally_Sound_pushEffect(2, SFX_SIENI, 0, 0x10000, 0x50000, 0x8000);
						break;
					case 4:
						PICKUP_SLOT(n).popup_value = (rand_watcom106()%4)+2;
						car_params[current_car_idx].Health += 0x400*PICKUP_SLOT(n).popup_value;
						if((int)car_params[current_car_idx].Health > 0x19000) car_params[current_car_idx].Health = 0x19000;
						break;
					case 5:
						if(MY_CAR_IDX == current_car_idx) car_setup_list[0].SteroidsJob = 1;
						break;
					case 6:
						car_params[current_car_idx].MoneyPickups += 0xa;
						break;
					case 7:
						PICKUP_SLOT(n).popup_value = 0x14;
						car_params[current_car_idx].Health += 0x14*0x400;
						if((int)car_params[current_car_idx].Health > 0x19000) car_params[current_car_idx].Health = 0x19000;
						break;
					default:
						break;
					}

					PICKUP_SLOT(n).popup_timer = 0x8c;
					PICKUP_SLOT(n).popup_type = PICKUP_SLOT(n).type;
					pickup_spawn_timer = 0xf0;
					PICKUP_SLOT(n).type = 0;
					PICKUP_SLOT(n).respawn_delay = (rand_watcom106()%0x96)+0xc8;
					PICKUP_SLOT(n).age = 0;
				}
			}
		}
	}
}
