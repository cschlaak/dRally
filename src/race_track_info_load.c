#include "drally.h"
#include "drally_structs_free.h"
#include "race_loose_assets.h"

#pragma pack(1)
typedef struct tr_startup_s {
	__DWORD__ 		x;
	__DWORD__ 		y;
	__DWORD__ 		rot;
} tr_startup_t;

typedef struct tr_powerup_s {
	__DWORD__ 		x;
	__DWORD__ 		y;
} tr_powerup_t;

typedef struct tr_spectator_s {
	__DWORD__ 		x;
	__DWORD__ 		y;
	__DWORD__ 		type;
	__DWORD__ 		rot;
} tr_spectator_t;

typedef struct tr_inf_s {
	__DWORD__			w;
	__DWORD__			h;
	__DWORD__			unk0;
	tr_startup_t	startups[4];
	tr_powerup_t	powerups[16];
	tr_spectator_t	spectators[20];
} tr_inf_t;


#define SPECTATORS spectators

void race_track_info_load(void){

	tr_inf_t * 		track_info;
	car_state_t * 	start_positions;
	const int startup_count = 4;
	const int powerup_count = 16;
	const int spectator_count = 20;


	start_positions = racers;
	track_info = (tr_inf_t *)bpk_entry_temp_buf;
	strcat(strcpy(TRX_BPA, track_name), ".BPA");
	race_loose_read(RL_TRACK_INF, (__POINTER__)track_info, sizeof(tr_inf_t));

	track_info->w = SDL_Swap32LE(track_info->w);
	track_info->h = SDL_Swap32LE(track_info->h);
	track_info->unk0 = SDL_Swap32LE(track_info->unk0);
	for (int startup_index = 0; startup_index < startup_count; startup_index++) {
		tr_startup_t* startup = &track_info->startups[startup_index];
		startup->x = SDL_Swap32LE(startup->x);
		startup->y = SDL_Swap32LE(startup->y);
		startup->rot = SDL_Swap32LE(startup->rot);
	}
	for (int powerup_index = 0; powerup_index < powerup_count; powerup_index++) {
		tr_powerup_t* powerup = &track_info->powerups[powerup_index];
		powerup->x = SDL_Swap32LE(powerup->x);
		powerup->y = SDL_Swap32LE(powerup->y);
	}
	for (int spectator_index = 0; spectator_index < spectator_count; spectator_index++) {
		tr_spectator_t* spectator = &track_info->spectators[spectator_index];
		spectator->x = SDL_Swap32LE(spectator->x);
		spectator->y = SDL_Swap32LE(spectator->y);
		spectator->type = SDL_Swap32LE(spectator->type);
		spectator->rot = SDL_Swap32LE(spectator->rot);
	}

	TRX_WIDTH = track_info->w;
	TRX_HEIGHT = track_info->h;
	track_lap_cells = track_info->unk0;

	for (int startup_index = 0; startup_index < startup_count; startup_index++) {

		start_positions[startup_index].ImgIndex = track_info->startups[startup_index].rot;
		start_positions[startup_index].XLocation = (float)track_info->startups[startup_index].x;
		start_positions[startup_index].YLocation = (float)track_info->startups[startup_index].y;
	}

	for (int powerup_index = 0; powerup_index < powerup_count; powerup_index++) {

		PICKUP_SLOT(powerup_index).x = track_info->powerups[powerup_index].x;
		PICKUP_SLOT(powerup_index).y = track_info->powerups[powerup_index].y;
	}

	for (int spectator_index = 0; spectator_index < spectator_count; spectator_index++) {

		SPECTATORS[spectator_index].x 		= track_info->spectators[spectator_index].x;
		SPECTATORS[spectator_index].y 		= track_info->spectators[spectator_index].y;
		SPECTATORS[spectator_index].type 		= track_info->spectators[spectator_index].type;
		SPECTATORS[spectator_index].z_mov 	= 0;
		SPECTATORS[spectator_index].rot 		= track_info->spectators[spectator_index].rot;
		SPECTATORS[spectator_index].frame 	= 0;
		SPECTATORS[spectator_index].dead 		= 0;
		SPECTATORS[spectator_index].timestamp	= 0;
	}

	TRX_WIDTH_QTR = TRX_WIDTH>>2;
	TRX_HEIGHT_QTR = TRX_HEIGHT>>2;
}
