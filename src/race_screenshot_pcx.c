#include "drally.h"
#include "pcx.h"

#pragma pack(1)
typedef struct rgb666_s {
	__BYTE__ 	r;
	__BYTE__ 	g;
	__BYTE__ 	b;
} rgb666_t;


	// Race-context only (F12 screenshot only works mid-race), so this reads
	// from the race view's own native buffer -- see drally_display.h's
	// RACE_VGA13 comment. Captured at full native resolution (RS_X(320)xRS_Y(200)).


void PCX_GET_PALETTE_COLOR(rgb888_t * dst, unsigned char n){

	rgb666_t col;

    __DISPLAY_GET_PALETTE_COLOR((__POINTER__)&col, n);

    dst->r = (col.r>>4)|(col.r<<2);
    dst->g = (col.g>>4)|(col.g<<2);
    dst->b = (col.b>>4)|(col.b<<2);
}


// take race screenshot
void race_screenshot_pcx(void){

	pcx_screenshot_save(RACE_VGA13_ACTIVESCREEN, RACE_SCREEN_W, RACE_SCREEN_H);
}
