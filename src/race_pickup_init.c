#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"


// Puts a pickup of the given type on the slot's spawn point (if it has one).
static void pickup_obstacle_place(pickup_slot_t * slot, int obstacle_type){

	if((int)slot->x > 0){

		slot->type = obstacle_type;
		race_pickup_snapshot_save(slot);
		race_pickup_icon_paint(slot);
	}
}

// POWER UPS / PICK UPS
void race_pickup_init(void){

	int				n;
	car_setup_t * 	car_setup_list;


	car_setup_list = car_setup;

	n = -1;
	while(++n < 0x14){
		
		PICKUP_SLOT(n).type = 0;
		PICKUP_SLOT(n).respawn_delay = 0x64+rand_watcom106()%0x32;
		PICKUP_SLOT(n).age = 0;
		PICKUP_SLOT(n).popup_timer = 0;
		PICKUP_SLOT(n).popup_type = 0;
		PICKUP_SLOT(n).popup_value = 0;
	}

	pickup_spawn_timer = 0x15e;

	// BIG WRENCH / DOLLAR SIGN
	if((rand_watcom106()%4) == 0) pickup_obstacle_place(&PICKUP_SLOT(0xc+rand_watcom106()%2), 7+rand_watcom106()%2);

	// STEROIDS DEAL
	if(car_setup_list[0].SteroidsJob == 1){
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			pickup_obstacle_place(&PICKUP_SLOT(14+rand_watcom106()%2), 6);
			car_setup_list[0].SteroidsJob = 0;
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}
}
