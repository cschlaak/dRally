#include "drally.h"
#include "watcom106.h"
#include "bpk.h"
#include "drally_fonts.h"
#include "drally_structs_free.h"
#include "drmemory.h"
#include "drally_structs_fixed.h"
#include "multiplayer_cpu.h"
#include "drally_keyboard.h"
#include "race_loose_assets.h"


static const char track_short_names[19][4] = {
	"TR1","TR2","TR3","TR4","TR5","TR6","TR7","TR8","TR9",
	"TR1","TR2","TR3","TR4","TR5","TR6","TR7","TR8","TR9",
	"TR0" };

// the roster's four places: rank (right-aligned), name, face
static const __DWORD__ roster_rank_pos[4] = { MENU_XY( 51, 177), MENU_XY(163, 216), MENU_XY( 51, 274), MENU_XY(163, 313) };
static const __DWORD__ roster_name_pos[4] = { MENU_XY( 24, 201), MENU_XY(136, 240), MENU_XY( 24, 298), MENU_XY(136, 337) };
static const __DWORD__ roster_face_pos[4] = { MENU_XY( 53, 129), MENU_XY(165, 168), MENU_XY( 53, 226), MENU_XY(165, 265) };

// the prize money of places 1..3, per difficulty (easy, medium, hard)
static const int race_prize_table[3][3] = { {750, 375, 187}, {3000, 1500, 375}, {12000, 6000, 1500} };

// The best points of the first count racers, the player's own left out.
static int rival_max_points(int count, int player_idx){

	int 	n, max_points;

	max_points = 0;
	n = -1;
	while(++n < count){

		if((max_points < (int)racers_table[n].points)&&(n != player_idx)) max_points = racers_table[n].points;
	}

	return max_points;
}

// What a money pickup is worth in a race of this difficulty, for a player of this rank (0: nothing).
static int pickup_money_rate(int difficulty_idx, int rank){

	if(difficulty_idx == 0) return 50;
	if((difficulty_idx != 1)&&(difficulty_idx != 2)) return 0;
	if((rank > 0)&&(rank < 6)) return (difficulty_idx == 1) ? 260 : 500;
	if((rank > 5)&&(rank < 0xb)) return (difficulty_idx == 1) ? 200 : 300;
	if((rank > 0xa)&&(rank < 0x10)) return (difficulty_idx == 1) ? 120 : 150;
	if((rank > 0xf)&&(rank < 0x15)) return (difficulty_idx == 1) ? 60 : 80;
	return 0;
}

// The track's picture (TSHAPEnn.BPK) on the right of the screen.
static void track_snapshot_draw(int snap){

	race_loose_image_load(RL_TSHAPE01+snap, menu_bpa_license3_buf);	// (360x274 into the 0x2463e-byte buffer)
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(264, 100), menu_bpa_license3_buf, 0x168, 0x112);
}

// An empty roster place, dithered over.
static void roster_slot_dither(int x, int y){

	int 	i, j;

	j = -1;
	while(++j < 0x5b){

		i = j%2;
		while(i < 0x64){

			VESA101_ACTIVESCREEN_PTR[MENU_XY(i+x, j+y)] = 0xc4;
			i += 2;
		}
	}
}

static void roster_rank_draw(int racer, int place){

	char 		text[0x28];

	itoa_watcom106(racers_table[racer].rank, text, 0xa);
	strcat(text, ".");
	font_render_text(bpk_f_med1a, &font_props_medium, text, roster_rank_pos[place]-font_text_width_heading(text));
}

static void roster_name_draw(const char * name, int place){

	char 		text[0x28];

	strupr_watcom106(strcpy(text, name));
	font_render_text(bpk_f_med1a, &font_props_medium, text, roster_name_pos[place]);
}

