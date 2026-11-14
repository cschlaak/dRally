#include "drally.h"
#include "drmath.h"
#include "sfx.h"
#include "drally_structs_free.h"

static __DWORD__ panel_car_pos_prev[4];




/*
	Everything in this panel is drawn into the native BACKBUFFER. Positions
	and sizes are written as RS_X/RS_Y(classic value): the classic row/column the
	original game used (columns include the 0x60 BACKBUFFER margin), scaled.
	Game-derived quantities (bar lengths from HP/ammo/turbo, frame indices)
	stay classic and are scaled only where they become pixels.
*/

// Native (RS_X(w) x RS_Y(h)) blit at a native BACKBUFFER destination.
static void panel_blit(__BYTE__ * d, const __BYTE__ * s, int w, int h, int transparent0){

	int 		i, j;
	__BYTE__ 	px;

	j = h;
	do {
		i = w;
		do {
			px = *s++;
			if (!transparent0 || px) *d = px;
			d++;
		} while (--i);
		d += RACE_BB_STRIDE - w;
	} while (--j);
}

static void panel_race_time_draw(int time_ticks){

    int n;

    // font_6x6_glyphs_native: the native race font (RS_X(6) x RS_Y(6) per glyph).
    // Classic row 44, cols 59/73/87.
    n = time_ticks / 70;
    hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), n / 60, 16, RACE_BB_STRIDE*RS_Y(44)+RS_X(59+CURRENT_VIEWPORT_X), -RS_X(6), 0);
    hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), n % 60, 16, RACE_BB_STRIDE*RS_Y(44)+RS_X(73+CURRENT_VIEWPORT_X), RS_X(6), 0);
    hud_damage_percentage_draw(font_6x6_glyphs_native, RS_X(6), RS_Y(6), (int)(1.42*(double)(time_ticks % 70)), 16, RACE_BB_STRIDE*RS_Y(44)+RS_X(87+CURRENT_VIEWPORT_X), RS_X(6), 0);
}

static int ticks_to_fixed15(int tick_delta){

    return tick_delta << 15;
}

// Damage bar of one of the other racers (classic row `row`): k is the
// classic-scale (max 64) HP-derived bar width. Classic column base is
// 0x20+0x40=96 -- scaling that base exactly (not a hand-picked native value)
// is what keeps the bar's right edge flush with the DAMSLID artwork.
static void panel_damage_bar_draw(int row, int k){

	int 		i, j, k2;
	__BYTE__ *	s;
	__BYTE__ *	d;

	if (k <= 0) return;

	k2 = RS_X(k);
	s = DAMSLID_BPK + RS_X(64) - k2;
	d = BACKBUFFER + RACE_BB_STRIDE * RS_Y(row) + RS_X(96 + CURRENT_VIEWPORT_X) - k2;
	j = RS_Y(9);
	do {
		i = k2;
		do {
			*d++ = *s++;
		} while (--i);
		d += RACE_BB_STRIDE - k2;
		s += RS_X(64) - k2;
	} while (--j);
}

