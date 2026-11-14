#include "drally.h"

// Copies a w x h image (its rows one after another) onto the 640-wide menu screen at dst.
void menu_blit(__BYTE__ * dst, const __BYTE__ * src, int w, int h){

	int 	row;

	row = -1;
	while(++row < h){

		memcpy(dst, src, w);
		dst += MENU_W;
		src += w;
	}
}

// The same, with colour 0 transparent.
void menu_blit_transparent(__BYTE__ * dst, const __BYTE__ * src, int w, int h){

	int 	row, col;

	row = -1;
	while(++row < h){

		col = -1;
		while(++col < w) if(src[col] != 0) dst[col] = src[col];

		dst += MENU_W;
		src += w;
	}
}
