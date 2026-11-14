#include "drally.h"

__BYTE__ exit_flag = 0;
__BYTE__ exit_callback_enabled = 0;
void_cb exit_callback_fn = (void_cb)0;
int game_state_a = 0;
int game_state_b = 0;


void system_game_state_set(int state_value_a, int state_value_b){

	exit_flag = 0;

    if(state_value_a != -1){

		game_state_a = state_value_a;
		game_state_b = state_value_b;
    }
}

void system_exit_callback_clear(void){

	exit_callback_enabled = 0;
	exit_callback_fn = 0;
}

static void system_exit_callback_on_exit(void){

	dRally_System_removeExitCallback(system_exit_callback_on_exit);
	system_exit_callback_clear();
}

void system_game_state_set_with_exit_hook(int state_value_a, int state_value_b){

	system_game_state_set(state_value_a, state_value_b);
    dRally_System_addExitCallback(system_exit_callback_on_exit);
}

void system_exit_flag_set(void){

	exit_flag = 1;
}

void system_exit_callback_set(void_cb callback){

	exit_callback_enabled = 0;
	exit_callback_fn = callback;
	exit_callback_enabled = 1;
}