// LEFT SIDE PANEL
void race_left_panel_render(void){

	__DWORD__ 	frame;
	int 		arc;
	int 	i, j, k, n, y, target_y, scroll_dir;
    car_setup_t *   car_setup_list;
    car_state_t *  car_state_list;


    car_state_list = racers;
    car_setup_list = car_setup;

    frame_tick_delta = getCounter(3)-prev_frame_tick;
    prev_frame_tick = getCounter(3);
    panel_tick_fixed = ticks_to_fixed15(frame_tick_delta);

	if((int)getCounter(1) > 0xbe){

		if(car_state_list[MY_CAR_IDX].Finished == 0){

            lap_best_ticks += frame_tick_delta;
            lap_prev_ticks += frame_tick_delta;
            n = lap_best_ticks/70;
            race_total_minutes = n/60;
            race_total_seconds = n%60;
            lap_best_hundredths = (int)(1.42*(double)(int)(lap_best_ticks%70));
            n = lap_prev_ticks/70;
            LAP_PREVIOUS_MIN = n/60;
            LAP_PREVIOUS_SEC = n%60;
            LAP_PREVIOUS_100 = (int)(1.42*(double)(int)(lap_prev_ticks%70));
        }
    }

	// (The top-left box shown while the panel slides away is drawn by
	// race_main.c on the full-size HUD layer -- this panel is drawn on its
	// own layer and shown at half size, see race_view.c.)

    // track_section_map is now native (RS_X(64) x RS_Y(200)) -- see
    // race_assets_load.c's composite loader.
    {
        __BYTE__* s = track_section_map;
        __BYTE__* d = BACKBUFFER + RS_X(0x20 + CURRENT_VIEWPORT_X);
        j = RS_Y(200);
        do {
            memcpy(d, s, RS_X(64));
            s += RS_X(64);
            d += RACE_BB_STRIDE;
        } while (--j);
    }

    // FINISH FLAGS
    n = -1;
    while(++n < NUM_OF_CARS){

        if(car_state_list[panel_car_slots[n]].Finished != 0){

            // GOALNUM2_BPK is now native (22x28 classic).
            panel_blit(BACKBUFFER + RACE_BB_STRIDE * RS_Y(32 * n + 78) + RS_X(CURRENT_VIEWPORT_X + 36), GOALNUM2_BPK, RS_X(22), RS_Y(28), 1);
        }
    }

    n = NUM_OF_CARS-2;
    while(++n < 3){

        // Checkerboard dither over the classic 64x32 cell grid: native
        // pixel (i, j), counted down from RS_X(64)/RS_Y(32), belongs to classic
        // cell ((i-1)/RACE_SCALE_X, (j-1)/RACE_SCALE_Y), so the pattern keeps
        // the classic cell size.
        __BYTE__* d = BACKBUFFER + RACE_BB_STRIDE * RS_Y(0x20 * n + 104) + RS_X(0x20 + CURRENT_VIEWPORT_X);
        j = RS_Y(32);
        do {
            i = RS_X(64);
            do {
                if ((((i-1)/RACE_SCALE_X + (j-1)/RACE_SCALE_Y) & 1) == 0) *d = 0;
                d++;
            } while (--i);
            d += RACE_BB_STRIDE - RS_X(64);
        } while (--j);
    }

// RACE NUMBER OF LAPS
    // lap_marker_sprites is now native (8x10 classic per frame).
    n = -1;
    while(++n < NUM_OF_CARS){

        panel_blit(BACKBUFFER + RACE_BB_STRIDE * RS_Y(0x20 * n + 90) + RS_X(CURRENT_VIEWPORT_X + 0x3a - 5 * !n), lap_marker_sprites + RS2(0x50) * NUM_OF_LAPS, RS_X(8), RS_Y(10), 1);
    }

// TOTAL NUMBER OF LAPS
    n = -1;
    while(++n < NUM_OF_CARS){

        panel_blit(BACKBUFFER + RACE_BB_STRIDE * RS_Y(0x20 * n + 90) + RS_X(CURRENT_VIEWPORT_X + 0x24 - 2 * !n), lap_marker_sprites + RS2(0x50) * car_state_list[panel_car_slots[n]].Lap, RS_X(8), RS_Y(10), 1);
    }

// 2ND / 3RD / 4TH CAR DAMAGE BAR (DAMSLID_BPK: 64x9 classic)
    if(NUM_OF_CARS > 1) panel_damage_bar_draw(104, (int)(64.0-(dRMath_ceil((double)(int)car_params[panel_car_slots[1]].Health/1024.0)/1.57)));
    if(NUM_OF_CARS > 2) panel_damage_bar_draw(136, (int)(64.0-(dRMath_ceil((double)(int)car_params[panel_car_slots[2]].Health/1024.0)/1.57)));
    if(NUM_OF_CARS > 3) panel_damage_bar_draw(168, (int)(64.0-(dRMath_ceil((double)(int)car_params[panel_car_slots[3]].Health/1024.0)/1.57)));

// DRIVER'S NAMES
    n = -1;
    while(++n < NUM_OF_CARS){

        backbuffer_text6x6_native_draw_xy(car_setup[panel_car_slots[n]].Name, RS_X(CURRENT_VIEWPORT_X+0x23), RS_Y(32*n+74-72*!n));
    }

// POSITIONS
    panel_car_pos_prev[0] = car_state_list[panel_car_slots[0]].Position;
    panel_car_pos_prev[1] = car_state_list[panel_car_slots[1]].Position;
    panel_car_pos_prev[2] = car_state_list[panel_car_slots[2]].Position;
    panel_car_pos_prev[3] =  car_state_list[panel_car_slots[3]].Position;

    // Place changed (panel_car_positions still holds last frame's places,
    // panel_car_pos_prev the current ones): scroll from the old place's frame
    // (7 frames per place) towards the new one, 16.16 fixed point.
    n = -1;
    while(++n < 4){

        if((int)panel_car_positions[n] != (int)panel_car_pos_prev[n]){

            panel_car_y_fixed[n] = 0x70000*(panel_car_positions[n]-1);
            panel_car_y_offsets[n] = 7*(panel_car_pos_prev[n]-1);
            panel_car_scroll[n] = 0x10000*(panel_car_pos_prev[n]-panel_car_positions[n]);
        }

        scroll_dir = (int)(panel_car_scroll[n]+0x8000)>>0x10;

        panel_car_y_fixed[n] += (int)panel_car_scroll[n] / 0x10000 * panel_tick_fixed;
        y = (int)(panel_car_y_fixed[n]+0x8000)>>0x10;
        target_y = (int)panel_car_y_offsets[n];

        // passed the target (in the scroll direction): snap to it
        if((scroll_dir <= 0) ? (y < target_y) : (y > target_y)) panel_car_y_fixed[n] = 0x70000*(panel_car_pos_prev[n]-1);
    }

    frame = (int)(panel_car_y_fixed[0]+0x8000)>>0x10;

    // panel_car_strip is now native (32x32 classic per frame); frame is a
    // frame index (0-21), not a pixel quantity -- scroll/animation math
    // above is unaffected (see race_left_panel_init.c).
    panel_blit(BACKBUFFER + RACE_BB_STRIDE * RS_Y(72) + RS_X(64 + CURRENT_VIEWPORT_X), panel_car_strip + RS2(0x400) * frame, RS_X(32), RS_Y(32), 0);

    // panel_road_strip is now native (24x24 classic per frame): classic
    // row 112 for car 1, stepping 32 classic rows per car.
    n = 0;
    while(++n < NUM_OF_CARS){

        frame = (int)(panel_car_y_fixed[n]+0x8000)>>0x10;

        panel_blit(BACKBUFFER + RACE_BB_STRIDE*RS_Y(0x20 * n + 80) + RS_X(72 + CURRENT_VIEWPORT_X), panel_road_strip + RS2(0x240) * frame, RS_X(24), RS_Y(24), 0);
    }

// POSITIONS
    panel_car_positions[0] = car_state_list[panel_car_slots[0]].Position;
    panel_car_positions[1] = car_state_list[panel_car_slots[1]].Position;
    panel_car_positions[2] = car_state_list[panel_car_slots[2]].Position;
    panel_car_positions[3] = car_state_list[panel_car_slots[3]].Position;

// SPEEDMETER
    // For every gauge-arc point from the current speed up to the maximum,
    // blank (to 0) the lit gauge pixels (0x40..0x7f) along a line from that
    // arc point down to the hub at classic (0x20, 0x21). The original did
    // this with 8/16-bit register arithmetic (8.8 fixed-point slope, 8-bit
    // row counter) that only fits the classic/2x gauge size; this is the
    // same algorithm in plain int math, in native coordinates.
    // track_panel_y_pos/x_pos are already native (race_left_panel_init.c).
    // arc: the arc point the speed reaches (of 0xa2)
    arc = (int)(162.0*((double)car_state_list[MY_CAR_IDX].Speed/(double)car_params[MY_CAR_IDX].MaxSpeed));
    arc++;
    if(arc < 1) arc = 1;

    while(arc < 0xa2){

        int arc_y = track_panel_y_pos[arc];
        int arc_x = track_panel_x_pos[arc];
        int rows = RS_Y(0x21) - arc_y;

        if(rows > 0){

            int slope = (RS_X(0x20) - arc_x) * 256 / rows;	// 8.8 fixed point, truncated like the original idiv
            int acc = 0;
            __BYTE__ * row_base = BACKBUFFER + RACE_BB_STRIDE * arc_y + RS_X(0x20 + CURRENT_VIEWPORT_X) + arc_x;

            k = -1;
            while(++k < rows){

                acc += slope;
                __BYTE__ * p = row_base + RACE_BB_STRIDE * k + (acc >> 8);
                i = -1;
                while(++i < RS_X(2)){

                    if((signed char)p[i] >= 0x40) p[i] = 0;
                }
            }
        }

        arc++;
    }

    if((int)car_params[MY_CAR_IDX].Weapons == 0){

// NO WEAPONS - TIME
        if((int)lap_display_timer <= 0){

            panel_race_time_draw(lap_prev_ticks);
        }
        else {

            panel_race_time_draw(lap_record_ticks);

            lap_display_timer -= frame_tick_delta;
            if((int)lap_display_timer < 0) lap_display_timer = 0;
        }
    }
    else {

// AMMO BAR
        // n stays the classic-scale (max 0x37) ammo-derived width.
        n = (int)((11.0/2048.0/10.0)*(double)(int)car_params[MY_CAR_IDX].Ammo);
        n = (n < 0) ? 0x37 : 0x37-n;

        if(n != 0){

            int n2 = RS_X(n);
            __BYTE__* d = BACKBUFFER + RACE_BB_STRIDE*RS_Y(47) + RS_X(91 + CURRENT_VIEWPORT_X) - n2;
            j = RS_Y(3);
            do {
                i = n2;
                do {
                    *d++ = 0;
                } while (--i);
                d += RACE_BB_STRIDE - n2;
            } while (--j);
        }

// MINES BAR
        // SIDEBOM1_BPK is now native (8x6 classic).
        n = -1;
        while(++n < (int)car_params[MY_CAR_IDX].Mines){

            panel_blit(BACKBUFFER + RACE_BB_STRIDE*RS_Y(41) + RS_X(8 * n + 32 + CURRENT_VIEWPORT_X), SIDEBOM1_BPK, RS_X(8), RS_Y(6), 1);
        }
    }

// TURBO BAR SOMETHING
    n = (int)((57.0/1024.0/100.0)*(double)(int)car_params[MY_CAR_IDX].Turbo);
    n = (n < 0) ? 0x3a : 0x3a-n;

    if(n != 0){

        int n2 = RS_X(n);
        __BYTE__* d = BACKBUFFER + RACE_BB_STRIDE*RS_Y(34) + RS_X(94 + CURRENT_VIEWPORT_X) - n2;
        j = RS_Y(7);
        do {
            i = n2;
            do {
                if ((signed char)*d >= 0x40) *d = 0;
                d++;
            } while (--i);
            d += RACE_BB_STRIDE - n2;
        } while (--j);
    }

// DAMAGE PERCENTAGE SYMBOL
    // lap_marker_sprites/hud_damage_base_sprite are now native (8x10 classic).
    n = (int)(100.0-dRMath_ceil((double)(int)car_params[MY_CAR_IDX].Health*(1.0/1024.0)));
    k = hud_damage_percentage_draw(lap_marker_sprites, RS_X(8), RS_Y(10), n, 0, RACE_BB_STRIDE*RS_Y(71)+RS_X(46+CURRENT_VIEWPORT_X), -RS_X(8), -RS_X(16));

    panel_blit(BACKBUFFER + k, hud_damage_base_sprite, RS_X(8), RS_Y(10), 1);

    DamageWarning();

// MY CAR DAMAGE PREVIEW
    // hud_health_strip is now native (64x21 classic per frame).
    if((n = (int)dRMath_ceil((double)(int)car_params[MY_CAR_IDX].Health/20480.0)) < 0) n = 0;

    panel_blit(BACKBUFFER + RACE_BB_STRIDE * RS_Y(50) + RS_X(CURRENT_VIEWPORT_X + 0x20), hud_health_strip + RS2(0x540) * (5 - n), RS_X(64), RS_Y(21), 0);

// DEATH CROSS
    // RASTI1_BPK is now native (64x32 classic).
    n = -1;
    while(++n < NUM_OF_CARS){

        if((int)car_params[panel_car_slots[n]].Health <= 0){

            panel_blit(BACKBUFFER + RACE_BB_STRIDE * RS_Y(0x20 * n + 72) + RS_X(CURRENT_VIEWPORT_X + 0x20), RASTI1_BPK, RS_X(64), RS_Y(32), 1);
        }
    }
}