/*
	The race's track (its picture, track_name, laps, reversed or not) and who
	drives in it: entrants[], the racers_table index of the car in each race slot.
*/
static void race_track_and_entrants_set(__BYTE__ * entrants, int player_idx){

	int 	k;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

		car_setup[0].ReversedTrack = !!(race_schedule[race_difficulty_idx] > 8);

		if(race_difficulty_idx <= 2){

			track_snapshot_draw(race_schedule[race_difficulty_idx]);
			strcpy(track_name, track_short_names[race_schedule[race_difficulty_idx]]);
			NUM_OF_LAPS = 4+race_difficulty_idx;	// 4, 5, 6
		}
		else if(race_difficulty_idx == 3){	// the final challenge

			track_snapshot_draw(18);
			strcpy(track_name, "TR0");
			NUM_OF_LAPS = 9;
			car_setup[0].ReversedTrack = 0;
		}

		k = -1;
		while(++k < 4) entrants[k] = race_finish_order[race_difficulty_idx*4+k];

		if(race_difficulty_idx == 3){

			entrants[0] = player_idx;
			entrants[1] = player_idx;
		}
#if defined(DR_MULTIPLAYER)
	}
	else {

		entrants[0] = 0;
		entrants[2] = 2;
		entrants[1] = 1;
		entrants[3] = 3;
		mp_recv_buf = allocateMemory(4);
		mp_recv_buf[0] = player_idx;
		netpage_packet_write(mp_recv_buf, 1, 0x13);
		dRMemory_free(mp_recv_buf);
		track_snapshot_draw(mp_track_list[1+race_series_idx]);
		strcpy(track_name, track_short_names[mp_track_list[race_series_idx+1]]);
		NUM_OF_LAPS = 5;
		car_setup[0].ReversedTrack = (mp_track_list[race_series_idx+1] <= 8) ? 0 : 1;
	}
#endif // DR_MULTIPLAYER
}

// The PREPARE TO RACE screen: banner, track, laps, prize, the roster.
static void race_prepare_screen_draw(int NumCars, __BYTE__ * entrants, int player_idx){

	char 		text[0x28];
	char 		num_str[0x14];
	int 		k;

	chatbox_render_enabled = 0;
	memcpy(VESA101_DefaultScreenBufferA, VESA101_ACTIVESCREEN_PTR, MENU_W*MENU_H);
	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBufferA;
	memcpy(VESA101_DefaultScreenBufferA, VESA101_BACKGROUND, MENU_W*MENU_H);

	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 426), bpk_prep4, MENU_W, 0x36);		// PREPARE TO RACE banner
	menu_blit_transparent(VESA101_ACTIVESCREEN_PTR+MENU_XY(13, 100), bpk_prepw1, 0xe1, 0x112);	// roster background

	if(NumCars < 4) roster_slot_dither(131, 261);
	if(NumCars < 3) roster_slot_dither(19, 222);

	race_track_and_entrants_set(entrants, player_idx);

	strcpy(text, "NUMBER OF LAPS: ");
	itoa_watcom106(NUM_OF_LAPS, num_str, 0xa);
	strcat(text, num_str);
	font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(269, 358));
	strcpy(text, "PRIZE MONEY: ");

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

		if(race_difficulty_idx == 0) strcat(text, "$750");
		if(race_difficulty_idx == 1) strcat(text, "$3000");
		if(race_difficulty_idx == 2) strcat(text, "$12000");
		if(race_difficulty_idx == 3) strcat(text, "GLORY");

#if defined(DR_MULTIPLAYER)
	}
	else {

		strcat(text, "$");
		itoa_watcom106(3*MP_MONEY/10, num_str, 0xa);
		strcat(text, num_str);
	}
