#include "drally.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"


// REPAIR COST
__DWORD__ car_repair_cost_calculate(void){

	racer_t * 		racers;
	const cardata_t * 	car_data;
	int 			player_idx;
	int 			car_class;
	int 			weapons_enabled;

	racers = racers_table;
	car_data = car_data_table;
	player_idx = player_racer_idx;
	car_class = racers[player_idx].car;

	/* Repair is cheaper when weapons are disabled (legacy rule: divide by 2). */
	weapons_enabled = !!UseWeapons;

	return car_data[car_class].price_repair/(1+weapons_enabled);
}
