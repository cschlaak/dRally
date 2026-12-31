#ifndef __GAMEPAD_H
#define __GAMEPAD_H

#include <SDL3/SDL.h>
#include "types.h"

// What a gamepad does to a car this race tick (race_input_capture.c).
typedef struct gamepad_drive_s {

	__BYTE__ accelerate;
	__BYTE__ brake;
	__BYTE__ steer_left;
	__BYTE__ steer_right;
	__BYTE__ turbo_boost;
	__BYTE__ machine_gun;
	__BYTE__ drop_mine;		// once per press
	__BYTE__ horn;

} gamepad_drive_t;

__BYTE__ gamepad_connected(void);
void gamepad_event(const SDL_Event * e);
void gamepad_poll(void);
__BYTE__ gamepad_race_mode(__BYTE__ racing);
void gamepad_drive(int player, gamepad_drive_t * drive);

#endif // __GAMEPAD_H
