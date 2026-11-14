#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drally_keyboard.h"
#include "drmemory.h"
#include "sfx.h"
#include "gamepad.h"

static __POINTER__ dialog_anim_buf;
static __DWORD__ dialog_anim_frame_delta;
static __POINTER__ dialog_bg_buf;
static __DWORD__ dialog_msg_chars_out;
static __DWORD__ dialog_msg_x;
static __DWORD__ dialog_msg_y;
static __DWORD__ dialog_particle_gravity;
static __DWORD__ dialog_particle_spawn_idx;
static __DWORD__ dialog_particles_done;

// One of the dialog's flying message-box blocks.

	// Race-context only (pause/race-over dialogs only ever show mid-race),
	// so this targets the race view's own native buffer -- see
	// drally_display.h's RACE_VGA13 comment.
	//
	// The particle animation's physics (spawn positions, gravity,
	// velocities, the 16.16 fixed-point x/y in dialog_anim_particles) stays
	// in the original classic 320x200 coordinate space. Everything drawn is
	// native: dialog_anim_buf/dialog_bg_buf are native RACE_SCREEN_W x
	// RACE_SCREEN_H canvases, and each particle -- one 4x4-classic-pixel
	// block of the (native) CPY_GEN_MES_BPK message box -- is drawn at its
	// scaled position. Particles store their source block's classic position
	// in the message box (_10 = x, _14 = y) instead of the original's copied
	// 4x4 pixel values.
	//
	// The box is shown at HALF size (like the race HUD, see race_view.c):
	// the particles fly to a half-size box with the original's centre
	// (DIALOG_BOX_X/Y below, instead of 57..261 x 64..140) and each 4x4
	// block is drawn 2x2 classic (every second native pixel). The fly-in
	// from the bottom edge and the explosion are unchanged.

	static int particle_spawn_x_table[100];

#define DIALOG_CANVAS_SIZE	(RACE_SCREEN_W*RACE_SCREEN_H)
#define DIALOG_ROW(classic_row)	(RACE_SCREEN_W*RS_Y(classic_row))	// canvas byte offset of a classic row
#define GEN_MES_W			RS_X(0xcc)	// native message box width (204 classic)
#define DIALOG_BOX_X		(0x39+0xcc/4)	// classic top-left of the half-size box: the
#define DIALOG_BOX_Y		(64+0x4c/4)		// full-size box at (0x39, 64) shrunk about its centre
#define DIALOG_BLOCK		2				// classic size a 4x4 box block is drawn at

// Copies row_count classic rows (starting at classic row row_start) of a
// native dialog canvas onto the native screen.
static void blit_dialog_rows_to_race_vga13(__POINTER__ canvas, int row_start, int row_count){

	memcpy(RACE_VGA13_ACTIVESCREEN+DIALOG_ROW(row_start), canvas+DIALOG_ROW(row_start), DIALOG_ROW(row_count));
}

// Draws particle n (its 4x4-classic block of the message box, opaque like
// the original's 4 dword writes) at half size, DIALOG_BLOCK classic pixels
// square, at classic canvas position (x, y).
static void dialog_particle_draw(int n, int x, int y){

	int 		row, col;
	__BYTE__ *	src;
	__BYTE__ *	dst;

	// The original wrote outside its canvas for particles thrown above the
	// top edge; those pixels were never visible, so just skip them.
	if((x < 0)||(y < 0)||(x > 0x140-DIALOG_BLOCK)||(y > 200-DIALOG_BLOCK)) return;

	src = CPY_GEN_MES_BPK+GEN_MES_W*RS_Y(dialog_anim_particles[n].block_y)+RS_X(dialog_anim_particles[n].block_x);
	dst = dialog_anim_buf+RACE_SCREEN_W*RS_Y(y)+RS_X(x);

	row = -1;
	while(++row < RS_Y(DIALOG_BLOCK)){

		col = -1;
		while(++col < RS_X(DIALOG_BLOCK)) dst[RACE_SCREEN_W*row+col] = src[GEN_MES_W*(row*4/DIALOG_BLOCK)+col*4/DIALOG_BLOCK];
	}
}

