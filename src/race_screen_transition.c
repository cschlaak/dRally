#include "drally.h"
#include "drmemory.h"
#include "drally_structs_free.h"
#include "drmath.h"

static __DWORD__ screen_transition_scale;
static __DWORD__ transition_cos_value;
static __DWORD__ transition_height;
static __DWORD__ transition_position;
static __DWORD__ transition_scale_factor;
static __DWORD__ transition_sweep_width;





#define LOCAL_PI 3.14159265359

/*
	Both transitions render natively, straight into RACE_VGA13_ACTIVESCREEN,
	sampling snapshots of the last composed race frame (zoomed world + HUD,
	see race_view.c) taken from the screen itself.
	sampling native snapshots of the race view. The original drew into a
	classic 320x200 canvas; every geometric quantity below is the original's
	formula evaluated per native pixel (row counts, widths and offsets are
	RS_X()/RS_Y() of the classic ones), so the motion is identical but the image
	stays at full resolution.

	Snapshots (both RS_X/RS_Y-scaled copies of the original's bpk_entry_temp_buf
	layout, which no longer fits that shared scratch buffer):
	- view:  the TRACK_W-wide track area right of the side panel (classic
	         columns 0xa0..0x19f), RS_Y(200) rows plus one blank row (the
	         original's zeroed row at +0xc800), plus one guard byte in front
	         (the exit sweep reads offset -1, as the original did).
	- panel: the PANEL_W-wide side panel (classic columns 0x60..0x9f).
*/
// The track view now spans the full screen width (the side panel is a
// half-size overlay -- see race_view.c), so the whole screen is treated as
// the view and there is no separately sliding panel strip (PANEL_W 0;
// originally RS_X(0x100) view right of a RS_X(0x40) panel).
#define TRACK_W		RACE_SCREEN_W
#define PANEL_W		0
#define VIEW_H		RS_Y(200)

// The squeezes' "height" (row*170*cos/256 -- a column count the original
// computed from a row number, both classic): row_times_cos is the native
// row times 170*cos, the result native columns of the same classic amount.
#define SQUEEZE_COLS(row_times_cos)	((row_times_cos)*RACE_SCALE_X/(256*RACE_SCALE_Y))

static __BYTE__ *	snap_alloc;
static __BYTE__ *	snap_view;
static __BYTE__ *	snap_panel;

static void transition_snapshots_capture(int flip_vertical){

	int 	row, src_row;

	snap_alloc = allocateMemory(1+TRACK_W*(VIEW_H+1)+PANEL_W*VIEW_H);
	snap_alloc[0] = 0;
	snap_view = snap_alloc+1;
	snap_panel = snap_view+TRACK_W*(VIEW_H+1);

	row = -1;
	while(++row < VIEW_H){

		src_row = flip_vertical ? (VIEW_H-1-row) : row;
		memcpy(snap_view+TRACK_W*row, RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*src_row+PANEL_W, TRACK_W);
		memcpy(snap_panel+PANEL_W*row, RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*row, PANEL_W);
	}

	memset(snap_view+TRACK_W*VIEW_H, 0, TRACK_W);
}

static void transition_snapshots_free(void){

	dRMemory_free(snap_alloc);
}

// Side panel sliding in/out from the left: the rightmost RS_X(visible) native
// columns of every panel row, at screen column 0.
static void transition_panel_draw(int visible){

	int 	row;

	if((visible <= 0)||(PANEL_W == 0)) return;

	row = -1;
	while(++row < VIEW_H) memcpy(RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*row, snap_panel+PANEL_W*(row+1)-RS_X(visible), RS_X(visible));
}

