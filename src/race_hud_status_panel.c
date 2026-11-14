#include "drally.h"
#include "drmath.h"
#include "sfx.h"
#include "drally_structs_free.h"





void DamageWarning(void){

	car_setup_t *	car_setup_list;

	car_setup_list = car_setup;

	if((int)car_params[MY_CAR_IDX].Health < 0x5000){

		if(warning_front_played == 0) dRally_Sound_pushEffect(2, SFX_LOOK_OUT, 0, 0x10000, 0x50000, 0x8000);

		warning_front_played = 1;
	}

	if((int)car_params[MY_CAR_IDX].Health < 0x2800){

		if(warning_rear_played == 0) dRally_Sound_pushEffect(2, SFX_LOOK_OUT, 0, 0x10000, 0x50000, 0x8000);

		warning_rear_played = 1;
	}

	if((int)car_params[MY_CAR_IDX].Health == 0){

		if(strcmp(car_setup_list[MY_CAR_IDX].Name, "DUKE NUKEM") == 0){

			if(warning_slow_played == 0) dRally_Sound_pushEffect(2, SFX_THIS_SUCKS, 0, 0x10000, 0x50000, 0x8000);

			warning_slow_played = 1;
		}
	}
}

// WIDESCREEN TOPLEFT CORNER BOX
void race_hud_topleft_box_draw(void){

	__DWORD__ 		empty;
	int 			i, j, n, fill, damage_pct;
	__BYTE__ 		px;
	car_setup_t *	car_setup_list;


	car_setup_list = car_setup;

	// hud_car_damage_strip is now native (RS_X(64) x RS_Y(32), 64x32 classic). This box's
	// own offsets are absolute (no CURRENT_VIEWPORT_X term), so only
	// size/position scaling is needed.
	__BYTE__* s = hud_car_damage_strip;
	__BYTE__* d = BACKBUFFER + RACE_BB_MARGIN;
	j = RS_Y(32);
	do {
		i = RS_X(64);
		do {
			//if ((px = *s++) != 0) *d = px;
			// no transparency
			*d++ = *s++;
		} while (--i);
		d += RACE_BB_STRIDE - RS_X(64);
	} while (--j);

	// turbo bar: blank out the empty part right of the fill (only the
	// fill's low byte is used, as in the original)
	fill = (int)((57.0/1024.0/100.0)*(double)(int)car_params[MY_CAR_IDX].Turbo);

	if(fill < 0) fill = 0;

	empty = 0x3a-(__BYTE__)fill;

	if(empty != 0){

		int empty_native = RS_X(empty);
		__BYTE__* d = BACKBUFFER + RACE_BB_STRIDE*RS_Y(7) + RS_X(100 + (__BYTE__)fill);
		int stride = RACE_BB_STRIDE - empty_native;
		j = RS_Y(7);
		do {
			i = empty_native;
			do {
				if ((signed char)*d >= 0x40) *d = 0;
				d++;
			} while (--i);
			d += stride;
		} while (--j);
	}

	if(car_params[MY_CAR_IDX].Weapons == 0){

		if((int)lap_display_timer <= 0){

			int elapsed_seconds, tick_count;

			tick_count = lap_prev_ticks;
			elapsed_seconds = tick_count / 70;
			hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), elapsed_seconds / 60, 0x10, RACE_BB_STRIDE*RS_Y(16)+RS_X(123), -RS_X(6), 0);
			hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), elapsed_seconds % 60, 0x10, RACE_BB_STRIDE*RS_Y(16)+RS_X(137), RS_X(6), 0);
			hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), (int)(1.42*(double)(tick_count % 70)), 0x10, RACE_BB_STRIDE*RS_Y(16)+RS_X(151), RS_X(6), 0);
		}
		else {

			int elapsed_seconds, tick_count;

			tick_count = lap_record_ticks;
			elapsed_seconds = tick_count / 70;
			hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), elapsed_seconds / 60, 0x10, RACE_BB_STRIDE*RS_Y(16)+RS_X(123), -RS_X(6), 0);
			hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), elapsed_seconds % 60, 0x10, RACE_BB_STRIDE*RS_Y(16)+RS_X(137), RS_X(6), 0);
			hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), (int)(1.42*(double)(tick_count % 70)), 0x10, RACE_BB_STRIDE*RS_Y(16)+RS_X(151), RS_X(6), 0);
			lap_display_timer -= frame_tick_delta;
			if((int)lap_display_timer < 0) lap_display_timer = 0;
		}
	}
	else {
			
		// ammo bar, same as the turbo bar above
		fill = (int)((11.0/2048.0/10.0)*(double)(int)car_params[MY_CAR_IDX].Ammo);
		
		if(fill < 0) fill = 0;

		empty = 0x37-(__BYTE__)fill;

		if(empty != 0){

			int empty_native = RS_X(empty);
			__BYTE__* d = BACKBUFFER + RACE_BB_STRIDE*RS_Y(19) + RS_X(100 + (__BYTE__)fill);
			int stride = RACE_BB_STRIDE - empty_native;
			j = RS_Y(3);
			do {
				i = empty_native;
				do {
					*d++ = 0;
				} while (--i);
				d += stride;
			} while (--j);
		}

		// SIDEBOM1_BPK is now native (RS_X(8) x RS_Y(6), 8x6 classic).
		n = -1;
		while(++n < (int)car_params[MY_CAR_IDX].Mines){

			__BYTE__* s = SIDEBOM1_BPK;
			__BYTE__* d = BACKBUFFER + RACE_BB_STRIDE*RS_Y(13) + RS_X(8 * n + 0x60);
			j = RS_Y(6);
			do {
				i = RS_X(8);
				do {
					if ((px = *s++) != 0) *d = px;
					d++;
				} while (--i);
				d += RACE_BB_STRIDE - RS_X(8);
			} while (--j);
		}
	}

	// lap_marker_sprites/hud_damage_base_sprite are now native (RS_X(8) x RS_Y(10), 8x10 classic).
	damage_pct = (int)(100.0-dRMath_ceil((1.0/1024.0)*(double)(int)car_params[MY_CAR_IDX].Health));
	n = hud_damage_percentage_draw(lap_marker_sprites, RS_X(8), RS_Y(10), damage_pct, 0, RACE_BB_STRIDE*RS_Y(22)+RS_X(144), -RS_X(8), -RS_X(16));

	s = hud_damage_base_sprite;
	d = BACKBUFFER + n;
	j = RS_Y(10);
	do {
		i = RS_X(8);
		do {
			if ((px = *s++) != 0) *d = px;
			d++;
		} while (--i);
		d += RACE_BB_STRIDE - RS_X(8);
	} while (--j);

	DamageWarning();
}