// Remembers which message-box block particle n carries (the current
// dialog_msg_x/y walk position).
static void dialog_particle_set_block(int n){

	dialog_anim_particles[n].block_x = dialog_msg_x;
	dialog_anim_particles[n].block_y = dialog_msg_y;
}

// Snapshots the last composed race frame (zoomed world + HUD, see
// race_view.c) from the screen into the native dialog_bg_buf.
static void dialog_background_capture(void){

	int n;

	n = -1;
	while(++n < RACE_SCREEN_H) memcpy(dialog_bg_buf+RACE_SCREEN_W*n, RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*n, RACE_SCREEN_W);
}

static int r204(unsigned int val){

	val %= 204;

	return (val>101)?(203-val):val;
}

// PAUSE, RACE OVER, DIALOG BOX LOAD ANIMATION
static void race_pause_dialog_load_anim(void){

    int     i, n, k, l, idle;

    idle = 0;	// waiting particles seen so far: at most 0x13 are launched per call
    dialog_particles_done = 0;

    n = -1;
    while(++n < 969){

		if(dialog_anim_particles[n].timer != 100){

            l = dialog_anim_frame_delta+dialog_anim_particles[n].timer;

            if(l >= 70){

                k = dialog_anim_particles[n].timer-1;
                while(++k < 70){

                    dialog_anim_particles[n].x += dialog_anim_particles[n].vx;
                    dialog_anim_particles[n].y += dialog_anim_particles[n].vy;
                }

                dialog_anim_particles[n].timer = 70;
            }
            else {
                    
                dialog_anim_particles[n].timer += dialog_anim_frame_delta;
                
                i = -1;
                while(++i < (int)dialog_anim_frame_delta){
                    
                    dialog_anim_particles[n].x += dialog_anim_particles[n].vx;
                    dialog_anim_particles[n].y += dialog_anim_particles[n].vy;
                }

                dialog_particle_draw(n, (int)(dialog_anim_particles[n].x+0x8000)>>0x10, (int)(dialog_anim_particles[n].y+0x8000)>>0x10);
            }

            if(dialog_anim_particles[n].timer >= 70){

                dialog_particle_draw(n, (int)(dialog_anim_particles[n].x+0x8000)>>0x10, (int)(dialog_anim_particles[n].y+0x8000)>>0x10);
                dialog_particles_done++;
            }
        }
        else {

            idle++;

            if(((int)dialog_msg_chars_out < 0xf24)&&(idle < 0x14)){

                dialog_particle_set_block(n);
                dialog_anim_particles[n].x = 0x10000*particle_spawn_x_table[dialog_particle_spawn_idx];
                dialog_anim_particles[n].y = 0xc40000;

				// Velocity to reach the block's place in the half-size box in 70
				// steps from the spawn point (x, 0xc4). Originally the full-size
				// box at x + 0x39 + (CURRENT_VIEWPORT_X>>1) -- centred on the view
				// right of the side panel; the view now always spans the full
				// width (half-size panel overlay, see race_view.c) -- and y + 64.
				k = (int)(DIALOG_BOX_X + (int)dialog_msg_x*DIALOG_BLOCK/4 - particle_spawn_x_table[dialog_particle_spawn_idx]);
				k <<= 0x10;
				dialog_anim_particles[n].vx = k / 70;
				k = (int)(DIALOG_BOX_Y + (int)dialog_msg_y*DIALOG_BLOCK/4 - 0xc4);
				k <<= 0x10;
				dialog_anim_particles[n].vy = k / 70;
                dialog_anim_particles[n].timer = 0;
                dialog_msg_chars_out += 0x4;
                dialog_msg_y += 0x4;

                if(dialog_msg_y == 0x4c){

                    dialog_msg_y = 0;
                    dialog_msg_x += 0x4;
                }

                dialog_particle_spawn_idx++;
                if((int)dialog_particle_spawn_idx >= 100) dialog_particle_spawn_idx = 0;
            }
        }
    }
}

