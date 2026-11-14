#include "drally.h"
#include "drally_structs_free.h"
#include "assets.h"
#include "drmemory.h"
#include "race_loose_assets.h"

static __POINTER__ bpk_chattext;
static __POINTER__ bpk_lic_lin1;





// Allocate VESA101 Screen
void menu_vesa_screen_alloc(void){

	VESA101_ACTIVESCREEN_PTR = VESA101_DefaultScreenBuffer = allocateMemory(0x4b000);
}

void menu_assets_load_common(void){

	pal_bgcop = dRally_Assets_loadRaw("MENU.BPA", "bgcop.pal", 0x600);
    pal_copper = dRally_Assets_loadRaw("MENU.BPA", "copper.pal", 0x300);
    pal_carcol = dRally_Assets_loadRaw("MENU.BPA", "carcol.pal", 0x300);

	bpk_15x150 = dRally_Assets_loadDecode("MENU.BPA", "15x150.bpk", 0x8ca);
    bpk_f_big3a = dRally_Assets_loadDecode("MENU.BPA", "f-big3a.bpk", 0x18000);
    bpk_f_sma3a = dRally_Assets_loadDecode("MENU.BPA", "f-sma3a.bpk", 0x6000);
    bpk_f_sma3b = dRally_Assets_loadDecode("MENU.BPA", "f-sma3b.bpk", 0x6000);
    bpk_f_sma3c = dRally_Assets_loadDecode("MENU.BPA", "f-sma3c.bpk", 0x6000);
    bpk_f_med1a = dRally_Assets_loadDecode("MENU.BPA", "f-med1a.bpk", 0x1a28);
    bpk_rank1c = dRally_Assets_loadDecode("MENU.BPA", "rank1c.bpk", 0x516c);
    bpk_resupok1 = dRally_Assets_loadDecode("MENU.BPA", "resupok1.bpk", 0x19a20);
    bpk_mulsbg2 = dRally_Assets_loadDecode("MENU.BPA", "mulsbg2.bpk", 0x2e00);
    bpk_rankinf1 = dRally_Assets_loadDecode("MENU.BPA", "rankinf1.bpk", 0x22e);
    bpk_rankinf2 = dRally_Assets_loadDecode("MENU.BPA", "rankinf2.bpk", 0x71a);
    bpk_rankinf3 = dRally_Assets_loadDecode("MENU.BPA", "rankinf3.bpk", 0x3ba);
    bpk_race_eas = dRally_Assets_loadDecode("MENU.BPA", "race-eas.bpk", 0x3fc0);
    bpk_race_med = dRally_Assets_loadDecode("MENU.BPA", "race-med.bpk", 0x3fc0);
    bpk_race_har = dRally_Assets_loadDecode("MENU.BPA", "race-har.bpk", 0x3fc0);
    bpk_p_name = dRally_Assets_loadDecode("MENU.BPA", "p-name.bpk", 0x71a);
    bpk_p_pist = dRally_Assets_loadDecode("MENU.BPA", "p-pist.bpk", 0x3ba);
    bpk_p_rank = dRally_Assets_loadDecode("MENU.BPA", "p-rank.bpk", 0x22e);
    bpk_pts_easy = dRally_Assets_loadDecode("MENU.BPA", "pts-easy.bpk", 0x2f4);
    bpk_pts_med = dRally_Assets_loadDecode("MENU.BPA", "pts-med.bpk", 0x2f4);
    bpk_pts_hard = dRally_Assets_loadDecode("MENU.BPA", "pts-hard.bpk", 0x2f4);
    bpk_placing = dRally_Assets_loadDecode("MENU.BPA", "placing.bpk", 0x3a64);
    bpk_carres = dRally_Assets_loadDecode("MENU.BPA", "carres.bpk", 0x1e780);
	
    bpk_faces[0] = race_loose_image_alloc(RL_FACE01+0);
    bpk_faces[1] = race_loose_image_alloc(RL_FACE01+1);
    bpk_faces[2] = race_loose_image_alloc(RL_FACE01+2);
    bpk_faces[3] = race_loose_image_alloc(RL_FACE01+3);
    bpk_faces[4] = race_loose_image_alloc(RL_FACE01+4);
    bpk_faces[5] = race_loose_image_alloc(RL_FACE01+5);
    bpk_faces[6] = race_loose_image_alloc(RL_FACE01+6);
    bpk_faces[7] = race_loose_image_alloc(RL_FACE01+7);
    bpk_faces[8] = race_loose_image_alloc(RL_FACE01+8);
    bpk_faces[9] = race_loose_image_alloc(RL_FACE01+9);
    bpk_faces[10] = race_loose_image_alloc(RL_FACE01+10);
    bpk_faces[11] = race_loose_image_alloc(RL_FACE01+11);
    bpk_faces[12] = race_loose_image_alloc(RL_FACE01+12);
    bpk_faces[13] = race_loose_image_alloc(RL_FACE01+13);
    bpk_faces[14] = race_loose_image_alloc(RL_FACE01+14);
    bpk_faces[15] = race_loose_image_alloc(RL_FACE01+15);
    bpk_faces[16] = race_loose_image_alloc(RL_FACE01+16);
    bpk_faces[17] = race_loose_image_alloc(RL_FACE01+17);
    bpk_faces[18] = race_loose_image_alloc(RL_FACE01+18);
    bpk_faces[19] = race_loose_image_alloc(RL_FACE01+19);

    bpk_facexx = race_loose_image_alloc(RL_FACEXX);
    bpk_corn3a = dRally_Assets_loadDecode("MENU.BPA", "corn3a.bpk", 0xa00);
    bpk_corn3b = dRally_Assets_loadDecode("MENU.BPA", "corn3b.bpk", 0xa00);
    VESA101_BACKGROUND = dRally_Assets_loadDecode("MENU.BPA", "menubg5.bpk", 0x4b000);
}

