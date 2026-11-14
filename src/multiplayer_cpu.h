#ifndef __MULTIPLAYER_CPU_H
#define __MULTIPLAYER_CPU_H

/*
	The cars the host drives for everybody in a network game
	(multiplayer_cpu_cars.c): CPU cars, added in its lobby with UP/DOWN, which
	fill the race slots after the ranked players and only race; and a second
	local player on the host's keyboard (WASD), added with W/S, who is ranked
	like a network player but drives a copy of the host's car.
*/

#include "types.h"

#define MP_CPU_MAX			3
#define MP_CPU_DIFFICULTY	1		// "I live to ride", the same on every machine (car parameters depend on it)

	extern __DWORD__ mp_cpu_count;
	extern __BYTE__ mp_cpu_roster[MP_CPU_MAX];
	extern __DWORD__ mp_cpu_host;
	extern __DWORD__ mp_local_count;
	extern __DWORD__ mp_local_racer_idx;

// The racer records a machine sends in the players' syncs: its player's,
// then the host's second local player's (all 0: none).
#define MP_RACERS_PAYLOAD_SIZE	(2*0x6c)

int 	multiplayer_ranked_count(void);				// the network players and the host's second one (race slots 0..)
int 	multiplayer_cpu_car(int car_idx);				// a CPU car's race slot (network race only)
int 	multiplayer_cpu_driven_here(int car_idx);		// ... and this machine drives it (the host)
int 	multiplayer_local_car(int car_idx);			// the host's second local player's race slot
int 	multiplayer_host_car(int car_idx);				// a car the host drives for everybody: CPU car or its second player
int 	multiplayer_host_car_here(int car_idx);		// ... and this is the host
void 	multiplayer_local_name(char * out, const char * host_name);	// "<host name>2"
void 	multiplayer_local_racer_make(void * local, const void * host);	// game start, host: its second player's record
void 	multiplayer_local_racer_car(void * local, const void * host);	// before each race, host: the copy of its car
void 	multiplayer_racers_payload_build(__BYTE__ * payload, const void * own);	// MP_RACERS_PAYLOAD_SIZE bytes
void 	multiplayer_racers_payloads_prepare(__POINTER__ * payload_ptrs);	// receive buffers for multiplayer_sync_payloads_collect()
void 	multiplayer_racers_payloads_apply(const __BYTE__ * slot_order);	// ... then into racers_table (sync order -> record)
int 	multiplayer_cpu_roster_pick(int host_face);		// the host's lobby: a roster entry for the next CPU car
const char * multiplayer_cpu_roster_name(int roster_idx);
void 	multiplayer_cpu_racers_setup(void);				// game start, every machine: their racers_table records
void 	multiplayer_cpu_cars_prepare(void);				// before each race, every machine: their cars
void 	multiplayer_cpu_catch_up(void);				// each frame, every machine: boost CPU cars behind all players
void 	multiplayer_cpu_ai_control(int car_idx);		// host, each tick: the AI, on its own random stream
void 	multiplayer_cpu_ctrls_send(int race_started);	// host, each tick: the CPU cars' control bytes
void 	multiplayer_cpu_send(int car_idx, const __BYTE__ * data, int len);	// host: on the car's sub-stream

#endif // __MULTIPLAYER_CPU_H
