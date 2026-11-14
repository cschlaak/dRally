#include "drally.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"
#include "net_transport.h"
#include "watcom106.h"
#include "multiplayer_cpu.h"



/*
	CARS THE HOST DRIVES IN A NETWORK GAME: CPU cars and its second local
	player. The host adds them in its lobby (multiplayer_netgame_host_init.c:
	UP/DOWN a CPU car, W/S the second player; a joining player takes the place
	of a CPU car, else of the second player); the start announcement carries
	their numbers and the CPU cars' roster entries to the others
	(multiplayer_wait_for_host_start.c).

	Race slots (= racers_table records): the ranked players first -- the
	mp_player_count network players and the second local player
	(mp_local_count, at mp_local_racer_idx; the ranking sort moves it among
	them, standings_flow.c) -- then the CPU cars. The CPU cars only race: the
	ranking, the points and the money are the ranked players'
	(race_prepare_to_race.c, standings_flow.c).

	The second player is "<host>2" with the host's face, its own colour, and
	a copy of the host's car, upgrades, damage and loadout each race. The host
	makes its record and sends it after its own in the players' syncs
	(multiplayer_racers_payload_build(), at the game start and before each
	race), so the others have it. In the race the host drives it from WASD,
	the shared camera following whichever of its two is ahead (as in a local
	race: EXTRA_LOCAL_PLAYER_CAR_IDX).

	Drivers come from the career roster: a name_list index is the name, the
	face and the car colour (pal_carcol, as the career's AI cars). Their car
	is the best human car of the race, with its upgrades, undamaged.

	In the race the host (mp_cpu_host) runs their AI -- on a random stream of
	its own, as the shared one has to stay in step on every machine (pickups)
	-- and sends, like a player does for its own car, each one's control byte
	every tick and its state packet every send tick, on sub-stream car+1 of
	the session channel. The others put those into the car's receive page
	(multiplayer_net_receive_packets()) and drive it from there, as a remote
	player's car. A CPU car behind every player gets a boost, one ahead of
	all of them is slowed down (multiplayer_cpu_catch_up()).
*/

static unsigned int 	ai_seed = 1;		// the CPU cars' AI's random stream (host)

int multiplayer_ranked_count(void){

	return (int)(mp_player_count+mp_local_count);
}

int multiplayer_cpu_car(int car_idx){

	return (MULTIPLAYER_ACTIVE != 0)&&(car_idx >= multiplayer_ranked_count())&&(car_idx < multiplayer_ranked_count()+(int)mp_cpu_count);
}

int multiplayer_cpu_driven_here(int car_idx){

	return (mp_cpu_host != 0)&&multiplayer_cpu_car(car_idx);
}

int multiplayer_local_car(int car_idx){

	return (MULTIPLAYER_ACTIVE != 0)&&(mp_local_count != 0)&&(car_idx == (int)mp_local_racer_idx);
}

int multiplayer_host_car(int car_idx){

	return multiplayer_cpu_car(car_idx)||multiplayer_local_car(car_idx);
}

int multiplayer_host_car_here(int car_idx){

	return (mp_cpu_host != 0)&&multiplayer_host_car(car_idx);
}

void multiplayer_local_name(char * out, const char * host_name){

	size_t 	len;

	strcpy(out, host_name);
	len = strlen(out);
	if(len > 0xa) len = 0xa;	// (name[0xc]: at most 11 characters)
	out[len] = '2';
	out[len+1] = 0;
}

void multiplayer_local_racer_make(void * local, const void * host){

	racer_t * 	racer;

	racer = (racer_t *)local;
	memcpy(racer, host, sizeof(racer_t));
	multiplayer_local_name(racer->name, ((const racer_t *)host)->name);
	racer->color = (racer->color+0x80)&0xff;	// across the copper colours from the host's
}

void multiplayer_local_racer_car(void * local, const void * host){

	racer_t * 			racer;
	const racer_t * 	host_racer;

	racer = (racer_t *)local;
	host_racer = (const racer_t *)host;
	racer->car = host_racer->car;
	racer->engine = host_racer->engine;
	racer->tires = host_racer->tires;
	racer->armor = host_racer->armor;
	racer->damage = host_racer->damage;
	racer->mines = host_racer->mines;
	racer->spikes = host_racer->spikes;
	racer->rocket_fuel = host_racer->rocket_fuel;
}

static __BYTE__ 	racer_payloads[4][MP_RACERS_PAYLOAD_SIZE];

