#include "drally.h"


/*
	Race view zoom.

	The screen layout (CURRENT_VIEWPORT_X/W/H: where the world view starts
	right of the side panel, the TAB panel slide) stays in classic 320x200
	screen units and is what the HUD code uses. The world is rendered onto a
	virtual screen RACE_VIEW_ZOOM_HALF/2 times as large in each direction
	(WORLD_SCREEN_W x WORLD_SCREEN_H classic pixels, at RACE_SCALE_X x _Y native
	detail) with the view rectangle scaled the same way (WORLD_VIEW_*), and
	race_view_compose() scales that down to the RACE_SCREEN_W x RACE_SCREEN_H
	window -- so the same window shows 1x, 1.5x or 2x as much of the track.

	The HUD (side panel / the top-left box that replaces it after TAB, start
	lights, finish flag) is drawn between race_view_hud_panel_begin()/_end()
	into its own layer, RACE_HUD_PANEL_BUFFER, instead of BACKBUFFER -- same
	coordinates as always, so the HUD code is unchanged -- and composited at
	HALF size into the top-left / top-right corner. The world view therefore
	always spans the full screen width (the area below the half-size panel
	shows track); CURRENT_VIEWPORT_X/W now only drive the panel's TAB slide
	animation and the panel-vs-box choice. The frames-per-second counter (F7)
	is drawn into the same layer and shown at half size, top centre.
*/
int RACE_VIEW_ZOOM_HALF = 2;	// 2 = 1x, 3 = 1.5x, 4 = 2x; kept across races
int RACE_VIEW_SHOW_FPS = 0;		// F7; kept across races

int WORLD_VIEW_X = 0;
int WORLD_VIEW_W = 320;
int WORLD_VIEW_H = 200;
int WORLD_VIEW_CX = 160;
int WORLD_VIEW_CY = 100;
int WORLD_SCREEN_W = 320;
int WORLD_SCREEN_H = 200;

__POINTER__ RACE_HUD_PANEL_BUFFER;

static __POINTER__ world_backbuffer;

static int 			fps_frames = 0;
static int 			fps_value = 0;
static __DWORD__ 	fps_window_start = 0;

static Uint64 		prof_last = 0;
static double 		prof_ms[RACE_PROF_N];
static const char *	prof_names[RACE_PROF_N] = {"logic", "track", "sprites", "shadows", "objects", "effects", "hud", "wait", "compose", "present"};


static int zoom_scaled(int classic){ return classic*RACE_VIEW_ZOOM_HALF/2; }

// A zoom level only fits if the full-width view still fits inside the
// track bitmap (the camera clamps the view to the track edges).
static int zoom_allowed(int zoom_half){

	return (320*zoom_half/2 <= TRX_WIDTH)&&(200*zoom_half/2 <= TRX_HEIGHT);
}

// Recomputes the world-view rectangle from the classic layout and the
// current zoom. Call whenever CURRENT_VIEWPORT_* change (each frame).
void race_view_update(void){

	while((RACE_VIEW_ZOOM_HALF > 2)&&!zoom_allowed(RACE_VIEW_ZOOM_HALF)) RACE_VIEW_ZOOM_HALF--;

	WORLD_SCREEN_W = zoom_scaled(320);
	WORLD_SCREEN_H = zoom_scaled(200);
	WORLD_VIEW_X = 0;	// full width -- the side panel is a half-size overlay
	WORLD_VIEW_W = WORLD_SCREEN_W;
	WORLD_VIEW_H = zoom_scaled(CURRENT_VIEWPORT_H);
	WORLD_VIEW_CX = WORLD_VIEW_W/2;
	WORLD_VIEW_CY = WORLD_VIEW_H/2;
}

// F6: next zoom level (1x -> 1.5x -> 2x -> 1x), skipping levels the
// current track is too small for.
void race_view_zoom_cycle(void){

	int 	n;

	n = 0;
	while(++n <= RACE_VIEW_ZOOM_HALF_MAX){

		RACE_VIEW_ZOOM_HALF = (RACE_VIEW_ZOOM_HALF >= RACE_VIEW_ZOOM_HALF_MAX) ? 2 : RACE_VIEW_ZOOM_HALF+1;
		if(zoom_allowed(RACE_VIEW_ZOOM_HALF)) break;
	}

	race_view_update();
}

