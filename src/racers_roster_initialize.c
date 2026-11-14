#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"




const char name_list[0x14][0xb] = {
	"SAM SPEED", "JANE HONDA", "DUKE NUKEM",
	"NASTY NICK",
	"MOTOR MARY", "MAD MAC", "MATT MILER",
	"CLINT WEST",
	"LEE VICE", "DARK RYDER",
	"GREG PECK",
	"SUZY STOCK", "IRON JOHN", "MORI SATO",
	"CHER STONE",
	"DIESEL JOE", "MIC DAIR",
	"LIZ ARDEN",
	"BOGUS BILL", "FARMER TED",
};

void racers_roster_initialize(void){


	__DWORD__ 	n, name_idx;
	char 		names[0x14][0xb];
	__BYTE__ 	name_used[0x14];
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;
	int 		new_game_car, new_game_money, new_game_points;

	const __DWORD__ cars[20] = { 5,5,5,4,4,4,4,3,3,3,2,2,2,2,1,1,1,0,0,0 };

	new_game_config_read(&new_game_car, &new_game_money, &new_game_points);	// NEWGAME.INI override, defaults to the values below if absent

	racer_list = racers_table;
	memcpy(names, name_list, 0xdc);
	memset(name_used, 0, 0x14);

	multiplayer_in_game = 0;
	race_count_in_series = 0;
	inconceivable_event_pending = 0;
	reaper_event_pending = 0;
	race_position_idx = 0;
	player_racer_idx = 0x13;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];

	career_progress_gate_update();
	

	n = -1;
	while(++n < 0x14){

		racer_list[n].car = cars[n];
		racer_list[n].mines = 0;
		racer_list[n].spikes = 0;
		racer_list[n].rocket_fuel = 0;
		racer_list[n].sabotage = 0;
	}

	n = -1;
	while(++n < 0x13){

		racer_list[n].points = ((201-(int)(77.0*log10((double)(n+1))))*2-11*n)/4;
		racer_list[n].wins = 0;
		racer_list[n].races = 0;
		racer_list[n].bonus = 0;
		racer_list[n].income = 0;
		racer_list[n].damage = 0;
		racer_list[n].money = rand_watcom106()%0x186a0;
		racer_list[n].engine = rand_watcom106()%car_data_table[racer_list[n].car].n_engine_upgrades;
		racer_list[n].tires = rand_watcom106()%car_data_table[racer_list[n].car].n_tire_upgrades;
		racer_list[n].armor = rand_watcom106()%car_data_table[racer_list[n].car].n_armor_upgrades;
		racer_list[n].refund = car_data_table[racer_list[n].car].price;
		racer_list[n].rank = n+1;

		// first unused name/face from n on, never the player's face
		name_idx = n;
		while(name_used[name_idx]||(name_idx == player_racer->face)) name_idx++;

		name_used[name_idx] = 1;
		strcpy(racer_list[n].name, names[name_idx]);
		racer_list[n].face = name_idx;
		racer_list[n].color = name_idx;
	}

	player_racer->damage = 0;
	player_racer->engine = 0;
	player_racer->armor = 0;
	player_racer->tires = 0;
	player_racer->car = new_game_car;
	player_racer->wins = 0;
	player_racer->races = 0;
	player_racer->bonus = 0;
	player_racer->points = new_game_points;
	player_racer->income = 0;
	player_racer->money = new_game_money;
	player_racer->loanshark_type = -1;
	player_racer->loanshark_counter = -1;
	player_racer->rank = 20;	// display-only; rankings_assign_positions() rebuilds it from points on the next standings recompute
	player_racer->refund = car_data_table[player_racer->car].price;
	player_palette_apply();
	shop_car_anim_frame = 0;
	shop_tires_anim_frame = 0;
	shop_upgrade_anim_active = 0;
	shop_armor_anim_frame = 0;
	shop_engine_anim_frame = 0;
	car_anim_frame = 0;
	shop_selected_car_idx = 1;
}