void multiplayer_racers_payload_build(__BYTE__ * payload, const void * own){

	racer_t * 	racer_list;

	racer_list = racers_table;
	memset(payload, 0, MP_RACERS_PAYLOAD_SIZE);
	memcpy(payload, own, sizeof(racer_t));
	if((mp_cpu_host != 0)&&(mp_local_count != 0)) memcpy(payload+sizeof(racer_t), &racer_list[mp_local_racer_idx], sizeof(racer_t));
}

void multiplayer_racers_payloads_prepare(__POINTER__ * payload_ptrs){

	int 	n;

	memset(racer_payloads, 0, sizeof(racer_payloads));
	n = -1;
	while(++n < 4) payload_ptrs[n] = racer_payloads[n];
}

// multiplayer_sync_payloads_collect() skips this machine's own entry, which
// stays all 0 here.
void multiplayer_racers_payloads_apply(const __BYTE__ * slot_order){

	racer_t * 	racer_list;
	int 		n;

	racer_list = racers_table;

	n = -1;
	while(++n < 4){

		if(racer_payloads[n][0] == 0) continue;

		memcpy(&racer_list[slot_order[n]], racer_payloads[n], sizeof(racer_t));
		if(racer_payloads[n][sizeof(racer_t)] != 0) memcpy(&racer_list[mp_local_racer_idx], racer_payloads[n]+sizeof(racer_t), sizeof(racer_t));
	}
}

// Random, not the host's face, not another CPU car's (the first
// mp_cpu_count entries).
int multiplayer_cpu_roster_pick(int host_face){

	int 	idx, k, taken;

	idx = rand_watcom106()%0x14;

	while(1){

		taken = (idx == host_face);
		k = -1;
		while(++k < (int)mp_cpu_count) if(mp_cpu_roster[k] == idx) taken = 1;

		if(!taken) break;
		idx = (idx+1)%0x14;
	}

	return idx;
}

const char * multiplayer_cpu_roster_name(int roster_idx){

	return name_list[roster_idx%0x14];
}

// After the players' racer records are exchanged (multiplayer_joined_game_setup_apply()),
// identically on every machine. The host chose the roster entries knowing
// only its own face: one that's a player's face moves on to the next free.
void multiplayer_cpu_racers_setup(void){

	racer_t * 	racer_list;
	racer_t * 	racer;
	int 		idx, k, n, taken;

	racer_list = racers_table;

	if(mp_cpu_count > MP_CPU_MAX) mp_cpu_count = MP_CPU_MAX;
	if(multiplayer_ranked_count()+(int)mp_cpu_count > 4) mp_cpu_count = 4-multiplayer_ranked_count();

	k = -1;
	while(++k < (int)mp_cpu_count){

		idx = mp_cpu_roster[k]%0x14;

		while(1){

			taken = 0;
			n = -1;
			while(++n < multiplayer_ranked_count()) if((int)racer_list[n].face == idx) taken = 1;
			n = -1;
			while(++n < k) if(mp_cpu_roster[n] == idx) taken = 1;

			if(!taken) break;
			idx = (idx+1)%0x14;
		}

		mp_cpu_roster[k] = idx;

		racer = &racer_list[multiplayer_ranked_count()+k];
		memset(racer, 0, sizeof(racer_t));
		strcpy(racer->name, name_list[idx]);
		racer->face = idx;
		racer->color = idx;
		racer->rank = multiplayer_ranked_count()+k+1;
		racer->loanshark_type = -1;
		racer->loanshark_counter = -1;
	}
}

// After the pre-race exchange of the players' records (race_prepare_to_race.c),
// identically on every machine: the best human car (the most expensive
// model; the first player's of equals) with its upgrades, no damage, and a
// few weapons as the career's AI cars get them -- drawn from a stream of
// the series' race number, not the shared one.
void multiplayer_cpu_cars_prepare(void){

	racer_t * 	racer_list;
	racer_t * 	racer;
	int 		best, k, n;
	unsigned int 	seed;

	racer_list = racers_table;

	best = 0;
	n = 0;
	while(++n < multiplayer_ranked_count()) if(racer_list[n].car > racer_list[best].car) best = n;

	k = -1;
	while(++k < (int)mp_cpu_count){

		racer = &racer_list[multiplayer_ranked_count()+k];
		racer->car = racer_list[best].car;
		racer->engine = racer_list[best].engine;
		racer->tires = racer_list[best].tires;
		racer->armor = racer_list[best].armor;
		racer->damage = 0;
		racer->rank = multiplayer_ranked_count()+k+1;

		seed = 0x10*race_series_idx+k+1;
		racer->rocket_fuel = 0;
		racer->spikes = 0;
		racer->mines = 0;

		n = -1;
		while(++n < 3){

			seed = seed*0x41c64e6d+0x3039;

			if((UseWeapons != 0)&&((((seed>>0x10)&0x7fff)%5) == 0)){

				if(n == 0) racer->rocket_fuel = 1;
				if(n == 1) racer->spikes = 1;
				if(n == 2) racer->mines = 8;
			}
		}
	}
}

