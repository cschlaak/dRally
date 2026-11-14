#include "drally.h"

	// Both callers of this function (race_main.c, race_screen_transition.c)
	// are race-context only, so this clears/presents the race view's own
	// native-resolution buffer (RACE_VGA13_ACTIVESCREEN -- see
	// drally_display.h's RACE_VGA13 comment), not the classic VGA13 one
	// cinem.c/attract-mode/intro still use.


void VGA13_PRESENTCLEARSCREEN(void){

	memset(RACE_VGA13_ACTIVESCREEN, 0, RS2(0xfa00));
	__VGA13_PRESENTSCREEN__();
}
