#include "drally.h"
#include "drally_keyboard.h"
#include "drally_structs_free.h"
#include "gamepad.h"

#define CTRL_NULL			0x00
#define CTRL_ACCELERATE		0x01
#define CTRL_BRAKE			0x02
#define CTRL_STEER_LEFT		0x04
#define CTRL_STEER_RIGHT	0x08
#define CTRL_TURBO_BOOST	0x10
#define CTRL_MACHINE_GUN	0x20
#define CTRL_DROP_MINE		0x40
#define CTRL_HORN			0x42


/*
	Extra players sharing this keyboard (player 2: the host's second player in
	a network race, race_prepare_to_race.c; 3 and 4 aren't used at the
	moment): local players 2/3/4 each get their own
	fixed key cluster, deliberately separate from the single, user-remappable
	kb_control used above for player 1 (no remap UI exists for these extra
	players yet, and keeping them fixed guarantees none of them ever collides
	with whatever player 1 has configured, or with each other). Players 3 and
	4 (TFGH/IJKL) mirror WASD's own shape one and two rows over, so all three
	schemes are easy to find by feel; each gets its own small, unclaimed
	cluster of extra keys for turbo/gun/mine/horn.
*/
typedef struct extra_player_scheme_s {

	__BYTE__ accelerate;
	__BYTE__ brake;
	__BYTE__ steer_left;
	__BYTE__ steer_right;
	__BYTE__ turbo_boost;
	__BYTE__ machine_gun;
	__BYTE__ drop_mine;
	__BYTE__ horn;

} extra_player_scheme_t;

// Indexed by local player number minus 2 (EXTRA_LOCAL_PLAYER_CAR_IDX[0] is
// player 2, [1] is player 3, [2] is player 4).
static const extra_player_scheme_t extra_player_schemes[3] = {
	{ DR_SCAN_W, DR_SCAN_S, DR_SCAN_A, DR_SCAN_D, DR_SCAN_RSHIFT, DR_SCAN_RCTRL, DR_SCAN_RALT, DR_SCAN_ENTER },	// player 2: WASD
	{ DR_SCAN_T, DR_SCAN_G, DR_SCAN_F, DR_SCAN_H, DR_SCAN_5, DR_SCAN_6, DR_SCAN_V, DR_SCAN_B },					// player 3: TFGH
	{ DR_SCAN_I, DR_SCAN_K, DR_SCAN_J, DR_SCAN_L, DR_SCAN_8, DR_SCAN_9, DR_SCAN_M, DR_SCAN_COMMA },				// player 4: IJKL
};

// A gamepad's part of a car's controls (gamepad.c), merged as the keys'
static __DWORD__ gamepad_flags(const gamepad_drive_t * pad){

	__DWORD__ aFlags;

	aFlags = CTRL_NULL;
	if(pad->accelerate) aFlags |= CTRL_ACCELERATE;
	if(pad->brake) aFlags |= CTRL_BRAKE;
	if(pad->steer_left) aFlags |= CTRL_STEER_LEFT;
	if(pad->steer_right) aFlags |= CTRL_STEER_RIGHT;
	if(pad->turbo_boost) aFlags |= CTRL_TURBO_BOOST;
	if(pad->machine_gun) aFlags |= CTRL_MACHINE_GUN;
	if(pad->drop_mine) aFlags |= CTRL_DROP_MINE;

	return aFlags;
}

static void race_input_capture_extra_player(car_state_t * car_state_list, int car_index, const extra_player_scheme_t * scheme, int player){

	__DWORD__ 			aFlags;
	gamepad_drive_t 	pad;

	aFlags = CTRL_NULL;

	if(kmap[scheme->accelerate]) aFlags |= CTRL_ACCELERATE;
	if(kmap[scheme->brake]) aFlags |= CTRL_BRAKE;
	if(kmap[scheme->steer_left]) aFlags |= CTRL_STEER_LEFT;
	if(kmap[scheme->steer_right]) aFlags |= CTRL_STEER_RIGHT;
	if(kmap[scheme->turbo_boost]) aFlags |= CTRL_TURBO_BOOST;
	if(kmap[scheme->machine_gun]) aFlags |= CTRL_MACHINE_GUN;
	if(kmap[scheme->drop_mine]){

		aFlags |= CTRL_DROP_MINE;
		kmap[scheme->drop_mine] = 0;
	}

	gamepad_drive(player, &pad);
	aFlags |= gamepad_flags(&pad);

	if((aFlags&CTRL_BRAKE)&&(aFlags&CTRL_DROP_MINE)) aFlags &= ~CTRL_BRAKE;
	if(kmap[scheme->horn]||pad.horn) aFlags |= CTRL_HORN;

	if(aFlags&CTRL_TURBO_BOOST) aFlags |= CTRL_ACCELERATE;

	car_state_list[car_index].ActionFlags[car_state_list[car_index].ActionFlags_i++] = aFlags;
	car_state_list[car_index].ActionFlags_i &= 0xf;
}