#endif // DR_MULTIPLAYER

	font_render_text(bpk_f_med1a, &font_props_medium, text, MENU_XY(619-font_text_width_heading(text), 358));

	if(race_difficulty_idx != 3){

		k = -1;
		while(++k < NumCars){

			if(!multiplayer_cpu_car(k)) roster_rank_draw(entrants[k], k);	// (a CPU car isn't ranked)
			roster_name_draw(racers_table[entrants[k]].name, k);
			menu_blit(VESA101_ACTIVESCREEN_PTR+roster_face_pos[k], bpk_faces[racers_table[entrants[k]].face], 0x40, 0x40);
		}
	}
	else {	// the final challenge: the adversary against the player

		roster_name_draw("adversary", 0);
		menu_blit(VESA101_ACTIVESCREEN_PTR+roster_face_pos[0], bpk_facexx, 0x40, 0x40);
		roster_rank_draw(entrants[0], 1);
		roster_name_draw(racers_table[entrants[0]].name, 1);
		menu_blit(VESA101_ACTIVESCREEN_PTR+roster_face_pos[1], bpk_faces[racers_table[entrants[0]].face], 0x40, 0x40);
	}
}

#if defined(DR_MULTIPLAYER)
// Network race: everybody's record as it left the shop, exchanged before the start.
static void race_prepare_network_sync(racer_t * player_racer, int player_idx){

	__POINTER__ racer_payload_ptrs[4];
	__BYTE__ 	racers_payload[MP_RACERS_PAYLOAD_SIZE];
	__DWORD__ 	mp_tick;
	int 		n;

	if(multiplayer_in_game != 0) network_game_started = 1;

	if(multiplayer_in_game == 0){

		// everybody's record as it left the shop -- and the host's second
		// local player's, with a copy of the host's car (multiplayer_cpu_cars.c)
		if((mp_cpu_host != 0)&&(mp_local_count != 0)) multiplayer_local_racer_car(&racers_table[mp_local_racer_idx], player_racer);
		multiplayer_racers_payload_build(racers_payload, player_racer);
		multiplayer_racers_payloads_prepare(racer_payload_ptrs);
		mp_recv_buf = allocateMemory(4);
		mp_recv_buf[0] = player_idx;
		multiplayer_sync_state_init();

		n = 0;
		mp_tick = 0;
		while(1){

			if(multiplayer_in_game != 0) break;
			multiplayer_waiting_blink_update();
			frame_tasks_and_multiplayer_poll();
			frame_tasks_and_multiplayer_poll();

			if((mp_tick%10) == 1) n = multiplayer_wait_all_players(1, mp_player_count, racers_payload, MP_RACERS_PAYLOAD_SIZE);
			if((mp_tick%900) == 899) netpage_packet_write(mp_recv_buf, 1, 0x13);

			mp_tick++;

			if(n == 0xff) break;
		}

		multiplayer_sync_payloads_collect(MP_RACERS_PAYLOAD_SIZE, racer_payload_ptrs);
		multiplayer_racers_payloads_apply(racer_slot_order);
		if(n == 0xff) menu_track_preview_blit();
		VESA101_PRESENTSCREEN();
		dRMemory_free(mp_recv_buf);
	}

	multiplayer_cpu_cars_prepare();	// from the players' records just exchanged
}
#endif // DR_MULTIPLAYER

