#include "drally.h"
#include "drally_display.h"

static __DWORD__ counter1_val;
static __DWORD__ counter4_val;
static __DWORD__ counter6_val;


#pragma pack(1)
typedef struct textbit {
	unsigned char 	ascii;
	unsigned char 	fg:4;
	unsigned char 	bg:3;
} textbit;

unsigned int INT8_FRAME_COUNTER = 0;

unsigned int Ticks = 0;
unsigned int VRetraceTicks = 0;


static struct GX {
	int 			ActiveMode;
	struct {
		SDL_Surface * Surface;
	} VGA13;
	struct {
		SDL_Surface * Surface;
	} RACE_VGA13;
	struct {
		SDL_Surface * Surface;
	} VESA101;
	SDL_Surface * 	Surface;
	SDL_Window * 	Window;
	SDL_Renderer * 	Renderer;
	SDL_Texture * 	Texture;
} GX = {0};


extern void (*exit_callback_fn)(void);

static void __VRETRACE_WAIT_IF_INACTIVE(void);

static void IRQ0_TimerISR(void){

	// exit_flag used to be read here as a DWORD although it is a byte, which also took in
	// exit_callback_enabled (defined next to it): so the wait never ran while a timer callback
	// is installed -- e.g. the whole race (race_input_capture()). Kept that way.
	if((game_state_b != 0)&&(exit_flag == 0)&&(exit_callback_enabled == 0)) __VRETRACE_WAIT_IF_INACTIVE();
	INT8_FRAME_COUNTER++;
	if(exit_callback_enabled == 1) exit_callback_fn();
}

// The DOS timer interrupt fired once per tick no matter how long a frame
// took, and the game catches up from that: e.g. race_input_capture() (the
// race's timer callback) queues one input per tick and race_main.c runs one
// physics step per queued input. So when a frame overran, run the ISR for
// every elapsed tick -- running it only once made the whole race slow down
// whenever a frame took longer than a tick. TIMER_CATCHUP_MAX caps a single
// catch-up (a long stall such as loading shouldn't replay seconds of ticks;
// race_input_capture()'s tick counter also wraps at 15).
#define TIMER_CATCHUP_MAX	8
unsigned int __GET_FRAME_COUNTER(void){

	unsigned int NewTicks, ElapsedTicks;
	unsigned int FrameMs = 1000/game_state_a;// - 1;


	NewTicks = (Uint32)SDL_GetTicks()-Ticks;

	if(NewTicks < (FrameMs-3)) SDL_Delay(1);
	else if(NewTicks >= FrameMs){

		ElapsedTicks = NewTicks/FrameMs;

		if(ElapsedTicks > TIMER_CATCHUP_MAX){

			ElapsedTicks = TIMER_CATCHUP_MAX;
			Ticks = (Uint32)SDL_GetTicks();
		}
		else {

			Ticks += ElapsedTicks*FrameMs;	// keep the sub-tick remainder
		}

		while(ElapsedTicks--) IRQ0_TimerISR();
	}

	IO_Loop();
	
	return INT8_FRAME_COUNTER;
}

// The frame counter as it stands, without __GET_FRAME_COUNTER()'s side
// effects (its 1 ms sleep when no tick is due yet -- meant for wait loops --
// timer catch-up and event polling). For taking a reference value before a
// wait loop, e.g. at the start of a race frame.
unsigned int __PEEK_FRAME_COUNTER(void){

	return INT8_FRAME_COUNTER;
}

void __VRETRACE_WAIT_FOR_START(void){
	
	unsigned int FrameMs = 1000/game_state_a;// - 1;

	VRetraceTicks = (Uint32)SDL_GetTicks();
	VRetraceTicks %= FrameMs;
	
	SDL_Delay(FrameMs - VRetraceTicks);
}

static void __VRETRACE_WAIT_IF_INACTIVE(void){

	unsigned int FrameMs = 1000/game_state_a;//1000/70;

	IO_Loop();

	VRetraceTicks = (Uint32)SDL_GetTicks();
	VRetraceTicks %= FrameMs;
	if(VRetraceTicks > (FrameMs - 3)){
		
		SDL_Delay(FrameMs - VRetraceTicks);
	}
}

void __WAIT_5(void){

	unsigned int tmp = 5;

	tmp *= game_state_a;
	tmp += __GET_FRAME_COUNTER();

	while((__GET_FRAME_COUNTER() < tmp) && !dRally_Keyboard_popLastKey());
}






