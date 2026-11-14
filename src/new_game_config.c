#include "drally.h"
#include "watcom106.h"
#include "drally_structs_free.h"

#define NEWGAME_INI_FILE_NAME "NEWGAME.INI"

#define NEWGAME_INI_KEY_CAR    "CAR"
#define NEWGAME_INI_KEY_MONEY  "MONEY"
#define NEWGAME_INI_KEY_POINTS "POINTS"

// Same starting values racers_roster_initialize.c always hardcoded before
// this file existed -- kept here so "the setting is absent/invalid" and
// "the game's original default" are visibly the same thing.
#define NEWGAME_DEFAULT_CAR    0		// Vagabond
#define NEWGAME_DEFAULT_MONEY  495
#define NEWGAME_DEFAULT_POINTS 0

// panel_player_status.c already clamps player_racer->money to this for
// display every frame; match it here so a config value can't claim a
// starting fortune the HUD immediately disagrees with.
#define NEWGAME_MONEY_MAX      9999999
#define NEWGAME_MONEY_MIN      (-NEWGAME_MONEY_MAX)

// No display cap exists for points in the original game (unlike money); just
// keep it non-negative, matching how the 19 AI racers' own points always are.
#define NEWGAME_POINTS_MIN     0
#define NEWGAME_POINTS_MAX     9999999



static int match_car_name(const char * upper_value){

	char 	car_name[12];
	int 	n;

	n = -1;
	while(++n < 6){

		strcpy(car_name, car_data_table[n].name);
		if(strcmp(strupr_watcom106(car_name), upper_value) == 0) return n;
	}

	return -1;
}

// atoi()/strtol() can't tell "0" apart from garbage that also parses as 0,
// so require the value to actually look like an (optionally signed) integer
// before trusting it.
static int looks_like_int(const char * s){

	int 	n;

	if((s == (char *)0)||(s[0] == 0)) return 0;

	n = ((s[0] == '-')||(s[0] == '+')) ? 1 : 0;
	if(s[n] == 0) return 0;

	while(s[n]){

		if(!isdigit((unsigned char)s[n])) return 0;
		n++;
	}

	return 1;
}

static int clamp_int(int value, int min_value, int max_value){

	if(value < min_value) return min_value;
	if(value > max_value) return max_value;
	return value;
}

/*
	Reads the optional NEWGAME.INI file -- looked up the same way, and with
	the same "missing file is fine" convention, as CDROM.INI (see
	cdrom_ini_read.c) -- to customize what a brand new career starts with.

	Recognized "KEY=value" lines (any subset, any order; unrecognized keys
	are ignored so the file stays forward-compatible):

		CAR=<name>       one of Vagabond, Dervish, Sentinel, Shrieker,
		                 Wraith, Deliverator (case-insensitive), matched
		                 against car_data_table[].name
		MONEY=<amount>   starting cash, clamped to +/-9999999
		POINTS=<amount>  starting championship points, clamped to >= 0

	(points, not rank, because rank is purely a display value that
	rankings_assign_positions() rebuilds from every racer's points on the
	next standings recompute -- setting rank directly would only hold
	until then. The 19 AI racers start with 2..100 points, so aim there to
	land at a particular starting rank.)

	Blank lines and lines starting with '#' or ';' are ignored, so the file
	can carry comments.

	*car, *money and *points are always set -- to the game's original
	defaults if NEWGAME.INI is missing, or for any setting it doesn't name
	or names invalidly.
*/
void new_game_config_read(int * car, int * money, int * points){

	FILE *	fd;
	char 	line[0x40];
	char 	key[0x40];
	char 	value[0x40];
	char *	eq;
	int 	n;

	*car = NEWGAME_DEFAULT_CAR;
	*money = NEWGAME_DEFAULT_MONEY;
	*points = NEWGAME_DEFAULT_POINTS;

	if(!(fd = strupr_fopen(NEWGAME_INI_FILE_NAME, "rb"))) return;

	while(fgets(line, sizeof(line), fd)){

		str_trim_inplace(line);
		if((line[0] == 0)||(line[0] == '#')||(line[0] == ';')) continue;

		if((eq = strchr(line, '=')) == (char *)0) continue;

		*eq = 0;
		strcpy(key, line);
		strcpy(value, eq+1);
		str_trim_inplace(key);
		str_trim_inplace(value);
		strupr_watcom106(key);

		if(strcmp(key, NEWGAME_INI_KEY_CAR) == 0){

			if((n = match_car_name(strupr_watcom106(value))) >= 0) *car = n;
			else printf("[%s] Unknown car \"%s\" for %s=, using the default car instead.\n", NEWGAME_INI_FILE_NAME, value, NEWGAME_INI_KEY_CAR);
		}
		else if(strcmp(key, NEWGAME_INI_KEY_MONEY) == 0){

			if(looks_like_int(value)) *money = clamp_int(atoi(value), NEWGAME_MONEY_MIN, NEWGAME_MONEY_MAX);
			else printf("[%s] Invalid amount \"%s\" for %s=, using the default starting cash instead.\n", NEWGAME_INI_FILE_NAME, value, NEWGAME_INI_KEY_MONEY);
		}
		else if(strcmp(key, NEWGAME_INI_KEY_POINTS) == 0){

			if(looks_like_int(value)) *points = clamp_int(atoi(value), NEWGAME_POINTS_MIN, NEWGAME_POINTS_MAX);
			else printf("[%s] Invalid amount \"%s\" for %s=, using the default starting points instead.\n", NEWGAME_INI_FILE_NAME, value, NEWGAME_INI_KEY_POINTS);
		}
	}

	fclose(fd);
}