// ENTERING RACE SCREEN ANIMATION
void race_screen_transition_enter(void){

	__DWORD__ 	volume;
	double 	angle, dangle;
	int 	n, i, j, k, col, acc, width, car_pal_first, car_pal_last;
	int 	i_tmp, i_r, i_g, i_b;
	__BYTE__ *	dst_row;
	__BYTE__ *	src_row;


	memcpy(transition_palette, track_palette, 0x300);
	// palette entries of my car's colors stay colored, the rest turns grey
	car_pal_last = 0xa*MY_CAR_IDX+0x18;
	car_pal_first = 0xa*MY_CAR_IDX+0xf;

	i = -1;
	while(++i < 0x20){

		n = -1;
		while(++n < 0x100){

			if((n >= car_pal_first)&&(n <= car_pal_last)){

				i_r = (i*transition_palette[n].r+0x10)>>0x5;
				i_g = (i*transition_palette[n].g+0x10)>>0x5;
				i_b = (i*transition_palette[n].b+0x10)>>0x5;

				transition_palette_float[n].r = (float)i_r/90.0f;
				transition_palette_float[n].g = (float)i_g/90.0f;
				transition_palette_float[n].b = (float)i_b/90.0f;
			}

			if((n < car_pal_first)||(car_pal_last < n)){

				i_tmp = (299*transition_palette[n].r+588*transition_palette[n].g+113*transition_palette[n].b)/1000;
				i_tmp = (i*i_tmp+0x10)>>0x5;

				transition_palette_float[n].r = (float)i_tmp/90.0f;
				transition_palette_float[n].g = (float)i_tmp/90.0f;
				transition_palette_float[n].b = (float)i_tmp/90.0f;
			}
		}
	}

	transition_snapshots_capture(0);	// from the composed frame, before clearing
	VGA13_PRESENTCLEARSCREEN();
	dangle = 0.9;
	angle = 1.0;
	counter2_val = 0;

	while(1){

		n = -1;
		while(++n < 0x100){

			__DISPLAY_SET_PALETTE_COLOR(
				(int)((double)transition_palette_float[n].b*angle),
				(int)((double)transition_palette_float[n].g*angle),
				(int)((double)transition_palette_float[n].r*angle),
				n);
		}

		if((volume = (int)((double)0x2d8*angle)) > 0xffff) volume = 0xffff;
		dRally_Sound_setMasterVolume(volume);

		transition_panel_draw((int)(angle/1.4));

		// (Each frame is presented once, by timing_wait_one_frame() below -- or,
		// for the last one, by the first wait after the loop. The original also
		// "presented" right here and after the squeeze, free on VGA but two
		// more full-screen uploads per frame here, which made it stutter.)

		// "Door opening" squeeze of the track view: native row k samples
		// snapshot row position/256 (vertical stretch 1/sin), and squeezes
		// its TRACK_W source pixels into TRACK_W-1-height destination
		// pixels, centered (height = row*170*cos/256), via the original's
		// carry-accumulator stepping (8-bit at classic, TRACK_W-modulus here).
		// height is a column count computed from a row: SQUEEZE_COLS() turns
		// the native row into the native columns of the same classic amount.
		transition_cos_value = (int)(170.0*dRMath_cos( LOCAL_PI*angle/180.0 ));
		screen_transition_scale = (int)(256.0/dRMath_sin( LOCAL_PI*angle/180.0 ));
		transition_position = 0;
		k = -1;
		while(++k < VIEW_H){

			transition_scale_factor = transition_position/256;
			if((int)transition_scale_factor > VIEW_H) transition_scale_factor = VIEW_H;
			transition_height = SQUEEZE_COLS(transition_scale_factor*transition_cos_value);

			col = (int)transition_height/2;
			width = TRACK_W-1-(int)transition_height;
			acc = 0;
			dst_row = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*k+PANEL_W;
			src_row = snap_view+TRACK_W*transition_scale_factor;

			n = -1;
			while(++n < TRACK_W){

				acc += width;
				if(acc >= TRACK_W){ acc -= TRACK_W; col++; }
				dst_row[col] = src_row[n];
			}

			transition_position += screen_transition_scale;
		}

		if(angle >= 90.0) break;

		n = -1;
		while(++n <= (int)counter2_val) dangle *= 1.02;

		angle += dangle;

		if(angle > 90.0) angle = 90.0;
		counter2_val = 0;
		timing_wait_one_frame();
	}

	transition_snapshots_free();

	n = -1;
	while(++n < 0x14) timing_wait_one_frame();

	i = 0x100;
	while(1){

		n = -1;
		while(++n < 0x100){

			if((i_r = (i*transition_palette[n].r+(17*(0x100-i)*transition_palette[n].r)/10+0x80)>>0x8) > 0x3f) i_r = 0x3f;
			if((i_g = (i*transition_palette[n].g+(17*(0x100-i)*transition_palette[n].g)/10+0x80)>>0x8) > 0x3f) i_g = 0x3f;
			if((i_b = (i*transition_palette[n].b+(17*(0x100-i)*transition_palette[n].b)/10+0x80)>>0x8) > 0x3f) i_b = 0x3f;
			j = 0xa*MY_CAR_IDX+0xf;

			if((j <= n)&&((j+9) >= n)) __DISPLAY_SET_PALETTE_COLOR(i_b, i_g, i_r, n);
		}

		timing_wait_one_frame();
		i -= 0x32;
		if(i < 0) break;
	}

	i = 0x100;
	while(1){

		n = -1;
		while(++n < 0x100){

			if((i_r = ((0x100-i)*transition_palette[n].r+(17*i*transition_palette[n].r)/10+0x80)>>0x8) > 0x3f) i_r = 0x3f;
			if((i_g = ((0x100-i)*transition_palette[n].g+(17*i*transition_palette[n].g)/10+0x80)>>0x8) > 0x3f) i_g = 0x3f;
			if((i_b = ((0x100-i)*transition_palette[n].b+(17*i*transition_palette[n].b)/10+0x80)>>0x8) > 0x3f) i_b = 0x3f;
			j = 0xa*MY_CAR_IDX+0xf;

			if((j <= n)&&((j+9) >= n)) __DISPLAY_SET_PALETTE_COLOR(i_b, i_g, i_r, n);
		}

		timing_wait_one_frame();
		i -= 0xa;
		if(i < 0) break;
	}

	n = -1;
	while(++n < 0x32) timing_wait_one_frame();

	i = -1;
	while(++i < 0x20){

		n = -1;
		while(++n < 0x100){

			j = 0xa*MY_CAR_IDX+0xf;

			if((j > n)||((j+9) < n)){

				i_tmp = (299*transition_palette[n].r+588*transition_palette[n].g+113*transition_palette[n].b)/1000;

				i_r = (i*transition_palette[n].r+i_tmp*(0x20-i)+0x10)>>5;
				i_g = (i*transition_palette[n].g+i_tmp*(0x20-i)+0x10)>>5;
				i_b = (i*transition_palette[n].b+i_tmp*(0x20-i)+0x10)>>5;

				__DISPLAY_SET_PALETTE_COLOR(i_b, i_g, i_r, n);
			}
		}

		timing_wait_one_frame();
	}

	info_screen_fade_step = 0x3f;
	counter2_val = 0;
	race_input_frame = counter2_val;
	counter3_val = 0;
	counter3_val = mp_next_send_tick;
	prev_frame_tick = counter3_val;

	return;
}