void multiplayer_cpu_ai_control(int car_idx){

	unsigned int 	shared_seed;

	shared_seed = rand_watcom106_state();
	srand_watcom106(ai_seed);
	race_ai_control(car_idx);
	ai_seed = rand_watcom106_state();
	srand_watcom106(shared_seed);
}

// One per car the host drives and tick, as race_input_capture() sends the
// player's own: what the AI chose for this tick (nothing before the start),
// or the second player's keys.
void multiplayer_cpu_ctrls_send(int race_started){

	car_state_t * 	car_state_list;
	__BYTE__ 		ctrl;
	int 			car_idx;

	if(mp_cpu_host == 0) return;

	car_state_list = racers;

	car_idx = -1;
	while(++car_idx < NUM_OF_CARS){

		if(!multiplayer_host_car(car_idx)) continue;

		ctrl = ((race_started != 0)||multiplayer_local_car(car_idx)) ? (__BYTE__)(car_state_list[car_idx].Ctrls[getCounter(4)]&0x7f) : 0;
		multiplayer_cpu_send(car_idx, &ctrl, 1);
	}
}

void multiplayer_cpu_send(int car_idx, const __BYTE__ * data, int len){
#if defined(DR_MULTIPLAYER)
	if(CONNECTION_TYPE == 2){

		if(!net_transport_send(NET_CHANNEL_LOBBY+mp_channel_base+mp_net_session_id+NET_CHANNEL_SUB(car_idx+1), data, len)) MP_ERROR = 0xca;
	}
#endif // DR_MULTIPLAYER
}

// Rubber band (single player has race_difficulty_adjustment(); every
// machine, each frame, so the cars move alike between the host's state
// packets), with that function's values for the CPU cars' level: a CPU car
// behind every player still racing is sped up -- one track section behind
// the last of them, or two and more -- one ahead of all of them slowed down
// -- one section ahead of the first of them, or two and more -- else it
// has its own top speed. A finished or wrecked car is left alone
// (its top speed is 0 then).
void multiplayer_cpu_catch_up(void){

	car_state_t * 	car_state_list;
	int 			n, progress, last_player, first_player, found;
	float 			boost;

	car_state_list = racers;

	found = 0;
	last_player = 0;
	first_player = 0;
	n = -1;
	while(++n < multiplayer_ranked_count()){

		if((car_state_list[n].Finished == 0)&&((int)car_params[n].Health > 0)){

			progress = car_state_list[n].Lap*track_lap_cells+car_state_list[n].LapSegment;
			if((found == 0)||(progress < last_player)) last_player = progress;
			if((found == 0)||(progress > first_player)) first_player = progress;
			found = 1;
		}
	}

	n = -1;
	while(++n < NUM_OF_CARS){

		if(!multiplayer_cpu_car(n)) continue;
		if((car_state_list[n].Finished != 0)||((int)car_params[n].Health <= 0)) continue;

		boost = 1.0f;

		if(found != 0){

			progress = car_state_list[n].Lap*track_lap_cells+car_state_list[n].LapSegment;
			if(progress == last_player-1) boost = 1.0f+ai_diff_speed_up[2*MP_CPU_DIFFICULTY];
			if(progress <= last_player-2) boost = 1.0f+ai_diff_speed_up[2*MP_CPU_DIFFICULTY+1];
			if(progress == first_player+1) boost = 1.0f-ai_diff_slow_down[2*MP_CPU_DIFFICULTY];
			if(progress >= first_player+2) boost = 1.0f-ai_diff_slow_down[2*MP_CPU_DIFFICULTY+1];
		}

		car_params[n].MaxSpeed = (float)((double)car_params[n].MaxSpeedBase*(double)boost);
	}
}
