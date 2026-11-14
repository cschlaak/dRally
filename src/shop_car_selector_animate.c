#include "drally.h"



// SHOP PREV/NEXT CAR FRAME ARROW ANIMATION
void shop_car_selector_animate(void){
	const int animation_steps = 4;

	for(int step_index = 0; step_index < animation_steps; step_index++){

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		frame96_blit(0x10, 0x8d, car_anim_frame, bpk_car_frames[shop_selected_car_idx]);
		car_anim_frame++;
		if((int)car_anim_frame > 0x3f) car_anim_frame = 0;
	}
}
