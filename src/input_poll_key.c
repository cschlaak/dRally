#include "drally.h"


// The next key pressed (scan code), 0 if none: what the menus poll. (It also
// merged in the DOS game-port joystick, which was never ported.)
__BYTE__ input_poll_key(void){

	__GET_FRAME_COUNTER();
	return dRally_Keyboard_popLastKey();
}
