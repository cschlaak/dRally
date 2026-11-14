#include "drally.h"
#include "drmath.h"
#include "drally_structs_free.h"



#define LOC_PI 		3.14159265359
#define LOC_5OVER6	0.833333


// LIGHTS
static void car_headlights_cast(int n){

	car_state_t * 	car_state_list;

	car_state_list = racers;

	gfx_triangle_draw_shaded(
		TRX_LIT_TAB,
		car_state_list[n].ScreenY+(int)(40.0*dRMath_cos(((double)car_state_list[n].Direction+170.0)*LOC_PI/180.0)*LOC_5OVER6),
		car_state_list[n].ScreenX+(int)(40.0*dRMath_sin(((double)car_state_list[n].Direction+170.0)*LOC_PI/180.0)),
		car_state_list[n].ScreenY+(int)(40.0*dRMath_cos(((double)car_state_list[n].Direction+190.0)*LOC_PI/180.0)*LOC_5OVER6),
		car_state_list[n].ScreenX+(int)(40.0*dRMath_sin(((double)car_state_list[n].Direction+190.0)*LOC_PI/180.0)),
		car_state_list[n].ScreenY,
		car_state_list[n].ScreenX);

	gfx_triangle_draw_shaded(
		TRX_LIT_TAB,
		car_state_list[n].ScreenY+(int)(40.0*dRMath_cos(((double)car_state_list[n].Direction+190.0)*LOC_PI/180.0)*LOC_5OVER6),
		car_state_list[n].ScreenX+(int)(40.0*dRMath_sin(((double)car_state_list[n].Direction+190.0)*LOC_PI/180.0)),
		car_state_list[n].ScreenY+(int)(36.0*dRMath_cos(((double)car_state_list[n].Direction+198.0)*LOC_PI/180.0)*LOC_5OVER6),
		car_state_list[n].ScreenX+(int)(36.0*dRMath_sin(((double)car_state_list[n].Direction+198.0)*LOC_PI/180.0)),
		car_state_list[n].ScreenY,
		car_state_list[n].ScreenX);

	gfx_triangle_draw_shaded(
		TRX_LIT_TAB,
		car_state_list[n].ScreenY+(int)(36.0*dRMath_cos(((double)car_state_list[n].Direction+162.0)*LOC_PI/180.0)*LOC_5OVER6),
		car_state_list[n].ScreenX+(int)(36.0*dRMath_sin(((double)car_state_list[n].Direction+162.0)*LOC_PI/180.0)),
		car_state_list[n].ScreenY+(int)(40.0*dRMath_cos(((double)car_state_list[n].Direction+170.0)*LOC_PI/180.0)*LOC_5OVER6),
		car_state_list[n].ScreenX+(int)(40.0*dRMath_sin(((double)car_state_list[n].Direction+170.0)*LOC_PI/180.0)),
		car_state_list[n].ScreenY,
		car_state_list[n].ScreenX);
}

// NATIVE SPRITE BLIT (car_spin_sprites: RS_X(40) x RS_Y(40) native per frame --
// see drally_structs_free.h's img40x40 comment; also the burn animation).
// x,y are the same classic-scale world-derived anchor callers already
// compute (unchanged call-site offsets); sprite_w x sprite_h is the native
// size. Everything below works in native terms.
static void car_sprite_blit_clipped_native(int x, int y, __POINTER__ sprite_data, int sprite_w, int sprite_h){

	__BYTE__ 	pixel;

	int width = sprite_w;
	int stride = sprite_w;
	int height = sprite_h;
	__BYTE__* src = sprite_data;
	int nx = RS_X(x), ny = RS_Y(y);
	__BYTE__* dest = BACKBUFFER + RACE_BB_STRIDE * ny + nx;

	// y clip (native bounds: RS_Y(WORLD_SCREEN_H))
	if (ny < 0) {
		dest += (-ny) * RACE_BB_STRIDE;
		src += (-ny) * width;
		height += ny;
		ny = 0;
	}
	int ydiff = ny + height - RS_Y(WORLD_SCREEN_H);
	if (ydiff > 0) {
		height -= ydiff;
	}

	// x clip (native bounds: RS_X(WORLD_VIEW_X) + margin, right edge of
	// the BACKBUFFER row minus margin)
	int xdiff = RS_X(WORLD_VIEW_X) + RACE_BB_MARGIN + (-nx);
	if (xdiff > 0) {
		dest += xdiff;
		src += xdiff;
		width -= xdiff;
		nx += xdiff;
	}
	xdiff = nx + width - RACE_BB_STRIDE + RACE_BB_MARGIN;
	if (xdiff > 0) {
		width -= xdiff;
	}

	if (width <= 0 || height <= 0) {
		return;
	}

	int yy = height;
	while (yy--) {
		int xx = width;
		__BYTE__* s = src;
		__BYTE__* d = dest;
		while (xx--) {
			if ((pixel = *s++)) *d = pixel;
			d++;
		}
		src += stride;
		dest += RACE_BB_STRIDE;
	}
}

// DEAD CAR
static void car_burn_animation_update_draw(int n){

	car_state_t * 	car_state_list;

	car_state_list = racers;

	// RACE_BURN1A_BPK is now native (RS_X(16) x RS_Y(16)/frame, 16x16 classic).
	car_sprite_blit_clipped_native(car_state_list[n].ScreenX+88, car_state_list[n].ScreenY-8, RACE_BURN1A_BPK+RS2(0x100)*car_state_list[n].BurnFrame, RS_X(0x10), RS_Y(0x10));

	if((car_state_list[n].AnimTick+0x3) <= __GET_FRAME_COUNTER()){

		car_state_list[n].BurnFrame++;
		if((int)car_state_list[n].BurnFrame > 7) car_state_list[n].BurnFrame = 0;
		car_state_list[n].AnimTick = __GET_FRAME_COUNTER();
	}
}