// The 8-bit screen surface is converted (palette lookup, SDL's blitter)
// straight into one streaming texture, locked as a 32-bit surface, which is
// kept until the screen size changes (menu 320x200/640x480 vs. the race
// view) -- instead of creating and destroying a texture every frame, which
// cost several ms at the race view's 1600x1200.
static int 			present_texture_w, present_texture_h;
static SDL_ScaleMode 	present_scale_mode;

// DISPLAY.INI (display_config_read()): the texture's scale mode in the race
// view and on every other screen (menus, cinematics), and whether to scale by
// whole multiples only
static SDL_ScaleMode 	display_scale_race;
static SDL_ScaleMode 	display_scale_menu;
static __BYTE__ 		display_integer_scale;
static __BYTE__ 		display_fullscreen;		// at the start; Alt+Enter toggles it

// The current mode's picture size (logical_size_set()) and the presentation
// last given to SDL for it.
static int 								logical_w, logical_h;
static int 								presented_w, presented_h;
static SDL_RendererLogicalPresentation 	presented_mode = SDL_LOGICAL_PRESENTATION_DISABLED;

// Letterbox: the picture scaled to fill the window, keeping its aspect ratio.
// With INTEGER_SCALE=1, whole multiples only -- unless the picture is bigger
// than the window (the race view at RACE_SCALE_X x _Y): SDL wouldn't shrink it then
// but cut it off, so it is letterboxed (shrunk) instead. Checked every frame,
// as that depends on the window's size.
static void logical_presentation_update(void){

	SDL_RendererLogicalPresentation 	mode;
	int 								out_w, out_h;

	mode = SDL_LOGICAL_PRESENTATION_LETTERBOX;

	if(display_integer_scale&&SDL_GetRenderOutputSize(GX.Renderer, &out_w, &out_h)){

		if((out_w >= logical_w)&&(out_h >= logical_h)) mode = SDL_LOGICAL_PRESENTATION_INTEGER_SCALE;
	}

	if((mode != presented_mode)||(logical_w != presented_w)||(logical_h != presented_h)){

		SDL_SetRenderLogicalPresentation(GX.Renderer, logical_w, logical_h, mode);
		presented_mode = mode;
		presented_w = logical_w;
		presented_h = logical_h;
	}
}

// A logical presentation (rather than a fixed SDL_SetWindowSize) lets the
// renderer scale the picture to whatever size the window actually is --
// including after the user resizes or maximizes it -- keeping its aspect ratio
// (black bars as needed) instead of stretching it.
static void logical_size_set(int w, int h){

	logical_w = w;
	logical_h = h;
	logical_presentation_update();
}

void __PRESENTSCREEN__(void){

	SDL_Surface * 	locked;
	SDL_ScaleMode 	scale_mode;

	if(GX.ActiveMode){

		scale_mode = (GX.ActiveMode == RACE_VGA13) ? display_scale_race : display_scale_menu;

		if(!GX.Texture||(present_texture_w != GX.Surface->w)||(present_texture_h != GX.Surface->h)){

			if(GX.Texture) SDL_DestroyTexture(GX.Texture);
			GX.Texture = SDL_CreateTexture(GX.Renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, GX.Surface->w, GX.Surface->h);
			SDL_SetTextureBlendMode(GX.Texture, SDL_BLENDMODE_NONE);
			present_texture_w = GX.Surface->w;
			present_texture_h = GX.Surface->h;
			present_scale_mode = SDL_SCALEMODE_INVALID;
		}

		if(scale_mode != present_scale_mode){

			// (an SDL3 or renderer without pixel-art scaling: nearest-neighbour)
			if(!SDL_SetTextureScaleMode(GX.Texture, scale_mode)) SDL_SetTextureScaleMode(GX.Texture, SDL_SCALEMODE_NEAREST);
			present_scale_mode = scale_mode;
		}

		if(SDL_LockTextureToSurface(GX.Texture, NULL, &locked)){

			SDL_BlitSurface(GX.Surface, NULL, locked, NULL);
			SDL_UnlockTexture(GX.Texture);
		}

		logical_presentation_update();
		SDL_RenderClear(GX.Renderer);		// the letterbox bars
		SDL_RenderTexture(GX.Renderer, GX.Texture, NULL, NULL);
		SDL_RenderPresent(GX.Renderer);
	}
}

void __VGA13_PRESENTSCREEN__(void){

    __PRESENTSCREEN__();
}

