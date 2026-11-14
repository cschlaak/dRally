#include "drally.h"


// WAIT 1 FRAME
void timing_wait_one_frame(void){

	__DWORD__ 	n;

	n = __GET_FRAME_COUNTER();
	__PRESENTSCREEN__();
	while(n == __GET_FRAME_COUNTER());
}