// The race's cars from the entrants' records (and the boss, when the player leads everybody).
static void race_car_setups_fill(int NumCars, const __BYTE__ * entrants, int player_idx){

	racer_t * 	player_racer;
	__POINTER__ car_palette;
	int 		n, max_points, rate;

	player_racer = &racers_table[player_idx];

	car_setup[0].SteroidsJob = 0;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif
		if((int)job_steroids_result > 0) car_setup[0].SteroidsJob = 1;
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	n = -1;
	while(++n < NumCars){

		strcpy((char *)car_setup[n].Name, racers_table[entrants[n]].name);
		strupr_watcom106((char *)car_setup[n].Name);
		car_setup[n].Damage = racers_table[entrants[n]].damage;
		car_setup[n].EngineLevel = racers_table[entrants[n]].engine;
		car_setup[n].TiresLevel = racers_table[entrants[n]].tires;
		car_setup[n].Car = racers_table[entrants[n]].car;
		car_setup[n].ArmorLevel = racers_table[entrants[n]].armor;

		if(entrants[n] != player_idx){

			// (a network race's CPU car: the same on every machine; the host's
			// second local player: a player's own physics on the host)
			car_setup[n].Difficulty = multiplayer_cpu_car(n) ? MP_CPU_DIFFICULTY : difficulty;
			if(multiplayer_local_car(n)&&(mp_cpu_host != 0)) car_setup[n].Difficulty = 3;
		}
		else {

			car_setup[n].Difficulty = 3;
		}

		car_setup[n].Weapons = UseWeapons;
		car_setup[n].RocketFuel = racers_table[entrants[n]].rocket_fuel;
		car_setup[n].Spikes = racers_table[entrants[n]].spikes;
		car_setup[n].Mines = racers_table[entrants[n]].mines;		// LOAD BOUGHT MINES

		if(entrants[n] != player_idx){
#if defined(DR_MULTIPLAYER)
			if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
				car_setup[n].Mines = 0;
				car_setup[n].Spikes = 0;
				car_setup[n].RocketFuel = 0;
				if(((rand_watcom106()%5) == 0)&&(UseWeapons != 0)) car_setup[n].RocketFuel = 1;
				if(((rand_watcom106()%5) == 0)&&(UseWeapons != 0)) car_setup[n].Spikes = 1;
				if(((rand_watcom106()%5) == 0)&&(UseWeapons != 0)) car_setup[n].Mines = 8;
#if defined(DR_MULTIPLAYER)
			}
#endif // DR_MULTIPLAYER
		}

		car_palette = pal_copper;

#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			if(entrants[n] != player_idx) car_palette = pal_carcol;
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
		if(multiplayer_cpu_car(n)) car_palette = pal_carcol;	// a network race's CPU car: its roster colour

		car_setup[n].ColorR = car_palette[3*racers_table[entrants[n]].color];
		car_setup[n].ColorG = car_palette[3*racers_table[entrants[n]].color+1];
		car_setup[n].ColorB = car_palette[3*racers_table[entrants[n]].color+2];
	}

	// (The decompiled code then set all four cars to grey (pal_carcol colour
	// 10) in a network race, overriding the players' own colours -- synced
	// with their racer records above -- that the loop just applied; removed,
	// as was the loop's grey for the slots beyond the players, which only
	// CPU cars have now, in their own colours.)

	// only racers_table[0..NumCars-1] are scanned here (original behaviour)
	max_points = rival_max_points(NumCars, player_idx);

	/*
		"You're now the #1-ranked racer -- the boss shows up as your
		opponent" always spawns that ADVERSARY (car type 6, see
		DELIVERATOR_ADVERSARY in race_racer_parameters_init.c) into race
		slot 0 (car_setup+0x30, n=0). For the scripted final challenge
		(race_difficulty_idx==3) that's exactly the point: slot 0 is only
		ever seeded with the player's own data a few lines up (case 3
		above forces both slot 0 and slot 1 to player_idx) as placeholder
		filler -- final_challenge_signup_show() already put the real
		player in slot 1 (player_race_slot=1) before calling here, so
		slot 0 must always become the adversary here, unconditionally.

		For an ordinary race, though, slot 0 reflects a real race-slot
		assignment from race_finish_order/signup ranking, and if the
		PLAYER genuinely ended up there, this would clobber their own
		just-written car_setup[0].car with 6 -- the in-race model then
		shows the boss's special car no matter which car the player
		actually picked. Ordinary play rarely reaches "player is #1" this
		early, but NEWGAME.INI's POINTS= can trivially put a fresh player
		above the AI's 2-100 starting range on race one, making this
		reachable immediately. So outside the final challenge, skip the
		swap when the player is the one actually sitting in slot 0, rather
		than risk displaying (and racing against) a corrupted copy of
		their own car.
	*/
	if((max_points < (int)player_racer->points) && ((race_difficulty_idx == 3) || (entrants[0] != player_idx))){
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			strcpy((char *)car_setup[0].Name, "ADVERSARY");
			car_setup[0].Difficulty = difficulty;
			car_setup[0].Damage = 0;
			car_setup[0].RocketFuel = 0;
			car_setup[0].Spikes = 1;
			car_setup[0].Car = 6;
			car_setup[0].Mines = 8*!!UseWeapons;
			car_setup[0].Weapons = UseWeapons;
			car_setup[2].ColorR = pal_carcol[0x1e];
			car_setup[2].ColorG = pal_carcol[0x1f];
			car_setup[2].ColorB = pal_carcol[0x20];
			car_setup[3].ColorR = car_setup[2].ColorR;
			car_setup[3].ColorG = car_setup[2].ColorG;
			car_setup[3].ColorB = car_setup[2].ColorB;
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}

	LAP_RECORD_MIN = race_records[player_racer->car][race_schedule[race_difficulty_idx]].min;
	LAP_RECORD_SEC = race_records[player_racer->car][race_schedule[race_difficulty_idx]].sec;
	LAP_RECORD_100 = race_records[player_racer->car][race_schedule[race_difficulty_idx]].sec100;
	car_setup[0].MoneyPerPickup = 0;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		rate = pickup_money_rate(race_difficulty_idx, player_racer->rank);
		if((max_points >= (int)player_racer->points)&&(rate != 0)) car_setup[0].MoneyPerPickup = rate;