// The exit spin's divisors for the native source column / row (see below).
#define SPIN_DIV_X			(2048*RACE_SCALE_Y)
#define SPIN_DIV_Y			(2048*RACE_SCALE_X)

// floor(a/b), b > 0.
static int floor_div(int a, int b){

	int 	q;

	q = a/b;
	if(a%b < 0) q--;

	return q;
}

// LEAVING RACE SCREEN ANIMATION
void race_screen_transition_exit(void){

	float 	spin;
	double 	angle, dangle, fade;
	int		i, j, n, k, col, acc, width, height, row, visible;
	int		rot_cos, rot_sin, sx, sy, idx, nx, ny;
	int		sx_rem, sy_rem, sx_step, sy_step, sx_step_rem, sy_step_rem;
	__BYTE__ *	view;
	__BYTE__ *	dst_row;
	__BYTE__ *	src_row;


	if(CURRENT_VIEWPORT_X != 0x40){

		n = -1;
		while(++n < 0x100){

			transition_palette_float[n].r = (float)((double)track_palette[n].r/150.0);
			transition_palette_float[n].g = (float)((double)track_palette[n].g/150.0);
			transition_palette_float[n].b = (float)((double)track_palette[n].b/150.0);
		}

		// Native snapshot of the whole visible view.
		view = allocateMemory(RACE_SCREEN_W*RACE_SCREEN_H);
		n = -1;
		memcpy(view, RACE_VGA13_ACTIVESCREEN, RACE_SCREEN_W*RACE_SCREEN_H);

		n = -1;
		while(++n < 600){

			cos_lookup_table[n] = (int)(1024.0*dRMath_cos((double)n*(157.0/15000.0)));
			trig_lookup_table[n] = (int)(1024.0*dRMath_sin((double)n*(157.0/15000.0)));
		}

		spin = 8.0f;	// grows by 4% per frame up to 150

		while(1){

			counter2_val = 0;
			race_input_frame = counter2_val;
			timing_wait_one_frame();

			fade = 150.0-(double)spin;

			n = -1;
			while(++n < 0x100){

				__DISPLAY_SET_PALETTE_COLOR(
					(int)(fade*(double)transition_palette_float[n].b),
					(int)(fade*(double)transition_palette_float[n].g),
					(int)(fade*(double)transition_palette_float[n].r),
					n);
			}

			dRally_Sound_setMasterVolume(0x1b4*(int)fade);
			idx = 0x257-((int)(double)spin-0x8);
			rot_cos = cos_lookup_table[idx];	// 1024 * cos
			rot_sin = trig_lookup_table[idx];	// 1024 * sin

			// Spin: the original rotated 2x2-classic-pixel cells about the
			// screen's top-left corner, sampling source (cos*u - sin*v,
			// sin*u + cos*v) at the cell center (u, v) in classic pixels.
			// Per native pixel (i, j) the center is u = (2i+1)/(2*SX),
			// v = (2j+1)/(2*SY) classic pixels (SX, SY = RACE_SCALE_X/_Y),
			// and the native source is SX times the rotated classic column,
			// SY times the row -- with cos, sin in 1024ths:
			//   sx = floor((cos*SY*(2i+1) - sin*SX*(2j+1)) / (2048*SY))
			//   sy = floor((sin*SY*(2i+1) + cos*SX*(2j+1)) / (2048*SX))
			// (for SX = SY the scale cancels). Both numerators grow by a
			// constant per pixel, so sx/sy are stepped as quotient + remainder
			// instead of dividing per pixel.
			sx_step = floor_div(2*rot_cos*RACE_SCALE_Y, SPIN_DIV_X);
			sx_step_rem = 2*rot_cos*RACE_SCALE_Y-sx_step*SPIN_DIV_X;
			sy_step = floor_div(2*rot_sin*RACE_SCALE_Y, SPIN_DIV_Y);
			sy_step_rem = 2*rot_sin*RACE_SCALE_Y-sy_step*SPIN_DIV_Y;

			j = -1;
			while(++j < RACE_SCREEN_H){

				dst_row = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*j;
				nx = rot_cos*RACE_SCALE_Y-rot_sin*RACE_SCALE_X*(2*j+1);
				ny = rot_sin*RACE_SCALE_Y+rot_cos*RACE_SCALE_X*(2*j+1);
				sx = floor_div(nx, SPIN_DIV_X);
				sx_rem = nx-sx*SPIN_DIV_X;
				sy = floor_div(ny, SPIN_DIV_Y);
				sy_rem = ny-sy*SPIN_DIV_Y;

				i = -1;
				while(++i < RACE_SCREEN_W){

					dst_row[i] = ((sx <= 0)||(sx >= RACE_SCREEN_W)||(sy <= 0)||(sy >= RACE_SCREEN_H)) ? 0 : view[RACE_SCREEN_W*sy+sx];

					sx += sx_step;
					sx_rem += sx_step_rem;
					if(sx_rem >= SPIN_DIV_X){ sx_rem -= SPIN_DIV_X; sx++; }
					sy += sy_step;
					sy_rem += sy_step_rem;
					if(sy_rem >= SPIN_DIV_Y){ sy_rem -= SPIN_DIV_Y; sy++; }
				}
			}

			n = -1;
			while(++n <= (int)counter2_val){

				// (the original compared the float's bits with 0x43160000 = 150.0f
				// as an int, the same as a float compare for positive values)
				if(spin < 150.0f) spin = (float)(1.04*(double)spin);
			}

			if(spin > 150.0f) spin = 150.0f;
			if(spin == 150.0f){

				__VGA13_PRESENTSCREEN__();	// the last frame (the others: the wait at the top)
				break;
			}
		}

		dRMemory_free(view);
	}
	else {

		n = -1;
		while(++n < 0x100){

			transition_palette_float[n].r = (float)((double)track_palette[n].r/90.0);
			transition_palette_float[n].g = (float)((double)track_palette[n].g/90.0);
			transition_palette_float[n].b = (float)((double)track_palette[n].b/90.0);
		}

		// Track view snapshot vertically flipped (the original swapped its
		// rows in place), since the sweep below walks it bottom-up.
		transition_snapshots_capture(1);
		dangle = 0.9;
		angle = 90.0;
		transition_sweep_width = 0x40;
		counter2_val = 0;

		while(1){

			n = -1;
			while(++n < 0x100){

				__DISPLAY_SET_PALETTE_COLOR(
					(int)((double)transition_palette_float[n].b*angle),
					(int)((double)transition_palette_float[n].g*angle),
					(int)((double)transition_palette_float[n].r*angle),
					n);
			}

			dRally_Sound_setMasterVolume(0x2d8*(int)angle);

			screen_transition_scale = (int)(256.0/dRMath_sin(LOCAL_PI*angle/180.0));
			transition_cos_value = (int)(170.0*dRMath_cos(LOCAL_PI*angle/180.0));

			transition_position = VIEW_H*screen_transition_scale;

			// Side panel sliding out, then clear the strip it just vacated.
			visible = (int)(angle/1.4);
			transition_panel_draw(visible);

			// (presented once per frame: by timing_wait_one_frame() below, the
			// last frame before the break -- see race_screen_transition_enter())

			if((PANEL_W > 0)&&((int)transition_sweep_width > visible)){

				n = -1;
				while(++n < VIEW_H) memset(RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*n+RS_X(visible), 0, RS_X((int)transition_sweep_width-visible));
			}

			transition_sweep_width = visible;

			// "Door closing" squeeze, bottom-up over the flipped snapshot:
			// same stepping as race_screen_transition_enter(), except the
			// original writes before advancing and samples one byte early,
			// and blanks RS_X(10) columns on each side of the squeezed row to
			// erase the previous (wider) frame's edges.
			k = -1;
			while(++k < VIEW_H){

				row = (int)transition_position>>8;
				if(row > VIEW_H) row = VIEW_H;
				height = SQUEEZE_COLS(row*(int)transition_cos_value);
				transition_height = height;

				dst_row = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*k+PANEL_W;

				n = -1;
				while(++n < RS_X(10)){

					col = height/2-RS_X(10)+n;
					if(col >= 0) dst_row[col] = 0;
				}

				col = height/2;
				width = TRACK_W-1-height;
				acc = 0;
				src_row = snap_view+TRACK_W*row-1;

				n = -1;
				while(++n < TRACK_W){

					dst_row[col] = src_row[n];
					acc += width;
					if(acc >= TRACK_W){ acc -= TRACK_W; col++; }
				}

				n = -1;
				while(++n < RS_X(10)){

					col = height/2+TRACK_W-1-height+n;
					if(col > TRACK_W-1) break;
					dst_row[col] = 0;
				}

				transition_position -= screen_transition_scale;
			}

			if(angle <= 1.0){

				__VGA13_PRESENTSCREEN__();
				break;
			}

			n = -1;
			while(++n <= (int)counter2_val) dangle *= 1.02;

			angle -= dangle;
			if(angle < 1.0) angle = 1.0;
			counter2_val = 0;
			timing_wait_one_frame();
		}

		transition_snapshots_free();
	}

	counter2_val = 0;
	race_input_frame = counter2_val;
	counter3_val = 0;
	counter3_val = mp_next_send_tick;
	prev_frame_tick = counter3_val;
}
