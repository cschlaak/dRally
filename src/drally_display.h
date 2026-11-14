#ifndef __DRALLY_DISPLAY_H
#define __DRALLY_DISPLAY_H


#define W_WIDTH 	1280//1024//800//640
#define W_HEIGHT 	960//768//600//480

// RACE_VGA13 is a separate, native-resolution counterpart to VGA13 used
// only by the race view (race_main.c and the race-context-only screens it
// drives: pause dialog, screen transitions, the F1 info screen, the drug
// effect distortion filter). VGA13 itself stays at its original resolution
// unchanged, since it's also used by cinematics/attract-mode/intro
// (cinem.c), which are out of scope for the 2x rendering work.
enum { VGA3, VGA13, VESA101, RACE_VGA13 };


void dRally_Display_init(void);
void dRally_Display_clean(void);

#endif // __DRALLY_DISPLAY
