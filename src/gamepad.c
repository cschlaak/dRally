#include "drally.h"
#include "drally_keyboard.h"
#include "gamepad.h"

/*
	Gamepads (SDL3's: any XInput/DirectInput/PlayStation/Switch pad, by position
	-- "south" is Xbox A / PlayStation Cross). Connected at any time; the first
	four are used, each keeps its slot until unplugged.

	In a race (gamepad_race_mode(1), race_main.c) a pad drives the car,
	read every tick by race_input_capture() through gamepad_drive():

		A / right trigger      accelerate        B / left trigger   brake / reverse
		d-pad, left stick      steer             X                  machine gun
		Y                      drop mine         right shoulder     turbo boost
		left shoulder          horn
		Start                  Esc (the abort question)
		Back                   F6 (zoom)

	the second slot's pad driving the host's second player when there is one.
	Everywhere else -- menus, and the dialogs over the race (race_pause_dialog_*
	switch the mode off) -- a pad presses keys, as the keyboard would:

		d-pad, left stick      cursor keys (repeating while held)
		A, Start               Enter             B, Back            Esc
		Y                      Y (yes)           X                  N (no)
*/

#define GAMEPADS_MAX		4
#define STICK_PRESS			14000	// left stick (-32768..32767): a direction counts beyond this ...
#define STICK_RELEASE		10000	// ... and until back inside this
#define TRIGGER_PRESS		8000	// triggers: 0..32767
#define REPEAT_DELAY_MS		400		// menu cursor keys: first repeat ...
#define REPEAT_RATE_MS		80		// ... and the next ones

// A pad's inputs that can press a key: its buttons, then the stick's directions
enum { STICK_LEFT = SDL_GAMEPAD_BUTTON_COUNT, STICK_RIGHT, STICK_UP, STICK_DOWN, PAD_INPUTS };

typedef struct gamepad_slot_s {

	SDL_Gamepad * 	pad;
	SDL_JoystickID 	id;
	__BYTE__ 		key[PAD_INPUTS];	// the key each input holds down (0: none)
	__BYTE__ 		stick[4];			// STICK_LEFT.. pushed (with hysteresis)
	__BYTE__ 		mine_before;		// the drop-mine button, last race tick
	int 			repeat_input;		// a held cursor key to repeat, or -1
	Uint32 			repeat_at;

} gamepad_slot_t;

static gamepad_slot_t 	slots[GAMEPADS_MAX];
static __BYTE__ 		racing;


static __BYTE__ menu_key(int input){

	switch(input){
	case SDL_GAMEPAD_BUTTON_DPAD_UP:
	case STICK_UP:						return DR_SCAN_UP;
	case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
	case STICK_DOWN:					return DR_SCAN_DOWN;
	case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
	case STICK_LEFT:					return DR_SCAN_LEFT;
	case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
	case STICK_RIGHT:					return DR_SCAN_RIGHT;
	case SDL_GAMEPAD_BUTTON_SOUTH:
	case SDL_GAMEPAD_BUTTON_START:		return DR_SCAN_ENTER;
	case SDL_GAMEPAD_BUTTON_EAST:
	case SDL_GAMEPAD_BUTTON_BACK:		return DR_SCAN_ESCAPE;
	case SDL_GAMEPAD_BUTTON_NORTH:		return DR_SCAN_Y;
	case SDL_GAMEPAD_BUTTON_WEST:		return DR_SCAN_N;
	default:							return 0;
	}
}

// in a race the driving inputs press no keys (gamepad_drive() reads them)
static __BYTE__ race_key(int input){

	switch(input){
	case SDL_GAMEPAD_BUTTON_START:		return DR_SCAN_ESCAPE;
	case SDL_GAMEPAD_BUTTON_BACK:		return DR_SCAN_F6;
	default:							return 0;
	}
}

static __BYTE__ is_cursor_key(__BYTE__ key){

	return (key == DR_SCAN_UP)||(key == DR_SCAN_DOWN)||(key == DR_SCAN_LEFT)||(key == DR_SCAN_RIGHT);
}

static void input_press(gamepad_slot_t * s, int input){

	__BYTE__ 	key;

	if(s->key[input]) return;

	key = racing ? race_key(input) : menu_key(input);
	if(!key) return;

	s->key[input] = key;
	dRally_Keyboard_padMake(key);

	if(!racing&&is_cursor_key(key)){

		s->repeat_input = input;
		s->repeat_at = (Uint32)SDL_GetTicks()+REPEAT_DELAY_MS;
	}
}

static void input_release(gamepad_slot_t * s, int input){

	if(s->key[input]){

		dRally_Keyboard_padBreak(s->key[input]);
		s->key[input] = 0;
	}

	if(s->repeat_input == input) s->repeat_input = -1;
}

static void inputs_release_all(gamepad_slot_t * s){

	int 	n;

	n = -1;
	while(++n < PAD_INPUTS) input_release(s, n);
}

static gamepad_slot_t * slot_of(SDL_JoystickID id){

	int 	n;

	n = -1;
	while(++n < GAMEPADS_MAX) if(slots[n].pad&&(slots[n].id == id)) return &slots[n];

	return (gamepad_slot_t *)0;
}

// one direction of the left stick, from its axis value
static void stick_update(gamepad_slot_t * s, int dir, int pushed_by){

	if(!s->stick[dir-STICK_LEFT]&&(pushed_by > STICK_PRESS)){

		s->stick[dir-STICK_LEFT] = 1;
		input_press(s, dir);
	}
	else if(s->stick[dir-STICK_LEFT]&&(pushed_by < STICK_RELEASE)){

		s->stick[dir-STICK_LEFT] = 0;
		input_release(s, dir);
	}
}