void __DISPLAY_SET_PALETTE_COLOR(int blue, int green, int red, int palette_index){

    SDL_Color col;

	col.r = (red<<2)|(red>>4);
	col.g = (green<<2)|(green>>4);
	col.b = (blue<<2)|(blue>>4);
	col.a = 0xff;

	if(GX.ActiveMode) SDL_SetPaletteColors(SDL_GetSurfacePalette(GX.Surface), &col, palette_index, 1);
}

void DISPLAY_CLEAR_PALETTE(void){

	int 	n;

	n = -1;
	while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);
}

// An 8-bit surface over one of the screen buffers, with its own palette
// (__DISPLAY_SET_PALETTE_COLOR() sets the current mode's).
static SDL_Surface * screen_surface_create(__BYTE__ * pixels, int w, int h, int pitch){

	SDL_Surface * 	surface;

	surface = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_INDEX8, pixels, pitch);
	if(surface&&!SDL_GetSurfacePalette(surface)) SDL_CreateSurfacePalette(surface);

	return surface;
}

void dRally_Display_init(void){

	SDL_HideCursor();
	display_config_read(&display_scale_race, &display_scale_menu, &display_integer_scale, &display_fullscreen);
	SDL_DisableScreenSaver();

	// the 320x200 picture (at scale) inside its 320x240 buffer, 20 rows down
	if(!GX.VGA13.Surface) GX.VGA13.Surface = screen_surface_create(VGA13_ACTIVESCREEN_2+20*320, 320, 200, 320);
	if(!GX.RACE_VGA13.Surface) GX.RACE_VGA13.Surface = screen_surface_create(RACE_VGA13_ACTIVESCREEN_2+RS_Y(20)*RS_X(320), RS_X(320), RS_Y(200), RS_X(320));

	if(!GX.VESA101.Surface) GX.VESA101.Surface = screen_surface_create(VESA101_ACTIVESCREEN, 640, 480, 640);

	if(!GX.Window){

		int			win_w = W_WIDTH, win_h = W_HEIGHT;
		SDL_Rect	usable;

		// Shrink the default size (keeping its aspect ratio) if it doesn't fit
		// the desktop's usable area -- e.g. 1280x960 on a DPI-scaled laptop
		// display would otherwise open partly off-screen. A small margin is
		// left for the window's title bar/borders.
		if(SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &usable)){

			if(win_h > usable.h-48){ win_w = win_w*(usable.h-48)/win_h; win_h = usable.h-48; }
			if(win_w > usable.w-16){ win_h = win_h*(usable.w-16)/win_w; win_w = usable.w-16; }
		}

		GX.Window = SDL_CreateWindow(
			"dRally / Open Source Engine / Death Rally [1996]",	// window title (centred by default)
			win_w,                  							// width, in pixels
			win_h,												// height, in pixels
			SDL_WINDOW_HIDDEN|SDL_WINDOW_RESIZABLE|(display_fullscreen ? SDL_WINDOW_FULLSCREEN : 0)				// flags - see below
		);
	}

	if(!GX.Renderer){

		GX.Renderer = SDL_CreateRenderer(GX.Window, NULL);
	}
}

// Alt+Enter (IO_Loop()): fullscreen -- the desktop's resolution, the picture
// scaled into it as into the window -- or back to the window, which keeps its
// size. Remembered in DISPLAY.INI for the next start.
void dRally_Display_toggleFullscreen(void){

	__BYTE__ 	fullscreen;

	if(!GX.Window) return;

	fullscreen = !(SDL_GetWindowFlags(GX.Window)&SDL_WINDOW_FULLSCREEN);

	if(SDL_SetWindowFullscreen(GX.Window, fullscreen)) display_config_fullscreen_save(fullscreen);
	else printf("[dRally.DISPLAY] Can't switch to %s: %s\n", fullscreen ? "fullscreen" : "a window", SDL_GetError());
}

void dRally_Display_clean(void){

	if(GX.VGA13.Surface) SDL_DestroySurface(GX.VGA13.Surface);
	if(GX.RACE_VGA13.Surface) SDL_DestroySurface(GX.RACE_VGA13.Surface);
	if(GX.VESA101.Surface) SDL_DestroySurface(GX.VESA101.Surface);
	if(GX.Texture) SDL_DestroyTexture(GX.Texture);
	if(GX.Renderer) SDL_DestroyRenderer(GX.Renderer);
	if(GX.Window) SDL_DestroyWindow(GX.Window);
}

void __VGA3_SETMODE(void){

	GX.ActiveMode = VGA3;
}