static __POINTER__ trsnap_sheet;	// TRSNAP2M.BPK: the track snapshots, bpk_trsnap_frames[] point into it

void menu_assets_load_gameplay(void){

	__DWORD__ 	n;

	cursor_anim_frame = 0;

	trsnap_sheet = dRally_Assets_loadDecode("MENU.BPA", "trsnap2m.bpk", 0x15*0x3800);

	n = -1;
	while(++n < 0x13) bpk_trsnap_frames[n] = trsnap_sheet+0x3800*n;

	bpk_trsnap_ptr1 = trsnap_sheet+0x3f000;
	bpk_trsnap_ptr2 = trsnap_sheet+0x42800;

	bpk_cursor = dRally_Assets_loadDecode("MENU.BPA", "cursor.bpk", 0x4e20);
	bpk_f_big3b = dRally_Assets_loadDecode("MENU.BPA", "f-big3b.bpk", 0x18000);
	bpk_f_big3d = dRally_Assets_loadDecode("MENU.BPA", "f-big3d.bpk", 0x18000);
	bpk_chatlin1 = dRally_Assets_loadDecode("MENU.BPA", "chatlin1.bpk", 0x1900);
	bpk_chattext = dRally_Assets_loadDecode("MENU.BPA", "chattext.bpk", 0x7530);
	bpk_entertx2 = dRally_Assets_loadDecode("MENU.BPA", "entertx2.bpk", 0x5000);
	bpk_shoptxt1 = dRally_Assets_loadDecode("MENU.BPA", "shoptxt1.bpk", 0x2800);
	bpk_shoptxt2 = dRally_Assets_loadDecode("MENU.BPA", "shoptxt2.bpk", 0x2800);
	bpk_fametxt = dRally_Assets_loadDecode("MENU.BPA", "fametxt.bpk", 0x8700);
	bpk_recotxt = dRally_Assets_loadDecode("MENU.BPA", "recotxt.bpk", 0x2800);
	bpk_recobar = dRally_Assets_loadDecode("MENU.BPA", "recobar.bpk", 0xaa00);
	bpk_lic_lin1 = dRally_Assets_loadDecode("MENU.BPA", "lic-lin1.bpk", 0x111c);
	bpk_facesel1 = dRally_Assets_loadDecode("MENU.BPA", "facesel1.bpk", 0x1b18);
	bpk_facearr1 = dRally_Assets_loadDecode("MENU.BPA", "facearr1.bpk", 0x1100);
	bpk_mseletx1 = dRally_Assets_loadDecode("MENU.BPA", "mseletx1.bpk", 0x2800);
	bpk_trarr1 = dRally_Assets_loadDecode("MENU.BPA", "trarr1.bpk", 0x1500);
}