void race_input_capture(void){

	__DWORD__ 			aFlags;
	car_state_t *		car_state_list;
	gamepad_drive_t 	pad;

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE != 0)&&(CONNECTION_TYPE == 2)) multiplayer_net_broadcast_state(1, mp_net_session_id);
#endif // DR_MULTIPLAYER

	aFlags = CTRL_NULL;
	if(race_input_send_active == 0){

		car_state_list = racers;
		
		if((kb_control.accelerate == DR_SCAN_UP)&&kmap[DR_SCAN_KP_8]) aFlags |= CTRL_ACCELERATE;		// UP
		if((kb_control.brake == DR_SCAN_DOWN)&&kmap[DR_SCAN_KP_2]) aFlags |= CTRL_BRAKE;				// DOWN
		if((kb_control.steer_left == DR_SCAN_LEFT)&&kmap[DR_SCAN_KP_4]) aFlags |= CTRL_STEER_LEFT;		// LEFT
		if((kb_control.steer_right == DR_SCAN_RIGHT)&&kmap[DR_SCAN_KP_6]) aFlags |= CTRL_STEER_RIGHT;	// RIGHT
		
		if(kmap[kb_control.accelerate]||kmap[DR_SCAN_UP]||kmap[DR_SCAN_KP_8]) aFlags |= CTRL_ACCELERATE;
		if(kmap[kb_control.brake]||kmap[DR_SCAN_DOWN]||kmap[DR_SCAN_KP_2]) aFlags |= CTRL_BRAKE;
		if(kmap[kb_control.steer_left]) aFlags |= CTRL_STEER_LEFT;
		if(kmap[kb_control.steer_right]) aFlags |= CTRL_STEER_RIGHT;
		if(kmap[kb_control.turbo_boost]) aFlags |= CTRL_TURBO_BOOST;		// TURBO BOOST
		if(kmap[kb_control.machine_gun]) aFlags |= CTRL_MACHINE_GUN;		// MACHINE GUN
		if(kmap[kb_control.drop_mine]){

			aFlags |= CTRL_DROP_MINE;										// DROP MINE
			kmap[kb_control.drop_mine] = 0;
		}

		gamepad_drive(0, &pad);
		aFlags |= gamepad_flags(&pad);

		if((aFlags&CTRL_BRAKE)&&(aFlags&CTRL_DROP_MINE)) aFlags &= ~CTRL_BRAKE;
		if(kmap[kb_control.horn]||pad.horn) aFlags |= CTRL_HORN;			// HORN
		

		if(aFlags&CTRL_TURBO_BOOST) aFlags |= CTRL_ACCELERATE;
		car_state_list[MY_CAR_IDX].ActionFlags[car_state_list[MY_CAR_IDX].ActionFlags_i++] = aFlags;
		car_state_list[MY_CAR_IDX].ActionFlags_i &= 0xf;

		{
			int n = -1;
			while(++n < 3) if(EXTRA_LOCAL_PLAYER_CAR_IDX[n] >= 0) race_input_capture_extra_player(car_state_list, EXTRA_LOCAL_PLAYER_CAR_IDX[n], &extra_player_schemes[n], n+1);
		}

#if defined(DR_MULTIPLAYER)
		if((MULTIPLAYER_ACTIVE != 0)&&(race_running_flag != 0)){

			multiplayer_send_race_event(aFlags);
			if(mp_recv_ready != 0) multiplayer_net_receive_packets();
		}
#endif // DR_MULTIPLAYER

		incCounter(2);
		if((int)getCounter(2) >= 0xf) resetCounter(2);
		incCounter(3);
	}

	race_input_send_count++;
}