// Redirects BACKBUFFER to the (cleared) HUD layer for the HUD draw calls,
// and back to the world backbuffer. The panel (and the TAB top-left box,
// whose lap-time digits reach past its 64-pixel strip) stay within screen
// columns 0..HUD_PANEL_LAYER_W (classic), sliding left with the TAB animation.
// The start lights and the finish flag (race_start_lights_countdown.c,
// race_finish_flag_animation.c: 80x60 at classic screen column 0xf0, sliding
// in from the right) are drawn into the same layer's top-right corner,
// HUD_CORNER_X..320 x 0..HUD_CORNER_H. The FPS counter uses the strip
// between the two, HUD_PANEL_LAYER_W..HUD_CORNER_X x 0..HUD_FPS_H, centred
// on HUD_FPS_CX (which lands on the screen's centre column at half size).
#define HUD_PANEL_LAYER_W	0x60
#define HUD_CORNER_X		0xf0
#define HUD_CORNER_H		60
#define HUD_FPS_H			10
#define HUD_FPS_CX			((HUD_PANEL_LAYER_W+HUD_CORNER_X)/2)
void race_view_hud_panel_begin(void){

	int 	row;

	row = -1;
	while(++row < RACE_SCREEN_H) memset(RACE_HUD_PANEL_BUFFER+RACE_BB_STRIDE*row+RACE_BB_MARGIN, RACE_HUD_TRANSPARENT, RS_X(HUD_PANEL_LAYER_W));

	row = -1;
	while(++row < RS_Y(HUD_CORNER_H)) memset(RACE_HUD_PANEL_BUFFER+RACE_BB_STRIDE*row+RACE_BB_MARGIN+RS_X(HUD_CORNER_X), RACE_HUD_TRANSPARENT, RACE_SCREEN_W-RS_X(HUD_CORNER_X));

	if(RACE_VIEW_SHOW_FPS){

		row = -1;
		while(++row < RS_Y(HUD_FPS_H)) memset(RACE_HUD_PANEL_BUFFER+RACE_BB_STRIDE*row+RACE_BB_MARGIN+RS_X(HUD_PANEL_LAYER_W), RACE_HUD_TRANSPARENT, RS_X(HUD_CORNER_X-HUD_PANEL_LAYER_W));
	}

	world_backbuffer = BACKBUFFER;
	BACKBUFFER = RACE_HUD_PANEL_BUFFER;
}

void race_view_hud_panel_end(void){

	BACKBUFFER = world_backbuffer;
}

// F7: frames-per-second counter on/off.
void race_view_fps_toggle(void){

	RACE_VIEW_SHOW_FPS = !RACE_VIEW_SHOW_FPS;
	fps_frames = 0;
	fps_value = 0;
	fps_window_start = (Uint32)SDL_GetTicks();
	memset(prof_ms, 0, sizeof(prof_ms));
	prof_last = 0;
}

// Adds the time since the previous mark to the given section.
void race_prof_mark(int section){

	Uint64 	now;

	if(!RACE_VIEW_SHOW_FPS) return;

	now = SDL_GetPerformanceCounter();
	if(prof_last != 0) prof_ms[section] += (double)(now-prof_last)*1000.0/(double)SDL_GetPerformanceFrequency();
	prof_last = now;
}

// Within the HUD layer block: the last measured rate, e.g. "70 FPS".
void race_view_fps_draw(void){

	char 	text[16];

	if(!RACE_VIEW_SHOW_FPS) return;

	sprintf(text, "%d FPS", fps_value);
	backbuffer_text6x6_native_draw_xy(text, RACE_BB_MARGIN+RS_X(HUD_FPS_CX)-RS_X(6)*(int)strlen(text)/2, RS_Y(2));
}

// Counts presented frames; the rate is updated about once a second.
static void fps_frame_count(void){

	__DWORD__ 	now, elapsed;

	fps_frames++;
	now = (Uint32)SDL_GetTicks();
	elapsed = now-fps_window_start;

	if(elapsed >= 1000){

		int 	n;

		fps_value = (int)((fps_frames*1000+elapsed/2)/elapsed);

		// console: average ms per frame of each race loop section
		printf("%3d FPS, zoom %d/2, ms/frame:", fps_value, RACE_VIEW_ZOOM_HALF);
		n = -1;
		while(++n < RACE_PROF_N) printf(" %s %.1f", prof_names[n], prof_ms[n]/fps_frames);
		printf("\n");
		memset(prof_ms, 0, sizeof(prof_ms));

		fps_frames = 0;
		fps_window_start = now;
	}
}

