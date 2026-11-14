#include "drally.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"
#include "assets.h"
#include "race_loose_assets.h"



static __DWORD__ max_5(__DWORD__ val){ return (val < 5) ? val : 5; }

void career_assets_load(void){

	racer_t * 	racer_list;
	racer_t * 	player_racer;
	int 		player_idx;


	racer_list = racers_table;
	player_idx = player_racer_idx;
	player_racer = &racer_list[player_idx];
	palette_pulse_scale = 0x64;
	palette_pulse_dir = 0;
	shop_car_anim_frame = 0;
	shop_upgrade_anim_active = 0;
	shop_armor_anim_frame = 0;
	shop_tires_anim_frame = 0;
	shop_engine_anim_frame = 0;
	car_anim_frame = 0;
	shop_section = 5;
	shop_selected_car_idx = max_5(player_racer->car+1);
	VESA101_ScreenBufferA = VESA101_DefaultScreenBufferA = allocateMemory(0x4b000);

	bpk_car_frames[0] = race_loose_frames_alloc(RL_SHOPCAR1+0);
	bpk_car_frames[1] = race_loose_frames_alloc(RL_SHOPCAR1+1);
	bpk_car_frames[2] = race_loose_frames_alloc(RL_SHOPCAR1+2);
	bpk_car_frames[3] = race_loose_frames_alloc(RL_SHOPCAR1+3);
	bpk_car_frames[4] = race_loose_frames_alloc(RL_SHOPCAR1+4);
	bpk_car_frames[5] = race_loose_frames_alloc(RL_SHOPCAR1+5);
	bpk_engine_frames[0] = race_loose_frames_alloc(RL_ENGI1+0);
	bpk_engine_frames[1] = race_loose_frames_alloc(RL_ENGI1+1);
	bpk_engine_frames[2] = race_loose_frames_alloc(RL_ENGI1+2);
	bpk_engine_frames[3] = race_loose_frames_alloc(RL_ENGI1+3);
	bpk_tire_frames[0] = race_loose_frames_alloc(RL_TIRE1+0);
	bpk_tire_frames[1] = race_loose_frames_alloc(RL_TIRE1+1);
	bpk_tire_frames[2] = race_loose_frames_alloc(RL_TIRE1+2);
	bpk_tire_frames[3] = race_loose_frames_alloc(RL_TIRE1+3);
	bpk_armor_frames[0] = race_loose_frames_alloc(RL_ARMOR1+0);
	bpk_armor_frames[1] = race_loose_frames_alloc(RL_ARMOR1+1);
	bpk_armor_frames[2] = race_loose_frames_alloc(RL_ARMOR1+2);
	bpk_armor_frames[3] = race_loose_frames_alloc(RL_ARMOR1+3);
	bpk_repaani = race_loose_frames_alloc(RL_REPAANI);
	bpk_contani = race_loose_frames_alloc(RL_CONTANI);

	bpk_statbas7 = dRally_Assets_loadDecode("MENU.BPA", "statbas7.bpk", 0x5400);
	bpk_statpop4 = dRally_Assets_loadDecode("MENU.BPA", "statpop4.bpk", 0x4b0);
	bpk_f_sma3f = dRally_Assets_loadDecode("MENU.BPA", "f-sma3f.bpk", 0x8f0);
	bpk_carbas2 = dRally_Assets_loadDecode("MENU.BPA", "carbas2.bpk", 0x2400);
	bpk_spons1b = race_loose_image_alloc(RL_SPONS1B);
	bpk_drugdeal = race_loose_image_alloc(RL_DRUGDEAL);
	bpk_event_2 = race_loose_image_alloc(RL_EVENT_2);
	bpk_reaper_x = race_loose_image_alloc(RL_REAPER_X);
	bpk_blacktx1 = dRally_Assets_loadDecode("MENU.BPA", "blacktx1.bpk", 0x2800);
	bpk_blacktx2 = dRally_Assets_loadDecode("MENU.BPA", "blacktx2.bpk", 0x2800);
	bpk_dealer2b = race_loose_image_alloc(RL_DEALER2B);
	bpk_market1e = dRally_Assets_loadDecode("MENU.BPA", "market1e.bpk", 0x1b000);
	bpk_bases4 = dRally_Assets_loadDecode("MENU.BPA", "bases4.bpk", 0xb400);
	bpk_scenecar = dRally_Assets_loadDecode("MENU.BPA", "scenecar.bpk", 0x9000);
	bpk_choo2 = dRally_Assets_loadDecode("MENU.BPA", "choo2.bpk", 0x900);
	bpk_arrows1d = dRally_Assets_loadDecode("MENU.BPA", "arrows1d.bpk", 0x1000);
	bpk_maxi1f = dRally_Assets_loadDecode("MENU.BPA", "maxi1f.bpk", 0x12000);
	bpk_carname = dRally_Assets_loadDecode("MENU.BPA", "carname.bpk", 0x2400);
	bpk_slidmus2 = dRally_Assets_loadDecode("MENU.BPA", "slidmus2.bpk", 0x1020);
	bpk_slidcur3 = dRally_Assets_loadDecode("MENU.BPA", "slidcur3.bpk", 0xf0);
	bpk_volcur2 = dRally_Assets_loadDecode("MENU.BPA", "volcur2.bpk", 0xf0);
	bpk_slidcop2 = dRally_Assets_loadDecode("MENU.BPA", "slidcop2.bpk", 0x1260);
}