#if defined(DR_MULTIPLAYER)
	}

	if(MULTIPLAYER_ACTIVE != 0) car_setup[0].MoneyPerPickup = MP_MONEY/0x32;

	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

		if(max_points < (int)player_racer->points) car_setup[0].MoneyPerPickup = 0x190;
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER
}

// The race just run sets up the story events the shop shows (reaper, inconceivable, winning streak, the jobs).
static void race_events_update(int NumCars, int player_idx){

	racer_t * 	player_racer;
	__DWORD__ 	wrecked_count, hitman_slot;
	int 		n, k, network_race;

	player_racer = &racers_table[player_idx];

	network_race = 0;
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) network_race = 1;
#endif // DR_MULTIPLAYER

	if((rival_max_points(0x14, player_idx) < (int)player_racer->points)&&!network_race) return;

	wrecked_count = 0;

	n = -1;
	while(++n < NumCars){

		if((n != player_race_slot)&&(car_setup[n].Damage == 100)) wrecked_count++;
	}

	if((wrecked_count == (NumCars-1))&&((int)car_setup[player_race_slot].Damage < 100)) reaper_event_pending = 1;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		if((race_prize_level != 4)&&((int)car_setup[player_race_slot].Damage < 3)){

			if(UseWeapons == 1) inconceivable_event_pending = 1;
		}
#if defined(DR_MULTIPLAYER)
	}
	else {

		// "Inconceivable": a weapons race without a scratch (the decompiled
		// code had || here, so every network race with weapons triggered it,
		// even with the car at 100% damage)
		if(((int)car_setup[player_race_slot].Damage < 3)&&(UseWeapons == 1)) inconceivable_event_pending = 1;
	}
#endif // DR_MULTIPLAYER

	if(race_prize_level != 1){

		race_count_in_series = 0;
	}
	else {

		race_count_in_series++;
	}

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) return;
#endif // DR_MULTIPLAYER

	if((int)job_steroids_result > 0){

		if((car_setup[0].SteroidsJob != 1)||(car_setup[0].SteroidsJob != race_prize_level)){

			job_steroids_result = 0-job_steroids_result;
		}
		else {

			if((int)car_setup[player_race_slot].Damage >= 100) job_steroids_result = 0-job_steroids_result;
		}
	}

	if((int)job_hitman_result > 0){

		// race slot of the hit target (falls back to the wreck count, as in the original)
		hitman_slot = wrecked_count;
		k = -1;
		while(++k < 4){

			if(race_finish_order[4*race_difficulty_idx+k] == job_target_racer_idx) hitman_slot = k;
		}

		if(car_setup[hitman_slot].Damage != 100) job_hitman_result = 0-job_hitman_result;
	}
}

