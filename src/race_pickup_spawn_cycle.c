#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"



#define PICKUP_SPAWN_SLOTS		12		// slots this cycle manages (pickups_state[0..11])
#define PICKUP_MAX_ON_TRACK		4

// Is age inside one of the blink windows (upper-10, upper) (both exclusive)
// for upper = top, top-20, ... down to bottom? The icon is repainted in the
// windows below top = PICKUP_LIFETIME and removed in those 10 ticks lower,
// so it flashes during its last ~460 ticks.
static int pickup_blink_window(int age, int top, int bottom){

	int 	upper;

	for(upper = top; upper >= bottom; upper -= 20){

		if((upper-10 < age)&&(age < upper)) return 1;
	}

	return 0;
}

// Pickup type for a new spawn from a 0..99 roll; without weapons no ammo
// (type 1) is placed.
static int pickup_type_roll(int roll, int has_weapons){

	if(!has_weapons){

		if(roll < 45) return 2;
		if(roll < 80) return 3;
		if(roll < 90) return 4;
		return 5;
	}

	if(roll < 30) return 1;
	if(roll < 65) return 2;
	if(roll < 80) return 3;
	if(roll < 85) return 4;
	return 5;
}

void race_pickup_spawn_cycle(void){

	int 			n, k, on_track;
	__BYTE__ 		tried[PICKUP_SPAWN_SLOTS];
	pickup_slot_t *	slot;


	if((int)pickup_spawn_timer <= 0){

		pickup_spawn_timer = 0;
	}
	else {

		pickup_spawn_timer -= frame_tick_delta;
	}

	// age the pickups lying on the track
	n = -1;
	while(++n < PICKUP_SPAWN_SLOTS){

		slot = &PICKUP_SLOT(n);
		if(((int)slot->age < PICKUP_LIFETIME)&&(slot->type != 0)) slot->age += frame_tick_delta;
	}

	// Spawning: once the timer has run out (not on the final lap), visit all
	// slots in random order; each counts down its respawn delay and, when
	// free, gets a new pickup while fewer than PICKUP_MAX_ON_TRACK are out.
	if((pickup_spawn_timer == 0)&&(race_final_lap_flag == 0)){

		on_track = 0;

		n = -1;
		while(++n < PICKUP_SPAWN_SLOTS) if((int)PICKUP_SLOT(n).type > 0) on_track++;

		memset(tried, 0, sizeof(tried));

		k = -1;
		while(++k < PICKUP_SPAWN_SLOTS){

			do {

				n = rand_watcom106()%PICKUP_SPAWN_SLOTS;
			} while(tried[n] == 1);

			tried[n] = 1;
			slot = &PICKUP_SLOT(n);

			if((int)slot->respawn_delay <= 0){

				slot->respawn_delay = 0;
			}
			else {

				slot->respawn_delay -= frame_tick_delta;
			}

			if((slot->type == 0)&&((int)slot->x > 0)&&(slot->respawn_delay == 0)&&(on_track < PICKUP_MAX_ON_TRACK)){

				slot->type = pickup_type_roll(rand_watcom106()%100, car_params[MY_CAR_IDX].Weapons != 0);
				slot->age = 0;
				on_track++;
				race_pickup_snapshot_save(slot);
				race_pickup_icon_paint(slot);
			}
		}
	}

	// blinking before expiry, and expiry
	n = -1;
	while(++n < PICKUP_SPAWN_SLOTS){

		slot = &PICKUP_SLOT(n);

		if(pickup_blink_window((int)slot->age, PICKUP_LIFETIME, 0x604)) race_pickup_icon_paint(slot);
		if(pickup_blink_window((int)slot->age, PICKUP_LIFETIME-10, 0x5fa)) race_pickup_snapshot_restore(slot);

		if((int)slot->age >= PICKUP_LIFETIME){

			race_pickup_snapshot_restore(slot);
			slot->age = 0;
			slot->type = 0;
			pickup_spawn_timer = 0x118;
			slot->respawn_delay = (rand_watcom106()%200)+300;
		}
	}
}