// From IO_Loop(): SDL's gamepad events.
void gamepad_event(const SDL_Event * e){

	gamepad_slot_t * 	s;
	int 				n;

	switch(e->type){
	case SDL_EVENT_GAMEPAD_ADDED:
		if(slot_of(e->gdevice.which)) break;

		n = -1;
		while(++n < GAMEPADS_MAX){

			if(slots[n].pad) continue;

			memset(&slots[n], 0, sizeof(slots[n]));
			slots[n].repeat_input = -1;

			if((slots[n].pad = SDL_OpenGamepad(e->gdevice.which)) != NULL){

				slots[n].id = e->gdevice.which;
				printf("[dRally.GAMEPAD] Gamepad %d connected: %s\n", n+1, SDL_GetGamepadName(slots[n].pad));
			}
			else {

				printf("[dRally.GAMEPAD] Can't open a gamepad: %s\n", SDL_GetError());
			}
			break;
		}
		break;

	case SDL_EVENT_GAMEPAD_REMOVED:
		if((s = slot_of(e->gdevice.which)) != (gamepad_slot_t *)0){

			inputs_release_all(s);
			SDL_CloseGamepad(s->pad);
			s->pad = NULL;
			printf("[dRally.GAMEPAD] Gamepad %d disconnected.\n", (int)(s-slots)+1);
		}
		break;

	case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
		if(((s = slot_of(e->gbutton.which)) != (gamepad_slot_t *)0)&&(e->gbutton.button < SDL_GAMEPAD_BUTTON_COUNT)) input_press(s, e->gbutton.button);
		break;

	case SDL_EVENT_GAMEPAD_BUTTON_UP:
		if(((s = slot_of(e->gbutton.which)) != (gamepad_slot_t *)0)&&(e->gbutton.button < SDL_GAMEPAD_BUTTON_COUNT)) input_release(s, e->gbutton.button);
		break;

	case SDL_EVENT_GAMEPAD_AXIS_MOTION:
		if((s = slot_of(e->gaxis.which)) == (gamepad_slot_t *)0) break;

		if(e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX){

			stick_update(s, STICK_LEFT, -e->gaxis.value);
			stick_update(s, STICK_RIGHT, e->gaxis.value);
		}
		else if(e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY){

			stick_update(s, STICK_UP, -e->gaxis.value);
			stick_update(s, STICK_DOWN, e->gaxis.value);
		}
		break;

	default:
		break;
	}
}

// From IO_Loop(), after the events: repeats a held cursor key (menus).
void gamepad_poll(void){

	gamepad_slot_t * 	s;
	__BYTE__ 			key;
	Uint32 				now;
	int 				n;

	now = (Uint32)SDL_GetTicks();

	n = -1;
	while(++n < GAMEPADS_MAX){

		s = &slots[n];
		if(!s->pad||(s->repeat_input < 0)||((int)(now-s->repeat_at) < 0)) continue;

		key = s->key[s->repeat_input];
		dRally_Keyboard_padBreak(key);
		dRally_Keyboard_padMake(key);
		s->repeat_at = now+REPEAT_RATE_MS;
	}
}

// 1: the pads drive the car (race_main.c, while the race runs), 0: they press
// keys. Lets go of every key the pads hold (a button held across the switch
// does nothing until pressed again). Returns the mode before.
__BYTE__ gamepad_race_mode(__BYTE__ race){

	__BYTE__ 	before;
	int 		n;

	before = racing;

	if(race != racing){

		n = -1;
		while(++n < GAMEPADS_MAX) if(slots[n].pad) inputs_release_all(&slots[n]);
		racing = race;
	}

	return before;
}

// What the pads of a local player (0: player 1, 1: the host's second player)
// do this race tick: the second slot's pad is the second player's while there
// is one, every other pad player 1's.
void gamepad_drive(int player, gamepad_drive_t * drive){

	gamepad_slot_t * 	s;
	SDL_Gamepad * 		p;
	__BYTE__ 			mine;
	int 				n, owner;

	memset(drive, 0, sizeof(*drive));

	n = -1;
	while(++n < GAMEPADS_MAX){

		s = &slots[n];
		if((p = s->pad) == NULL) continue;

		owner = ((n == 1)&&(EXTRA_LOCAL_PLAYER_CAR_IDX[0] >= 0)) ? 1 : 0;
		if(owner != player) continue;

		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_SOUTH)||(SDL_GetGamepadAxis(p, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > TRIGGER_PRESS)) drive->accelerate = 1;
		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_EAST)||(SDL_GetGamepadAxis(p, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > TRIGGER_PRESS)) drive->brake = 1;
		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_DPAD_LEFT)||s->stick[STICK_LEFT-STICK_LEFT]) drive->steer_left = 1;
		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_DPAD_RIGHT)||s->stick[STICK_RIGHT-STICK_LEFT]) drive->steer_right = 1;
		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) drive->turbo_boost = 1;
		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_WEST)) drive->machine_gun = 1;
		if(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)) drive->horn = 1;

		mine = SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_NORTH);
		if(mine&&!s->mine_before) drive->drop_mine = 1;
		s->mine_before = mine;
	}
}

__BYTE__ gamepad_connected(void){

	int 	n;

	n = -1;
	while(++n < GAMEPADS_MAX) if(slots[n].pad) return 1;

	return 0;
}