// Single player: the prize money and the money pickups' bonus of the race just run.
static void race_payouts_single(const __BYTE__ * entrants, int player_idx){

	racer_t * 	player_racer;
	racer_t * 	racer;
	int 		n, rate;

	player_racer = &racers_table[player_idx];

	if((rival_max_points(0x14, player_idx) >= (int)player_racer->points)&&(player_crashed_flag == 0)){

		rate = pickup_money_rate(race_difficulty_idx, player_racer->rank);	// (the player's rank sets everybody's rate)

		n = -1;
		while(++n < 4){

			racer = &racers_table[entrants[n]];

			if((race_prize_level != 4)&&(rate != 0)){

				racer->bonus = rate*car_setup[n].MoneyPickups;
				if(n == player_race_slot) race_prize_bonus = racer->bonus;
			}

			if((race_difficulty_idx <= 2)&&(car_setup[n].FinishPosition >= 1)&&(car_setup[n].FinishPosition <= 3)&&(car_setup[n].Damage != 100)){

				racer->bonus += race_prize_table[race_difficulty_idx][car_setup[n].FinishPosition-1];
				if(n == player_race_slot) race_prize_money = race_prize_table[race_difficulty_idx][car_setup[n].FinishPosition-1];
			}

			racer->money += racer->bonus;
			racer->income += racer->bonus;
			if(car_setup[n].FinishPosition == 1) racer->wins++;
		}
	}

	if(rival_max_points(0x14, player_idx) < (int)player_racer->points){

		race_prize_bonus = 0x190*car_setup[player_race_slot].MoneyPickups;
		racers_table[entrants[player_race_slot]].bonus = race_prize_bonus;
	}
}

#if defined(DR_MULTIPLAYER)
// Network race: the chat line about the series, then everybody's pay and points.
static void race_payouts_network(const __BYTE__ * entrants, racer_t * player_racer){

	char 		buffer[0x96];
	racer_t * 	racer;
	__DWORD__ 	mp_money;
	int 		n;

	race_series_idx++;

	if((int)race_series_idx < (int)num_selected_tracks){

		if(car_setup[0].Difficulty != -1){

			strcpy(buffer, "-- ");
			strcat(buffer, track_display_names[mp_track_list[race_series_idx]]);
			strcat(buffer, " race completed. Next race ");
			strcat(buffer, track_display_names[mp_track_list[race_series_idx+1]]);
			strcat(buffer, ".");
		}
		else {

			strcpy(buffer, "-- Multiplayer connection lost!");
		}
	}
	else {

		mp_show_results = 1;
		strcat(strcat(strcpy(buffer, "-- "), player_racer->name), " completed the netgame.");
	}

	dRChatbox_push(buffer, 0);
	dRChatbox_push("", 0);

	race_prize_money = 0;
	race_prize_bonus = 0;

	n = -1;
	while(++n < multiplayer_ranked_count()){	// (the CPU cars earn nothing)

		racer = &racers_table[entrants[n]];
		mp_money = MP_MONEY/50;
		racer->bonus = car_setup[n].MoneyPickups*mp_money;

		if(n == player_race_slot) race_prize_bonus = racer->bonus;

		if(car_setup[n].FinishPosition == 1){

			mp_money = 6*MP_MONEY/20;
			racer->bonus += mp_money;
			if(n == player_race_slot) race_prize_money = mp_money;
			racer->points += 6;
		}

		if(car_setup[n].FinishPosition == 2){

			mp_money = 5*MP_MONEY/20;
			racer->bonus = mp_money;	// (= here, unlike the other places: second place's pickups' money is dropped -- as it always was)
			if(n == player_race_slot) race_prize_money = mp_money;
			racer->points += 4;
		}

		if(car_setup[n].FinishPosition == 3){

			mp_money = 4*MP_MONEY/20;
			racer->bonus += mp_money;
			if(n == player_race_slot) race_prize_money = mp_money;
			racer->points += 2;
		}

		if(car_setup[n].FinishPosition == 4){

			mp_money = 3*MP_MONEY/20;
			racer->bonus += mp_money;
			if(n == player_race_slot) race_prize_money = mp_money;
		}

		racer->money += racer->bonus;
		racer->income += racer->bonus;

		if(car_setup[n].FinishPosition == 1) racer->wins++;
	}
}
#endif // DR_MULTIPLAYER

