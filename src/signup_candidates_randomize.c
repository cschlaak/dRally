#include "drally.h"
#include "watcom106.h"

static __DWORD__ last_signup_track0 = 0xffffffff;
static __DWORD__ last_signup_track1 = 0xffffffff;
static __DWORD__ last_signup_track2 = 0xffffffff;
static __BYTE__ race_difficulty_values[0xe];	



void signup_candidates_randomize(void){

	int 		n;
	int 		player_idx;
	int 		seed_start;
	int 		skip;

	player_idx = player_racer_idx;
	seed_start = player_idx-7;
	
	if(seed_start < 0) seed_start = 0;
	if(seed_start > 5) seed_start = 5;

	// 14 consecutive opponent indices starting at seed_start, skipping the player
	skip = 0;
	n = -1;
	while(++n < 0xe){

		if((seed_start+n) == player_idx) skip++;

		race_difficulty_values[n] = seed_start+skip+n;
	}

	memset(signup_slot_used, 0, 0x14);
	signup_slot_used[player_idx] = 1;
	memset(race_schedule+3, 0, 3);
	memset(race_finish_order, 0, 0xc);

	while(1){

		race_schedule[0] = track_order[(rand_watcom106()%5)];
		race_schedule[0] += 9*(rand_watcom106()%2);

		if(race_schedule[0] != last_signup_track0) break;
	}

	last_signup_track0 = race_schedule[0];

	while(1){

		race_schedule[1] = track_order[(rand_watcom106()%6)+2];
		race_schedule[1] += 9*(rand_watcom106()%2);
		
		if((race_schedule[1] != last_signup_track1)&&(race_schedule[1] != race_schedule[0])) break;
	}

	last_signup_track1 = race_schedule[1];

	while(1){

		race_schedule[2] = track_order[(rand_watcom106()%4)+5];
		race_schedule[2] += 9*(rand_watcom106()%2);

		if((race_schedule[2] != last_signup_track2)&&(race_schedule[2] != race_schedule[1])) break;
	}

	last_signup_track2 = race_schedule[2];
}
