#include "drally.h"
#include "drally_structs_fixed.h"


typedef struct market_prices_s {
	__DWORD__ mines;
	__DWORD__ spikedBumpers;
	__DWORD__ rocketFuel;
	__DWORD__ sabotage;
} market_prices_t;

static const market_prices_t carClassPrices[] = {
	{ 150,  200,  275,  250 },
	{ 200,  225,  350,  325 },
	{ 450,  500,  675,  550 },
	{ 500,  550,  625,  570 },
	{ 1250, 1750, 2250, 2125 },
	{ 2525, 2750, 3275, 2625 }
};

__DWORD__ underground_market_pricing_update(void){

	racer_t * 	racers;
	int 		player_idx;
	int 		car_class;
	const int n_price_sets = (int)(sizeof(carClassPrices)/sizeof(carClassPrices[0]));

	racers = racers_table;
	player_idx = player_racer_idx;
	car_class = racers[player_idx].car;

	if((car_class >= 0)&&(car_class < n_price_sets)){

		PriceMines = carClassPrices[car_class].mines;
		PriceSpikedBumpers = carClassPrices[car_class].spikedBumpers;
		PriceRocketFuel = carClassPrices[car_class].rocketFuel;
		PriceSabotage = carClassPrices[car_class].sabotage;
	}

	return 1;
}