// After the race: back to the menus -- the sign-up for the next race, or the boss beaten.
static void race_back_to_menus(int player_idx){

	racer_t * 	player_racer;
	__BYTE__ 	position_taken[4];
	int 		n, network_race;

	player_racer = &racers_table[player_idx];

	menu_vesa_screen_alloc();	// Allocate VESA101 Screen
	menu_assets_load_common();

	network_race = 0;
#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) network_race = 1;
#endif // DR_MULTIPLAYER

	if((rival_max_points(0x14, player_idx) >= (int)player_racer->points)||((race_prize_level != 1)||network_race)){

		palette_gradient_apply(
			pal_copper[3*player_racer->color],
			pal_copper[3*player_racer->color+1],
			pal_copper[3*player_racer->color+2]);

		dRally_Sound_load(1, "MEN-MUS.CMF", 2, "MEN-SAM.CMF", 5);
		dRally_Sound_setMusicVolume(msx_volume);
		dRally_Sound_setSampleRate(SOUND_MIX_RATE);
		dRally_Sound_play();
		system_exit_flag_set();
		__VESA101_SETMODE();
		system_game_state_set(0x46, 0);
	}

	palette_menu_load();

	n = -1;
	while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		standings_flow_run();

		if(mp_show_results != 0) multiplayer_menu_setup_apply();
		return;
	}
#endif // DR_MULTIPLAYER

	if(rival_max_points(0x14, player_idx) >= (int)player_racer->points){

		pre_race_transition_sequence_run(0);
		return;
	}

	// the player leads everybody: the next sign-up has the final challenge
	signup_candidates_randomize();

	while(1){

		race_signup_randomize(1);

		if((4 <= race_schedule[3])&&(4 <= race_schedule[4])&&(4 <= race_schedule[5])) break;
	}

	memset(position_taken, 0, 4);

	n = 0;
	while(n < 4){

		car_setup[n].FinishPosition = (rand_watcom106()%4)+1;

		if(position_taken[car_setup[n].FinishPosition-1] == 0){

			position_taken[car_setup[n].FinishPosition-1] = 1;

			if(++n == 4){

				if(race_prize_level == 1){

					// after beating adversary
					game_startup_sequence();

					// Its last fade-out also blacks out the DEATH RALLY logo's colours
					// (0x60..0x7f), which the career screens' fades leave alone, so the
					// logo stayed black from here on (the original's bug); restore them,
					// as pre_race_transition_sequence_run() does after its ending.
					palette_scaled_set(palette_active, 0x60, 0x80, 0x640000);
				}
				else {

					pre_race_transition_sequence_run(0);
					exit_to_next_screen = 1;
				}
			}
		}
	}
}

// PREPARE TO RACE
void race_prepare_to_race_show(int NumCars){

	__BYTE__ 	entrants[4];		// racers_table index of the car in each race slot
	kb_control_t 	saved_kb_control;
	racer_t * 	player_racer;
	int 		player_idx;
	int 		n;


	player_idx = player_racer_idx;
	player_racer = &racers_table[player_idx];

	race_prepare_screen_draw(NumCars, entrants, player_idx);

	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer;
	screen_transition_wide(-1);

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		dRally_Sound_setPosition(0x1e00);
	}
	else {
#endif // DR_MULTIPLAYER
		dRally_Sound_setPosition(0x2800);
#if defined(DR_MULTIPLAYER)
	}