// PAUSE, RACE OVER, DIALOG BOX UNLOAD ANIMATION
static int race_pause_dialog_unload_anim(void){

	int 	i, j, n, rslt;

	rslt = 0;
	n = -1;
	while(++n < 969){

		if(dialog_anim_particles[n].timer <= 70){
	
			i = -1;
			while(++i < (int)dialog_anim_frame_delta){
				
				dialog_anim_particles[n].vy += dialog_particle_gravity;
				dialog_anim_particles[n].x += dialog_anim_particles[n].vx;
				dialog_anim_particles[n].y += dialog_anim_particles[n].vy;
			}

			if((int)dialog_anim_particles[n].x <= 0){

				dialog_anim_particles[n].x = 0;
				dialog_anim_particles[n].vx = 0-dialog_anim_particles[n].vx;
			}

			if((int)dialog_anim_particles[n].x >= 0x13c0000){

				dialog_anim_particles[n].x = 0x13c0000;
				dialog_anim_particles[n].vx = 0-dialog_anim_particles[n].vx;
			}

			i = (int)(dialog_anim_particles[n].y+0x8000)>>0x10;
			j = (int)(dialog_anim_particles[n].x+0x8000)>>0x10;

			if(i <= 196){

				dialog_particle_draw(n, j, i);
			}
			else {

				dialog_anim_particles[n].timer = 70;
				rslt++;
			}
		}
	}

	return rslt;
}

void race_pause_dialog_show(__DWORD__ auto_close){

	int 		i, j, n;
	__BYTE__ 	pad_racing;

	pad_racing = gamepad_race_mode(0);		// gamepads press keys over the dialog (gamepad.c)

    dialog_msg_x = 0;
    dialog_msg_y = 0;
    dialog_particle_spawn_idx = 0;
    dialog_msg_chars_out = 0;
    dialog_anim_buf = allocateMemory(DIALOG_CANVAS_SIZE);
    dialog_bg_buf = allocateMemory(DIALOG_CANVAS_SIZE);
    j = 0;
    memset(dialog_anim_buf, 0, DIALOG_CANVAS_SIZE);

	dialog_background_capture();

	n = -1;
    while(++n < 969){

		dialog_anim_particles[n].x = 0;
		dialog_anim_particles[n].y = 0;
		dialog_anim_particles[n].vx = 0;
		dialog_anim_particles[n].vy = 0;
		dialog_anim_particles[n].timer = 0x64;
    }

	n = -1;
    while(++n < 100) particle_spawn_x_table[n] = rand_watcom106()%316;

	memcpy(dialog_anim_buf, dialog_bg_buf, DIALOG_CANVAS_SIZE);
	blit_dialog_rows_to_race_vga13(dialog_anim_buf, 0, 200);
    __VGA13_PRESENTSCREEN__();
    dRally_Sound_freeEffectChannel(0x5);
    dRally_Sound_pushEffect(0x5, SFX_MONSTER, 0, 0x10000, 0x28000, 0x8000);
    memset(kmap, 0, 0x100);
    dialog_particles_done = 0;

    i = 0;
	n = 0;
	while(n == 0){

		if(((int)dialog_particles_done >= 0x3c8)&&(i == 0)){
		
		    i = 0x1;
		    dRally_Sound_freeEffectChannel(0x5);
        }

		if((kmap[DR_SCAN_ENTER] != 0)||(kmap[DR_SCAN_KP_ENTER] != 0)||(kmap[DR_SCAN_Y] != 0)||(kmap[DR_SCAN_N] != 0)) n = 0x1;
		if(kmap[DR_SCAN_F1] != 0) j = n = 0x1;
		if((race_pause_dialog_result == -1)&&(kmap[DR_SCAN_Y] == 1)) race_pause_dialog_result = 0x1;

		resetCounter(2);
		resetCounter(5);
		timing_wait_one_frame();
		blit_dialog_rows_to_race_vga13(dialog_anim_buf, 64, 136);
		memcpy(dialog_anim_buf+DIALOG_ROW(64), dialog_bg_buf+DIALOG_ROW(64), DIALOG_ROW(136));
		race_pause_dialog_load_anim();
		dialog_anim_frame_delta = getCounter(2);
		if((int)dialog_anim_frame_delta < 1) dialog_anim_frame_delta = 1;
		if(((int)dialog_particles_done >= 0x3c8)&&(auto_close != 0)) n = 0x1;
	}

	memset(kmap, 0, 0x100);
	dRally_Sound_freeEffectChannel(0x5);

	dialog_msg_y = 0;
	dialog_particle_gravity = 0x3333;
	dialog_msg_x = 0;

	i = 0;
	n = -1;
	while(++n < 969){

		dialog_anim_particles[n].vx = 0x10000*((rand_watcom106()%4)-2);
		dialog_anim_particles[n].vy = 0x10000*((rand_watcom106()%3)-r204(dialog_msg_x)/25);
		dialog_particle_set_block(n);
		if(dialog_anim_particles[n].timer != 0x64) i++;
		dialog_msg_y += 4;
		
		if(dialog_msg_y == 0x4c){
		
			dialog_msg_y = 0;
			dialog_msg_x += 4;
		}
	}

	dRally_Sound_pushEffect(0x5, SFX_EXPLOSION, 0, 0x10000, 0x28000, 0x8000);

	while(1){

		resetCounter(5);
		resetCounter(2);
		timing_wait_one_frame();
		blit_dialog_rows_to_race_vga13(dialog_anim_buf, 0, 200);
		memcpy(dialog_anim_buf, dialog_bg_buf, DIALOG_CANVAS_SIZE);
		if(race_pause_dialog_unload_anim() >= i) break;
		dialog_anim_frame_delta = getCounter(2);
		if((int)dialog_anim_frame_delta < 1) dialog_anim_frame_delta = 1;
	}

	dRally_Sound_freeEffectChannel(0x5);
	blit_dialog_rows_to_race_vga13(dialog_bg_buf, 0, 200);
	__VGA13_PRESENTSCREEN__();
	dRMemory_free(dialog_anim_buf);
	dRMemory_free(dialog_bg_buf);
	resetCounter(5);
	resetCounter(2);
	setCounter(3, mp_next_send_tick);
	prev_frame_tick = mp_next_send_tick;
	if(j != 0) kmap[DR_SCAN_F1] = 0x1;
	gamepad_race_mode(pad_racing);
}

