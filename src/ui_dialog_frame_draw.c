#include "drally.h"



typedef struct view_s {
	__POINTER__ 	data;
	int 	w;
	int 	h;
} view_t;

static void createView(__POINTER__ p, int w, int h, view_t * v){

	v->data = p;
	v->w = w;
	v->h = h;
}

static void cmncpy(view_t * sv, int x, int y, __POINTER__ src){

	int 		i, j;
	int 		w, h;
	__BYTE__ 	px;

	if((h = sv->h-y) > 0x14) h = 0x14;
	if((w = sv->w-x) > 0x20) w = 0x20;

	j = -1;
	while(++j < h){

		i = -1;
		while(++i < w){

			if((px = src[0x20*j+i]) != 0) sv->data[sv->w*(y+j)+(x+i)] = px;
		}
	}
}


// frame borders
void ui_dialog_frame_draw(__DWORD__ x, __DWORD__ y, __DWORD__ dx, __DWORD__ dy, __DWORD__ active){

	int 	i, n;
	__BYTE__ 	col;
	__POINTER__ 	D0;
	view_t 	screen_view;


	createView(VESA101_ACTIVESCREEN_PTR, MENU_W, 0x1e0, &screen_view);

	n = dy-8;
	i = -1;
	while(++i < n) memset(VESA101_ACTIVESCREEN_PTR+MENU_XY(x+2, y+i+2), 0xc4, dx-6);

	if(active){

		col = 7;
		D0 = bpk_corn3a;
	}
	else {

		col = 4;
		D0 = bpk_corn3b;
	}

	cmncpy(&screen_view, x,         y,         D0);			// TOPLEFT
	cmncpy(&screen_view, x+dx-0x20, y,         D0+MENU_W);	// TOPRIGHT
	cmncpy(&screen_view, x,         y+dy-0x14, D0+0x500);	// BOTTOMLEFT
	cmncpy(&screen_view, x+dx-0x20, y+dy-0x14, D0+0x780);	// BOTTOMRIGHT

	// HORIZONTAL LINES
	n = dx-0x40;
	i = -1;
	while(++i < n){

		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+i+32, y+1)] = col;
		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+i+32, y+dy-7)] = col;
	}

	// VERTICAL LINES
	n = dy-0x28;
	i = -1;
	while(++i < n){
		
		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+1, y+i+20)] = col;
		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+dx-5, y+i+20)] = col;
	}
}
