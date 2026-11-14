#include "drally.h"
#include "drally_keyboard.h"


void input_wait_for_continue(void){

	int 	mWait;
	__BYTE__ 	mScan;

	input_poll_key();
	input_poll_char();

	mScan = 0;
	mWait = -1;
	
	while((mScan != DR_SCAN_ESCAPE)&&(mScan != DR_SCAN_ENTER)&&(mScan != DR_SCAN_KP_ENTER)){

		if(++mWait > 0xa) mScan = input_poll_key();

		frame_tasks_and_multiplayer_poll();
		frame_tasks_and_multiplayer_poll();
		cursor_animate_present(0xa4, 0x141);
	}

	input_poll_key();
	input_poll_char();
}