static int ltandlt(int v0, int v1, int v2){ return (v0<v1)&&(v1<v2); }
static int lqandlq_d(double v0, double v1, double v2){ return (v0<=v1)&&(v1<=v2); }

// RENDER CARS
void race_render_cars(void){

	int 			n;
	double 			d00, d01, d02;
	car_state_t * 	car_state_list;


	car_state_list = racers;

	// This block special-cases whichever car the camera is actually
	// centered on (CAMERA_FOLLOW_CAR_IDX -- see race_viewport_camera_follow.c),
	// reconstructing its screen position directly from camera_center_x/y
	// instead of the normal "XLocation - TRX_VIEWPORT_TL_X" formula every
	// OTHER car uses below. It used to hardcode MY_CAR_IDX here, which was
	// harmless before local multiplayer existed (the camera only ever
	// followed MY_CAR_IDX), but once the camera can follow a different
	// local human in the lead, drawing MY_CAR_IDX at "wherever the camera
	// is centered" put it visibly on top of the actual camera target.
	d00 = (double)WORLD_VIEW_CX;
	d01 = (double)camera_center_x+(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].XLocation;
	d02 = (double)(int)(TRX_WIDTH-WORLD_VIEW_CX);

	if(d00 > d01) car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenX = (int)(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].XLocation;
	if(d02 < d01) car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenX = (int)((double)car_state_list[CAMERA_FOLLOW_CAR_IDX].XLocation-(double)(int)(TRX_WIDTH-WORLD_VIEW_W));

	if(lqandlq_d(d00, d01, d02)) car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenX = WORLD_VIEW_CX-camera_center_x;

	car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenX += WORLD_VIEW_X;

	d00 = (double)WORLD_VIEW_CY;
	d01 = (double)camera_center_y+(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].YLocation;
	d02 = (double)(int)(TRX_HEIGHT-WORLD_VIEW_CY);

	if(d00 > d01) car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenY = (int)(double)car_state_list[CAMERA_FOLLOW_CAR_IDX].YLocation;
	if(d02 < d01) car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenY = (int)((double)car_state_list[CAMERA_FOLLOW_CAR_IDX].YLocation-(double)(int)(TRX_HEIGHT-WORLD_VIEW_H));

	if(lqandlq_d(d00, d01, d02)) car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenY = WORLD_VIEW_CY-camera_center_y;


	if(((int)car_params[CAMERA_FOLLOW_CAR_IDX].Health > 0)&&(car_state_list[CAMERA_FOLLOW_CAR_IDX].Finished == 0)) car_headlights_cast(CAMERA_FOLLOW_CAR_IDX);

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(n != CAMERA_FOLLOW_CAR_IDX){

			car_state_list[n].ScreenX = (int)((double)car_state_list[n].XLocation-(double)TRX_VIEWPORT_TL_X+(double)WORLD_VIEW_X);
			car_state_list[n].ScreenY = (int)((double)(int)(double)car_state_list[n].YLocation-(double)TRX_VIEWPORT_TL_Y);

			if(ltandlt((int)(WORLD_VIEW_X-0x28), (int)car_state_list[n].ScreenX, WORLD_SCREEN_W+0x28)){

				if(ltandlt(-40, (int)car_state_list[n].ScreenY, (int)(WORLD_VIEW_H+0x28))){
	
					if(((int)car_params[n].Health > 0)&&(car_state_list[n].Finished == 0)) car_headlights_cast(n);
				}
			}
		}
	}

	car_sprite_blit_clipped_native(car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenX+76, car_state_list[CAMERA_FOLLOW_CAR_IDX].ScreenY-20, (__POINTER__)car_spin_sprites+car_state_list[CAMERA_FOLLOW_CAR_IDX].ImgOffset, RACE_CAR_SPIN_W, RACE_CAR_SPIN_H);

	if((int)car_params[CAMERA_FOLLOW_CAR_IDX].Health <= 0) car_burn_animation_update_draw(CAMERA_FOLLOW_CAR_IDX);

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		if(n != CAMERA_FOLLOW_CAR_IDX){
				
			if(ltandlt((int)(WORLD_VIEW_X-0x14), (int)car_state_list[n].ScreenX, WORLD_SCREEN_W+0x14)){

				if(ltandlt(-20, (int)car_state_list[n].ScreenY, (int)(WORLD_VIEW_H+0x14))){

					car_sprite_blit_clipped_native(car_state_list[n].ScreenX+0x4c, car_state_list[n].ScreenY-0x14, (__POINTER__)car_spin_sprites+car_state_list[n].ImgOffset, RACE_CAR_SPIN_W, RACE_CAR_SPIN_H);
				}
			}

			if(ltandlt((int)(WORLD_VIEW_X-0x8), (int)car_state_list[n].ScreenX, WORLD_SCREEN_W+0x8)){
				
				if(ltandlt(-8, (int)car_state_list[n].ScreenY, (int)(WORLD_VIEW_H+0x8))){
							
					if((int)car_params[n].Health <= 0) car_burn_animation_update_draw(n);
				}
			}
		}
	}

	current_car_idx = NUM_OF_CARS;
}