// First half of building a frame in RACE_VGA13_ACTIVESCREEN: the world's
// virtual screen scaled down (nearest neighbour) to the window. The drug
// effect (race_drug_effect_distortion.c) runs between this and
// race_view_compose_hud(), so it distorts the world but not the HUD.
// Each zoom level has its own loop (this runs over every screen pixel each
// frame): 1.5x keeps 2 of every 3 source pixels (one 16-bit copy per pair),
// 2x every second one (4 output bytes picked from one 64-bit read).
void race_view_compose_world(void){

	int 		x, y;
	__BYTE__ *	src;
	__BYTE__ *	dst;
	__QWORD__ 	px8;

	y = -1;
	while(++y < RACE_SCREEN_H){

		src = BACKBUFFER+RACE_BB_STRIDE*(y*RACE_VIEW_ZOOM_HALF/2)+RACE_BB_MARGIN;
		dst = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*y;

		switch(RACE_VIEW_ZOOM_HALF){
		case 3:
			x = -1;
			while(++x < RACE_SCREEN_W/2){

				((__WORD__ *)dst)[x] = *(__WORD__ *)src;
				src += 3;
			}
			break;
		case 4:
			x = -1;
			while(++x < RACE_SCREEN_W/4){

				px8 = ((__QWORD__ *)src)[x];
				((__DWORD__ *)dst)[x] = (__DWORD__)((px8&0xff)|((px8>>8)&0xff00)|((px8>>16)&0xff0000)|((px8>>24)&0xff000000));
			}
			break;
		default:
			memcpy(dst, src, RACE_SCREEN_W);
			break;
		}
	}
}

// Second half: the side panel / TAB box layer at half size in the top-left corner (every
// second pixel of its full-size layer), the start lights / finish flag corner of that layer at half
// size in the top-right corner, and the FPS counter (when on) at half size, top centre.
void race_view_compose_hud(void){

	int 		x, y;
	__BYTE__ *	src;
	__BYTE__ *	dst;

	y = -1;
	while(++y < RACE_SCREEN_H/2){

		src = RACE_HUD_PANEL_BUFFER+RACE_BB_STRIDE*(2*y)+RACE_BB_MARGIN;
		dst = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*y;

		x = -1;
		while(++x < RS_X(HUD_PANEL_LAYER_W)/2) if(src[2*x] != RACE_HUD_TRANSPARENT) dst[x] = src[2*x];
	}

	y = -1;
	while(++y < RS_Y(HUD_CORNER_H)/2){

		src = RACE_HUD_PANEL_BUFFER+RACE_BB_STRIDE*(2*y)+RACE_BB_MARGIN+RS_X(HUD_CORNER_X);
		dst = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*y+RACE_SCREEN_W-(RACE_SCREEN_W-RS_X(HUD_CORNER_X))/2;

		x = -1;
		while(++x < (RACE_SCREEN_W-RS_X(HUD_CORNER_X))/2) if(src[2*x] != RACE_HUD_TRANSPARENT) dst[x] = src[2*x];
	}

	if(RACE_VIEW_SHOW_FPS){

		fps_frame_count();

		y = -1;
		while(++y < RS_Y(HUD_FPS_H)/2){

			src = RACE_HUD_PANEL_BUFFER+RACE_BB_STRIDE*(2*y)+RACE_BB_MARGIN+RS_X(HUD_PANEL_LAYER_W);
			dst = RACE_VGA13_ACTIVESCREEN+RACE_SCREEN_W*y+RACE_SCREEN_W/2-RS_X(HUD_FPS_CX-HUD_PANEL_LAYER_W)/2;

			x = -1;
			while(++x < RS_X(HUD_CORNER_X-HUD_PANEL_LAYER_W)/2) if(src[2*x] != RACE_HUD_TRANSPARENT) dst[x] = src[2*x];
		}
	}
}
