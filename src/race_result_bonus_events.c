#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"

typedef struct event_s {
	const char80 	common[10];
	const char80 	spcf[6];
	int 			spcf_i;
	int 			rewards[6];
} event_t;


static event_t * streak = &(event_t){
	.common = {
		[0] = "",
		[1] = "",
		[2] = "[Not too shabby, driver.",
		[3] = "",
		[4] = "[Your wild winning streak has earned",
		[5] = "", // <--
		[6] = "get cocky, those other wannabe",
		[7] = "victory hounds are going to zero",
		[8] = "right into your blazing taillights.",
		[9] = "And they want to get you bad."
	},
	.spcf = {
		[0] = "[you an extra 600 bucks.{ But don't",
		[1] = "[you an extra 1,000 bucks.{ But don't",
		[2] = "[you an extra 2,000 bucks.{ But don't",
		[3] = "[you an extra 3,000 bucks.{ But don't",
		[4] = "[you an extra 4,000 bucks.{ But don't",
		[5] = "[you an extra 5,000 bucks.{ But don't"
	},
	.spcf_i = 5,
	.rewards = { 600, 1000, 2000, 3000, 4000, 5000 }
};

static event_t * reaper = &(event_t){
	.common = {
		[0] = "",
		[1] = "",
		[2] = "[I am one grateful reaper, driver.",
		[3] = "",
		[4] = "[More car corpses{ for my domain. You",
		[5] = "are my sweetest minion. Your dead-",
		[6] = "serious dedication has earned you",
		[7] = "a parking space among my horsemen.",
		[8] = "", // <--
		[9] = "powered serial-auto-killer."
	},
	.spcf = {
		[0] = "[A bonus of $600 to you{, horse-",
		[1] = "[A bonus of $1,000 to you{, horse-",
		[2] = "[A bonus of $2,000 to you{, horse-",
		[3] = "[A bonus of $3,000 to you{, horse-",
		[4] = "[A bonus of $4,000 to you{, horse-",
		[5] = "[A bonus of $5,000 to you{, horse-"
	},
	.spcf_i = 8,
	.rewards = { 600, 1000, 2000, 3000, 4000, 5000 }
};

static event_t * inconceivable = &(event_t){
	.common = {
		[0] = "",
		[1] = "",
		[2] = "[Inconceivable, driver!",
		[3] = "",
		[4] = "It was a snowball's chance in hell.",
		[5] = "Through that blitzkrieg battle, and",
		[6] = "[not a shadow of a scratch on your",
		[7] = "[paint job.{ My bet was on you, and",
		[8] = "it paid me back big time. Here, [your",
		[9] = "" // <--
	},
	.spcf = {
		[0] = "[share{, [$350{. Go knock yourself out.",
		[1] = "[share{, [$750{. Go knock yourself out.",
		[2] = "[share{, [$1,500{. Go knock yourself out.",
		[3] = "[share, [$3,000{. Go knock yourself out.",
		[4] = "[share, [$4,500{. Go knock yourself out.",
		[5] = "[share, [$6,000{. Go knock yourself out."
	},
	.spcf_i = 9,
	.rewards = { 350, 750, 1500, 3000, 4500, 6000 }
};



static void render_bonus_event(event_t * event_data, __POINTER__ portrait){

	const int portrait_width = 104;
	const int portrait_height = 128;
	const int screen_row_stride = MENU_W;
	__BYTE__ 	pixel;
	racer_t * 	player_racer;
	int 		player_idx;

	player_idx = player_racer_idx;
	player_racer = &racers_table[player_idx];
	ui_dialog_frame_draw(33, 131, 482, 230, 1);

	for (int row_index = 0; row_index < portrait_height; row_index++) {
		for (int col_index = 0; col_index < portrait_width; col_index++) {
			if((pixel = portrait[portrait_width*row_index+col_index]) != 0) {
				VESA101_ACTIVESCREEN_PTR[screen_row_stride*(168+row_index)+(45+col_index)] = pixel;
			}
		}
	}

	player_racer->money += event_data->rewards[player_racer->car];

	for (int line_index = 0; line_index < 10; line_index++) {
		VESA101_16X16_FORMAT_PRINT((event_data->spcf_i == line_index)?event_data->spcf[player_racer->car]:event_data->common[line_index], 161, 136+16*line_index);
		}

	font_print_at_xy(FONT_BIG3A, "CONTINUE", 192, 316);
}

// WINNING STREAK
void race_result_winning_streak_show(void){ render_bonus_event(streak, bpk_spons1b); }

// REAPER
void race_result_reaper_show(void){ render_bonus_event(reaper, bpk_reaper_x); }

// INCONCEIVABLE
void race_result_inconceivable_show(void){ render_bonus_event(inconceivable, bpk_event_2); }
