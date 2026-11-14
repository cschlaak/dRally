#include "drally.h"


// GAME OVER, MY HALL OF FAME POSITON BORDER
void gameover_hall_of_fame_border_draw(int x, int y, int width, int height){

	int 		xi, yi;
	__BYTE__ 	pixel;


	yi = -1;
	while(++yi < 0xc){

		xi = -1;
		while(++xi < 0x18){

			if((pixel = bpk_choo2[0x18*yi+xi]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(xi+x, yi+y)] = pixel;
			if((pixel = bpk_choo2[0x18*(yi+0x18)+xi]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(xi+x+width-24, yi+y)] = pixel;
			if((pixel = bpk_choo2[0x18*(yi+0x3c)+xi]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(xi+x, yi+y+height-12)] = pixel;
			if((pixel = bpk_choo2[0x18*(yi+0x54)+xi]) != 0) VESA101_ACTIVESCREEN_PTR[MENU_XY(xi+x+width-24, yi+y+height-12)] = pixel;
		}
	}

	xi = -1;
	while(++xi < (int)(width-0x30)){

		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+xi+24, y+2)] = 0x16;
		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+xi+24, y+height-3)] = 0x16;
	}

	yi = -1;
	while(++yi < (int)(height-0x30)){

		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+2, y+yi+24)] = 0x16;
		VESA101_ACTIVESCREEN_PTR[MENU_XY(x+width-3, y+yi+24)] = 0x16;
	}
}
