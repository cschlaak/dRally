#include "drally.h"


// The next character typed, 0 if none. (It also merged in the DOS game-port
// joystick, which was never ported.)
__BYTE__ input_poll_char(void){

	return dRally_Keyboard_popLastChar();
}