void menu_assets_load_race_prep(void){

	// buffer for LICENCE3.BPK
    menu_bpa_license3_buf = allocateMemory(0x2463e);

    bpk_escbox = dRally_Assets_loadDecode("MENU.BPA", "badtit.bpk", 0x1b80);
    bpk_badsnap = dRally_Assets_loadDecode("MENU.BPA", "badsnap.bpk", 0xe400);
    bpk_badtit = dRally_Assets_loadDecode("MENU.BPA", "escbox.bpk", 0x2eb8);
    bpk_prep4 = dRally_Assets_loadDecode("MENU.BPA", "prep4.bpk", 0x8700);
    bpk_signline = dRally_Assets_loadDecode("MENU.BPA", "signline.bpk", 0x110);
    bpk_prepw1 = dRally_Assets_loadDecode("MENU.BPA", "prepw1.bpk", 0xf0d2); 
}

void menu_assets_free_common(void){

	printf("[dRally.Clean] menu_assets_free_common\n");

	dRMemory_free(bpk_corn3b);
	dRMemory_free(bpk_corn3a);
	dRMemory_free(pal_copper);
	dRMemory_free(pal_carcol);
	dRMemory_free(pal_bgcop);
	dRMemory_free(VESA101_ACTIVESCREEN_PTR);
	dRMemory_free(bpk_15x150);
	dRMemory_free(VESA101_BACKGROUND);
	dRMemory_free(bpk_f_big3a);
	dRMemory_free(bpk_f_sma3b);
	dRMemory_free(bpk_f_sma3c);
	dRMemory_free(bpk_f_sma3a);
	dRMemory_free(bpk_f_med1a);
	dRMemory_free(bpk_mulsbg2);
	dRMemory_free(bpk_rank1c);
	dRMemory_free(bpk_resupok1);
	dRMemory_free(bpk_rankinf1);
	dRMemory_free(bpk_rankinf2);
	dRMemory_free(bpk_rankinf3);
	dRMemory_free(bpk_race_eas);
	dRMemory_free(bpk_race_med);
	dRMemory_free(bpk_race_har);
	dRMemory_free(bpk_p_name);
	dRMemory_free(bpk_p_pist);
	dRMemory_free(bpk_p_rank);
	dRMemory_free(bpk_pts_easy);
	dRMemory_free(bpk_pts_med);
	dRMemory_free(bpk_pts_hard);
	dRMemory_free(bpk_placing);
	dRMemory_free(bpk_carres);
	dRMemory_free(bpk_faces[0]);
	dRMemory_free(bpk_faces[1]);
	dRMemory_free(bpk_faces[2]);
	dRMemory_free(bpk_faces[3]);
	dRMemory_free(bpk_faces[4]);
	dRMemory_free(bpk_faces[5]);
	dRMemory_free(bpk_faces[6]);
	dRMemory_free(bpk_faces[7]);
	dRMemory_free(bpk_faces[8]);
	dRMemory_free(bpk_faces[9]);
	dRMemory_free(bpk_faces[10]);
	dRMemory_free(bpk_faces[11]);
	dRMemory_free(bpk_faces[12]);
	dRMemory_free(bpk_faces[13]);
	dRMemory_free(bpk_faces[14]);
	dRMemory_free(bpk_faces[15]);
	dRMemory_free(bpk_faces[16]);
	dRMemory_free(bpk_faces[17]);
	dRMemory_free(bpk_faces[18]);
	dRMemory_free(bpk_faces[19]);
	dRMemory_free(bpk_facexx);
}

