#ifndef __RACE_SCALE_H
#define __RACE_SCALE_H

/* Race-view render scale relative to the original 320x200 screen, per axis:
   a classic pixel is RACE_SCALE_X native pixels wide and RACE_SCALE_Y tall.
   World and physics coordinates stay classic; every pixel-space use site
   multiplies explicitly via RS_X() (columns, widths, row strides) or RS_Y()
   (rows, heights), and RS2() for the byte size of a 2D region (or a
   whole-row offset into one). The loose GIFs are extracted at this scale
   (assets/EXTRACTED.TXT records it; the loose loader fatal-errors on any GIF
   dimension mismatch, which catches a stale extraction). The menu/career
   screens do not use this (the original 640x480).
   5 x 6: a classic pixel 1.2 times taller than wide, as mode 13h's 320x200
   showed on a 4:3 monitor and as the race's art is drawn -- the race view is
   1600x1200, already 4:3, so it is presented with square pixels, and the
   GIFs look in an image editor as they do in the game. */
#define RACE_SCALE_X		5
#define RACE_SCALE_Y		6

#define RS_X(v)				(RACE_SCALE_X*(v))				/* x coordinate / width */
#define RS_Y(v)				(RACE_SCALE_Y*(v))				/* y coordinate / height */
#define RS2(v)				(RACE_SCALE_X*RACE_SCALE_Y*(v))	/* byte size of a 2D region */

/* Race view zoom (race_view.c, F6 in a race): the world is rendered onto a
   "virtual screen" of WORLD_SCREEN_W x WORLD_SCREEN_H classic pixels
   (320x200 times the zoom factor RACE_VIEW_ZOOM_HALF/2 -- 1x, 1.5x or 2x)
   and scaled down to the RACE_SCREEN_W x RACE_SCREEN_H window, while the
   HUD is drawn on its own layer at constant size. World-rendering code
   uses WORLD_VIEW_X/W/H/CX/CY (the original CURRENT_VIEWPORT_* scaled by
   the zoom) and WORLD_SCREEN_W/H in place of the original 0x140/0xc8. */
#define RACE_VIEW_ZOOM_HALF_MAX	4	// 2x

extern int RACE_VIEW_ZOOM_HALF;
extern int WORLD_VIEW_X, WORLD_VIEW_W, WORLD_VIEW_H, WORLD_VIEW_CX, WORLD_VIEW_CY;
extern int WORLD_SCREEN_W, WORLD_SCREEN_H;

/* Per-frame timing breakdown of the race loop (race_view.c): race_main.c
   calls race_prof_mark(section) after each section; while the F7 FPS counter
   is on, the averages are printed to the console once a second. */
enum { RACE_PROF_LOGIC, RACE_PROF_TRACK, RACE_PROF_SPRITES, RACE_PROF_SHADOWS, RACE_PROF_OBJECTS,
       RACE_PROF_EFFECTS, RACE_PROF_HUD, RACE_PROF_WAIT, RACE_PROF_COMPOSE, RACE_PROF_PRESENT, RACE_PROF_N };
void race_prof_mark(int section);

/* BACKBUFFER: 0x60-classic-pixel margin on each side of the visible area,
   sized for the widest (max zoom) virtual screen; 0xca classic rows per
   zoom unit. The HUD layer (RACE_HUD_PANEL_BUFFER) uses the same stride but only
   the classic 320x200 area. */
#define RACE_BB_STRIDE_CLASSIC	(0x60*2+320*RACE_VIEW_ZOOM_HALF_MAX/2)
#define RACE_BB_ROWS_CLASSIC	(0xca*RACE_VIEW_ZOOM_HALF_MAX/2)
#define RACE_BB_STRIDE		RS_X(RACE_BB_STRIDE_CLASSIC)
#define RACE_BB_MARGIN		RS_X(0x60)
#define RACE_SCREEN_W		RS_X(320)
#define RACE_SCREEN_H		RS_Y(200)

/* HUD layer pixels with this palette index are transparent when the HUD is
   composited over the world. Index 255 is used by none of the HUD art
   (IBFILES.BPA, GEN-LAM/GEN-FLA -- checked offline), and the HUD code only
   ever writes art pixels or 0. */
#define RACE_HUD_TRANSPARENT	0xff

/* pickups_state entry: 0x20-byte header + native snapshot of the 16x16
   (classic) track area under the pickup. */
#define PICKUP_SNAPSHOT_W	RS_X(16)
#define PICKUP_SNAPSHOT_H	RS_Y(16)
#define PICKUP_STATE_STRIDE	(0x20 + PICKUP_SNAPSHOT_W*PICKUP_SNAPSHOT_H)

/* Nearest-neighbor upscale (each classic pixel a RACE_SCALE_X x _Y block) of
   a w x h classic block into a native destination. transparent0: skip source
   index 0 (sprite blits). */
static inline void race_scale_blit_upscale(unsigned char * dst, int dst_stride, const unsigned char * src, int src_stride, int w, int h, int transparent0){

	int 					x, y;
	unsigned char 			c;
	unsigned char *			d;
	const unsigned char *	s;

	for(y = 0; y < h; y++){

		s = src+y*src_stride;
		d = dst+RS_Y(y)*dst_stride;

		for(x = 0; x < w; x++, d += RACE_SCALE_X){

			c = s[x];
			if(transparent0 && !c) continue;
#if (RACE_SCALE_X == 4)&&(RACE_SCALE_Y == 4)
			/* one 32-bit store per native row of the block */
			*(unsigned int *)(d) = 0x01010101u*c;
			*(unsigned int *)(d+dst_stride) = 0x01010101u*c;
			*(unsigned int *)(d+2*dst_stride) = 0x01010101u*c;
			*(unsigned int *)(d+3*dst_stride) = 0x01010101u*c;
#else
			{
				int 	i, j;

				for(j = 0; j < RACE_SCALE_Y; j++){

					for(i = 0; i < RACE_SCALE_X; i++) d[j*dst_stride+i] = c;
				}
			}
#endif
		}
	}
}

/* Reads the classic pixel (row, col) of a native car-spin sprite frame
   (RS_X(40) x RS_Y(40) per frame) -- top-left sample of its block. */
#define RACE_CAR_SPIN_W		RS_X(40)
#define RACE_CAR_SPIN_H		RS_Y(40)
#define RACE_CAR_SPIN_PIXEL(base, frame_offset, row, col)	(*((unsigned char *)(base)+(frame_offset)+RACE_CAR_SPIN_W*RS_Y(row)+RS_X(col)))

#endif /* __RACE_SCALE_H */
