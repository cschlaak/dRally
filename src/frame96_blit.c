#include "drally.h"
#include "drally_structs_free.h"


// Frame aFrameIdx of a sheet of decoded 96x64 frames (the shop's car pictures
// and its upgrade, repair and continue animations: loose GIFs,
// race_loose_frames_alloc()) onto the menu screen.
void frame96_blit(int dest_x, int dest_y, int aFrameIdx, const __BYTE__ * aFrames){

	const __BYTE__ * 	src;
	int 				y;

	src = aFrames+sizeof(img96x64_t)*aFrameIdx;

	y = -1;
	while(++y < 0x40) memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(dest_x, dest_y+y), src+0x60*y, 0x60);
}