void menu_assets_free_gameplay(void){


	printf("[dRally.Clean] menu_assets_free_gameplay\n");

	dRMemory_free(bpk_chattext);
	dRMemory_free(bpk_facesel1);
	dRMemory_free(bpk_facearr1);
	dRMemory_free(bpk_entertx2);
	dRMemory_free(bpk_shoptxt1);
	dRMemory_free(bpk_shoptxt2);
	dRMemory_free(bpk_fametxt);
	dRMemory_free(bpk_recotxt);
	dRMemory_free(bpk_recobar);
	dRMemory_free(bpk_lic_lin1);
	dRMemory_free(bpk_chatlin1);
	dRMemory_free(bpk_cursor);
	dRMemory_free(bpk_f_big3d);
	dRMemory_free(bpk_f_big3b);
	dRMemory_free(bpk_mseletx1);
	dRMemory_free(bpk_trarr1);

	dRMemory_free(trsnap_sheet);
}

void menu_assets_free_race(void){

	printf("[dRally.Clean] menu_assets_free_race\n");

	dRMemory_free(VESA101_ScreenBufferA);
	dRMemory_free(bpk_statbas7);
	dRMemory_free(bpk_statpop4);
	dRMemory_free(bpk_f_sma3f);
	dRMemory_free(bpk_choo2);
	dRMemory_free(bpk_arrows1d);
	dRMemory_free(bpk_maxi1f);
	dRMemory_free(bpk_scenecar);
	dRMemory_free(bpk_car_frames[0]);
	dRMemory_free(bpk_car_frames[1]);
	dRMemory_free(bpk_car_frames[2]);
	dRMemory_free(bpk_car_frames[3]);
	dRMemory_free(bpk_car_frames[4]);
	dRMemory_free(bpk_car_frames[5]);
	dRMemory_free(bpk_engine_frames[0]);
	dRMemory_free(bpk_engine_frames[1]);
	dRMemory_free(bpk_engine_frames[2]);
	dRMemory_free(bpk_engine_frames[3]);
	dRMemory_free(bpk_tire_frames[0]);
	dRMemory_free(bpk_tire_frames[1]);
	dRMemory_free(bpk_tire_frames[2]);
	dRMemory_free(bpk_tire_frames[3]);
	dRMemory_free(bpk_armor_frames[0]);
	dRMemory_free(bpk_armor_frames[1]);
	dRMemory_free(bpk_armor_frames[2]);
	dRMemory_free(bpk_armor_frames[3]);
	dRMemory_free(bpk_repaani);
	dRMemory_free(bpk_contani);
	dRMemory_free(bpk_drugdeal);
	dRMemory_free(bpk_spons1b);
	dRMemory_free(bpk_event_2);
	dRMemory_free(bpk_reaper_x);
	dRMemory_free(bpk_volcur2);
	dRMemory_free(bpk_slidcur3);
	dRMemory_free(bpk_slidcop2);
	dRMemory_free(bpk_slidmus2);
	dRMemory_free(bpk_carname);
	dRMemory_free(bpk_carbas2);
	dRMemory_free(bpk_bases4);
	dRMemory_free(bpk_market1e);
	dRMemory_free(bpk_dealer2b);
	dRMemory_free(bpk_blacktx1);
	dRMemory_free(bpk_blacktx2);
}

void menu_assets_free_race_prep(void){

	printf("[dRally.Clean] menu_assets_free_race_prep\n");

	dRMemory_free(bpk_escbox);
	dRMemory_free(bpk_badsnap);
	dRMemory_free(bpk_badtit);
	dRMemory_free(bpk_signline);
	dRMemory_free(bpk_prep4);
	dRMemory_free(menu_bpa_license3_buf);
	dRMemory_free(bpk_prepw1);
}
