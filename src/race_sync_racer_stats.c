#include "drally.h"
#include "drally_structs_free.h"


void race_sync_racer_stats(void){

	int 			n;
	car_setup_t * 	car_setup_list;
	car_param_t * 	car_param_list;


	car_setup_list = car_setup;
	car_param_list = car_params;

	n = -1;
	while(++n < 4){
	
		car_setup_list[n].Damage = 100-(car_param_list[n].Health+1023)/1024;	// Damage
		car_setup_list[n].FinishPosition = car_param_list[n].FinishPosition;					// Bonus income multiplier
		car_setup_list[n].MoneyPickups = car_param_list[n].MoneyPickups;
	}
}