void race_pause_dialog_hide(__DWORD__ prompt_mode){

	__DWORD__	close_input;
	int 		n, k, monster_stopped, flying;
	int 		rise[0xcc];
	__BYTE__ 	pad_racing;

	pad_racing = gamepad_race_mode(0);		// gamepads press keys over the dialog (gamepad.c)
	race_running_flag = 0;
	dialog_msg_x = 0;
	dialog_msg_y = 0;
	dialog_particle_spawn_idx = 0;
	dialog_msg_chars_out = 0;
	dialog_anim_buf = allocateMemory(DIALOG_CANVAS_SIZE);
	dialog_bg_buf = allocateMemory(DIALOG_CANVAS_SIZE);
	memset(dialog_anim_buf, 0, DIALOG_CANVAS_SIZE);

	// Same native snapshot + classic downsample as race_pause_dialog_show() above.
	dialog_background_capture();

	n = -1;
	while(++n < 969){

		dialog_anim_particles[n].x = 0;
		dialog_anim_particles[n].y = 0;
		dialog_anim_particles[n].vy = 0;
		dialog_anim_particles[n].vx = 0;
		dialog_anim_particles[n].timer = 0x64;
	}

	n = -1;
	while(++n < 100) particle_spawn_x_table[n] = (__DWORD__)rand_watcom106() % 0x13c;

	memcpy(dialog_anim_buf, dialog_bg_buf, DIALOG_CANVAS_SIZE);
	blit_dialog_rows_to_race_vga13(dialog_anim_buf, 0, 200);
	dRally_Sound_freeEffectChannel(5);
	dRally_Sound_pushEffect(5, 0x11, 0, 0x10000, 0x28000, 0x8000);
	memset(kmap, 0, 0x100);
	close_input = 0;	// prompt_mode 0: sum of all kmap[] bytes; 1: set by the remote's answer
	dialog_particles_done = 0;
	monster_stopped = 0;

	while(1){

		if((int)dialog_particles_done >= 0x3c8){

			if(monster_stopped == 0){
					
				dRally_Sound_freeEffectChannel(5);
				monster_stopped = 1;
			}

			if(prompt_mode == 0){

				n = -1;
				while(++n < 0x100) close_input += kmap[n];
			}

			if(prompt_mode == 1){

				if(multiplayer_answer_received(0x63) != 0) close_input = 1;
				if(multiplayer_answer_received(0x62) != 0){
				
					close_input = 1;
					race_pause_dialog_result = 1;
				}
			}

			if((prompt_mode == 0)&&(race_pause_dialog_result == -1)&&(kmap[0x15] == 1)) race_pause_dialog_result = 1;
		} // i

		if((prompt_mode == 0)&&(close_input != 0)) netpage_write_repeated_byte((race_pause_dialog_result != 1)?0x63:0x62);

		resetCounter(2);
		resetCounter(5);
		timing_wait_one_frame();
		blit_dialog_rows_to_race_vga13(dialog_anim_buf, 64, 136);
		memcpy(dialog_anim_buf+DIALOG_ROW(64), dialog_bg_buf+DIALOG_ROW(64), DIALOG_ROW(136));
		race_pause_dialog_load_anim();
		dialog_anim_frame_delta = getCounter(2);
		if((int)dialog_anim_frame_delta < 1) dialog_anim_frame_delta = 1;
		if(close_input != 0) break;
	} // w

	memset(kmap, 0, 0x100);
	dRally_Sound_freeEffectChannel(5);

	// Upward explosion speed per message-box column (0..0xc8, read at
	// multiples of 4 only): rises towards the middle, mirrored about 0x66.
	// (Slightly different from race_pause_dialog_show()'s r204().)
	// rise[0x66] is never read (the original copied it onto itself).
	n = -1;
	while(++n < 0x66) rise[n] = -(n/0x19);
	n = 0x66;
	while(++n < 0xcc) rise[n] = rise[0xcc-n];

	dialog_msg_y = 0;
	flying = 0;
	dialog_particle_gravity = 0x3333;
	dialog_msg_x = 0;

	n = -1;
	while(++n < 969){

		if(dialog_anim_particles[n].timer != 0x64) flying++;
		k = rand_watcom106()%3;
		dialog_anim_particles[n].vy = 0x10000*(rise[dialog_msg_x]+k);
		k = rand_watcom106()%4;
		dialog_anim_particles[n].vx = 0x10000*(k-2);
		dialog_particle_set_block(n);
		dialog_msg_y += 4;
		
		if(dialog_msg_y == 0x4c){

			dialog_msg_y = 0;
			dialog_msg_x += 4;
		}
	}

	dRally_Sound_pushEffect(5, 0x15, 0, 0x10000, 0x28000, 0x8000);

	while(1){

		resetCounter(2);
		resetCounter(5);
		timing_wait_one_frame();
		blit_dialog_rows_to_race_vga13(dialog_anim_buf, 0, 200);
		memcpy(dialog_anim_buf, dialog_bg_buf, DIALOG_CANVAS_SIZE);
		if(race_pause_dialog_unload_anim() >= flying) break;
		dialog_anim_frame_delta = getCounter(2);
		if((int)dialog_anim_frame_delta < 1) dialog_anim_frame_delta = 1;
	}

	dRally_Sound_freeEffectChannel(5);
	blit_dialog_rows_to_race_vga13(dialog_bg_buf, 0, 200);
	dRMemory_free(dialog_anim_buf);
	dRMemory_free(dialog_bg_buf);
	resetCounter(2);
	resetCounter(5);
	setCounter(3, mp_next_send_tick);
	prev_frame_tick = mp_next_send_tick;
	netpage_reset_all();
	race_running_flag = 1;
	gamepad_race_mode(pad_racing);
	return;
}