#endif // DR_MULTIPLAYER

	dRally_Sound_setMasterVolume(0x10000);
	VESA101_PRESENTSCREEN();
	__WAIT_5();

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0) race_prepare_network_sync(player_racer, player_idx);
#endif // DR_MULTIPLAYER

	if(multiplayer_in_game != 0){

		network_game_started = 1;
		return;
	}

	LAP_BEST_SEC = 0;
	LAP_BEST_MIN = 0;
	LAP_PREVIOUS_100 = 0;
	LAP_PREVIOUS_SEC = 0;
	LAP_PREVIOUS_MIN = 0;
	lap_best_hundredths = 0;
	race_total_seconds = 0;
	race_total_minutes = 0;
	player_crashed_flag = 0;
	LAP_BEST_100 = 0;

	race_car_setups_fill(NumCars, entrants, player_idx);

	menu_assets_free_common();
	menu_assets_free_gameplay();
	menu_assets_free_race();
	menu_assets_free_race_prep();

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE != 0){

		player_race_slot = player_idx;

		if(CONNECTION_TYPE == 2) system_exit_callback_clear();
	}
#endif // DR_MULTIPLAYER

	// the host's second local player drives with WASD (race_input_capture.c):
	// player 1 on the arrows meanwhile
	saved_kb_control = kb_control;

	if((MULTIPLAYER_ACTIVE != 0)&&(mp_cpu_host != 0)&&(mp_local_count != 0)){

		EXTRA_LOCAL_PLAYER_CAR_IDX[0] = mp_local_racer_idx;
		kb_control.accelerate = DR_SCAN_UP;
		kb_control.brake = DR_SCAN_DOWN;
		kb_control.steer_left = DR_SCAN_LEFT;
		kb_control.steer_right = DR_SCAN_RIGHT;
	}

	race_main(player_race_slot, NumCars);

	EXTRA_LOCAL_PLAYER_CAR_IDX[0] = -1;
	kb_control = saved_kb_control;

#if defined(DR_MULTIPLAYER)
	if((MULTIPLAYER_ACTIVE != 0)&&(CONNECTION_TYPE == 2)) system_exit_callback_set(&mp_net_sync_tick);
#endif // DR_MULTIPLAYER

	post_race_event_type = race_prize_level = car_setup[player_race_slot].FinishPosition;

	race_events_update(NumCars, player_idx);

	if(player_racer->loanshark_type != -1) player_racer->loanshark_counter++;
	new_game_first_race = 0;

	n = -1;
	while(++n < 0x14){

		racers_table[n].spikes = 0;
		racers_table[n].rocket_fuel = 0;
		racers_table[n].sabotage = 0;
		racers_table[n].mines = 0;
	}

	career_progress_gate_update();
	race_prize_bonus = 0;
	race_prize_money = 0;

	n = -1;
	while(++n < 4) racers_table[entrants[n]].bonus = 0;

#if defined(DR_MULTIPLAYER)
	if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
		race_payouts_single(entrants, player_idx);
#if defined(DR_MULTIPLAYER)
	}
	else {

		race_payouts_network(entrants, player_racer);
	}
#endif // DR_MULTIPLAYER

	// the cars' damage back into the racers' records (the player alone when leading everybody)
	if((rival_max_points(0x14, player_idx) < (int)player_racer->points)&&(MULTIPLAYER_ACTIVE == 0)){

		player_racer->damage = car_setup[1].Damage;
		player_racer->races++;
	}
	else {

		n = -1;
		while(++n < NumCars){

			racers_table[entrants[n]].damage = car_setup[n].Damage;
			racers_table[entrants[n]].races++;
		}
	}

	if(MULTIPLAYER_ACTIVE == 0) story_quote_push_all();

	race_back_to_menus(player_idx);
}