// Switches to one of the two 8-bit 320x200-style modes, scale_x x scale_y times the
// original size: the classic VGA13 (cinematics) or the race's RACE_VGA13.
//
// Aspect correction: VGA mode 13h's 320x200 filled a 4:3 monitor, so its
// pixels were 1.2 times taller than wide, and the game's art is drawn for
// that (stored, it is 1.2 times too flat: square pixels make cars short and
// chunky pointing up, thin and long pointing sideways). The picture is
// presented as 4:3 -- logical size 320x240 (times scale_x) for the 320x200
// texture (times scale_x x scale_y), which the renderer stretches to it -- as
// on the original screen. The race view is drawn at 5 x 6 (race_scale.h),
// already 4:3, so only the cinematics (1 x 1) are stretched.
static void vga13_mode_set(int mode, int scale_x, int scale_y, __BYTE__ * screen2, __BYTE__ ** active_screen, SDL_Surface * surface){

	if(GX.ActiveMode != mode){

		logical_size_set(scale_x*320, scale_x*240);

		*active_screen = screen2+scale_y*20*scale_x*320;
		GX.Surface = surface;
		if(SDL_GetWindowFlags(GX.Window)&SDL_WINDOW_HIDDEN) SDL_ShowWindow(GX.Window);
		GX.ActiveMode = mode;
	}
}

void __VGA13_SETMODE(void){

	vga13_mode_set(VGA13, 1, 1, VGA13_ACTIVESCREEN_2, &VGA13_ACTIVESCREEN, GX.VGA13.Surface);
}

// Race-only native-resolution counterpart to __VGA13_SETMODE() -- see the
// RACE_VGA13 comment in drally_display.h. race_main.c calls this instead of
// __VGA13_SETMODE() to enter the race view; __VGA13_PRESENTSCREEN__() and
// __DISPLAY_SET_PALETTE_COLOR() stay shared (they only ever look at
// GX.Surface/GX.ActiveMode generically, with no size assumptions of their
// own) so no separate present/palette functions are needed here.
void __RACE_VGA13_SETMODE(void){

	vga13_mode_set(RACE_VGA13, RACE_SCALE_X, RACE_SCALE_Y, RACE_VGA13_ACTIVESCREEN_2, &RACE_VGA13_ACTIVESCREEN, GX.RACE_VGA13.Surface);
}

void __VESA101_SETMODE(void){

	if(GX.ActiveMode != VESA101){

		logical_size_set(640, 480);	// (640x480 had square pixels on a 4:3 monitor)

		GX.Surface = GX.VESA101.Surface;
		if(SDL_GetWindowFlags(GX.Window)&SDL_WINDOW_HIDDEN) SDL_ShowWindow(GX.Window);
		GX.ActiveMode = VESA101;
	}
}

void DISPLAY_GET_PALETTE(unsigned char * dst){

	int n;

	n = -1;
	while(++n < 0x100) __DISPLAY_GET_PALETTE_COLOR(dst+3*n, (unsigned char)n);
}

void __DISPLAY_GET_PALETTE_COLOR(unsigned char * dst, unsigned char n){

	if(GX.ActiveMode){

		SDL_Color * 	colors = SDL_GetSurfacePalette(GX.Surface)->colors;

		dst[0] = colors[n].r >> 2;
		dst[1] = colors[n].g >> 2;
		dst[2] = colors[n].b >> 2;
	}
}

void switch_b(__POINTER__ b1, __POINTER__ b2){

	__BYTE__ 	b_tmp;

	b_tmp = b1[0];
	b1[0] = b2[0];
	b2[0] = b_tmp;
}



// The timer counters 1..6 the game counts ticks with (5 is the race's input frame).
static __DWORD__ * counter_ptr(int counter_id){

	static __DWORD__ * const counters[7] = { 0, &counter1_val, &counter2_val, &counter3_val, &counter4_val, &race_input_frame, &counter6_val };

	return ((counter_id >= 1)&&(counter_id <= 6)) ? counters[counter_id] : (__DWORD__ *)0;
}

void incCounter(int counter_id){ __DWORD__ * c = counter_ptr(counter_id); if(c) (*c)++; }
void decCounter(int counter_id){ __DWORD__ * c = counter_ptr(counter_id); if(c) (*c)--; }
__DWORD__ getCounter(int counter_id){ __DWORD__ * c = counter_ptr(counter_id); return c ? *c : 0; }
void resetCounter(int counter_id){ __DWORD__ * c = counter_ptr(counter_id); if(c) *c = 0; }
void setCounter(int counter_id, __DWORD__ val){ __DWORD__ * c = counter_ptr(counter_id); if(c) *c = val; }
