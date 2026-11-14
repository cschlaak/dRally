#include "drally.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"
#include "watcom106.h"



static const __DWORD__ car_engine_speeds[6][5] = {
	[0] = {  55,  60,   0,   0,   0 },
	[1] = {  65,  70,  75,   0,   0 },
	[2] = {  80,  85,  90,   0,   0 },
	[3] = {  95, 100, 105, 110,   0 },
	[4] = { 115, 120, 125, 130,   0 },
	[5] = { 140, 145, 150, 155, 160 }
};

static int panel_text_center_offset(int props, const char * text){ return (int)(96-getTextWidth(props, text))/2; }
static int panel_text_center_offset_body(const char * text){ return panel_text_center_offset(FONTPROPS02, text); }
static int panel_text_center_offset_heading(const char * text){ return panel_text_center_offset(FONTPROPS03, text); }

static void panel_upgrade_segments_draw(int segment_count, int dstx, int dsty, int show_installed){

	int 	pixel_x, pixel_y, segment_index;

	show_installed = !show_installed;
	segment_index = -1;
	while(++segment_index < segment_count){

		pixel_y = -1;
		while(++pixel_y < 10){

			pixel_x = -1;
			while(++pixel_x < 20) VESA101_ACTIVESCREEN_PTR[MENU_XY(dstx+23*segment_index+pixel_x, dsty+pixel_y)] = bpk_statpop4[200*(4*show_installed+segment_index*!show_installed)+20*pixel_y+pixel_x];
		}
	}
}

static void panel_upgrades_draw(int upgrades_max, int upgrades_installed, int dstx, int dsty){ 
	
	panel_upgrade_segments_draw(upgrades_max, dstx, dsty, 0);
	panel_upgrade_segments_draw(upgrades_installed, dstx, dsty, 1); 
}

// SHOP, MARKET, RACE SIGN UP RIGHT PANEL
void panel_player_status_draw(void){

	char 		value_text[20];
	char 		label_text[20];
	const int panel_x = 544;
	const int panel_y = 125;
	const int panel_width = 96;
	const int panel_height = 224;
	const int screen_row_stride = MENU_W;
	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;
	const cardata_t * 	player_car_data;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	player_car_data = &car_data_table[player_racer->car];

	// PANEL BG
	for (int row_index = 0; row_index < panel_height; row_index++) {
		for (int col_index = 0; col_index < panel_width; col_index++) {
			VESA101_ACTIVESCREEN_PTR[screen_row_stride*(panel_y+row_index)+(panel_x+col_index)] = bpk_statbas7[panel_width*row_index+col_index];
		}
	}

	// MY CAR
	for (int row_index = 0; row_index < 64; row_index++) {
		for (int col_index = 0; col_index < panel_width; col_index++) {
			VESA101_ACTIVESCREEN_PTR[screen_row_stride*(row_index+141)+(col_index+panel_x)] = bpk_scenecar[0x1800*player_racer->car+panel_width*row_index+col_index];
		}
	}

	strupr_watcom106(strcpy(label_text, player_racer->name));
	font_print_at_xy(FONT_MED1A, label_text, 640-96+panel_text_center_offset_heading(label_text), 126);

	if(player_racer->money > 9999999) player_racer->money = 9999999;

	itoa_watcom106(player_racer->money, value_text, 0xa);
	strcat(strcpy(label_text, "$"), value_text);
	font_print_at_xy(FONT_SMA3A, label_text, 640-96+panel_text_center_offset_body(label_text), 205);

	itoa_watcom106(car_engine_speeds[player_racer->car][player_racer->engine], value_text, 0xa);
	strcat(strcpy(label_text, (strlen(value_text) == 2) ? " " : ""), value_text);
	font_print_at_xy(FONT_MED1A, label_text, 640-96+64, 319);

	itoa_watcom106(player_racer->rank, value_text, 0xa);
	strcat(strcpy(label_text, (strlen(value_text) == 1) ? " #" : "#"), value_text);
	font_print_at_xy(FONT_MED1A, label_text, 640-96+64, 334);

	for (int row_index = 0; row_index < 5; row_index++) {
		memset(VESA101_ACTIVESCREEN_PTR+screen_row_stride*(306+row_index)+548, 0x3f, (44*player_racer->damage+99)/100);
	}

	itoa_watcom106(player_racer->damage, label_text, 0xa);
	font_print_at_xy(FONT_SMA3A, label_text, 640-96+79-getTextWidth(FONTPROPS02, label_text), 302);

	panel_upgrades_draw(player_car_data->n_engine_upgrades, player_racer->engine, 547, 233);
	panel_upgrades_draw(player_car_data->n_tire_upgrades, player_racer->tires, 547, 257);
	panel_upgrades_draw(player_car_data->n_armor_upgrades, player_racer->armor, 547, 281);
}
