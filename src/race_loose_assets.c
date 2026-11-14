#include "drally.h"
#include "drmemory.h"
#include "gif_indexed_decode.h"
#include "race_loose_assets.h"



#define ENGINE		"ENGINE.BPA"
#define IBFILES		"IBFILES.BPA"
#define MENU		"MENU.BPA"
#define SCALED		LOOSE_SCALED

const race_loose_asset_t race_loose_assets[RL_COUNT] = {
	// archive, entry, kind, flags, classic w, h (of one frame), frames[, each frame's encoded size]
	[RL_KUPLA]		= { ENGINE, "KUPLA.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_PICKUP]		= { ENGINE, "PICKUP.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_SEDAN]		= { ENGINE, "SEDAN.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_CAMARO]		= { ENGINE, "CAMARO.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_PORCHE]		= { ENGINE, "PORCHE.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_LOTUS]		= { ENGINE, "LOTUS.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_SPECIAL]	= { ENGINE, "SPECIAL.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_KUPLA_S]	= { ENGINE, "KUPLA-S.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_PICKUP_S]	= { ENGINE, "PICKUP-S.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_SEDAN_S]	= { ENGINE, "SEDAN-S.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_CAMARO_S]	= { ENGINE, "CAMARO-S.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_PORCHE_S]	= { ENGINE, "PORCHE-S.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_LOTUS_S]	= { ENGINE, "LOTUS-S.BPK",	LOOSE_FRAMES, SCALED, 40, 40, 96 },
	[RL_MINES1A]	= { ENGINE, "MINES1A.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 5 },
	[RL_BLOWI]		= { ENGINE, "BLOWI.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 6 },
	[RL_FLAME1]		= { ENGINE, "FLAME1.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 48 },
	[RL_FLAME2]		= { ENGINE, "FLAME2.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 48 },
	[RL_FLAME3]		= { ENGINE, "FLAME3.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 48 },
	[RL_FLAME4]		= { ENGINE, "FLAME4.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 48 },
	[RL_FLAME5]		= { ENGINE, "FLAME5.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 48 },
	[RL_FLAME6]		= { ENGINE, "FLAME6.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 48 },
	[RL_SHOTS]		= { ENGINE, "SHOTS.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 18 },
	[RL_OBSTACLE]	= { ENGINE, "OBSTACLE.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 8 },	// pickups, painted 1:1 into TRX_IMA
	[RL_OBST_REV]	= { ENGINE, "OBST_REV.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 8 },	// ... on a reversed track
	[RL_PEDESTR]	= { ENGINE, "PEDESTR.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 36 },
	[RL_SPLAT3]		= { ENGINE, "SPLAT3.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 8 },
	[RL_SPLAT4]		= { ENGINE, "SPLAT4.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 8 },
	[RL_ROCKET1]	= { ENGINE, "ROCKET1.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 24 },
	[RL_ROCKET2]	= { ENGINE, "ROCKET2.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 24 },
	[RL_BURN1A]		= { ENGINE, "BURN1A.BPK",	LOOSE_FRAMES, SCALED, 16, 16, 8 },
	[RL_SMOKE]		= { ENGINE, "SMOKE.BPK",	LOOSE_FRAMES, SCALED, 8, 8, 3 },
	[RL_GEN_FLA]	= { ENGINE, "GEN-FLA.BPK",	LOOSE_FRAMES, SCALED, 80, 60, 64 },	// finish flag
	[RL_GEN_LAM]	= { ENGINE, "GEN-LAM.BPK",	LOOSE_FRAMES, SCALED, 80, 60, 3 },	// start lights
	[RL_GEN_MES]	= { ENGINE, "GEN-MES.BPK",	LOOSE_IMAGE, SCALED, 204, 76, 1 },	// pause/race-over message box
	[RL_KEYCOM3]	= { ENGINE, "KEYCOM3.BPK",	LOOSE_IMAGE, SCALED, 320, 200, 1 },	// F1 info screens
	[RL_INFO2]		= { ENGINE, "INFO2.BPK",	LOOSE_IMAGE, SCALED, 320, 200, 1 },
	[RL_VARJO_TAB]	= { ENGINE, "VARJO.TAB",	LOOSE_RAW, 0, 0, 0, 0 },

	[RL_DAM_KUP]	= { IBFILES, "DAM-KUP.BPK",	LOOSE_FRAMES, SCALED, 64, 21, 24 },	// 6 frames for each of 4 race slots
	[RL_DAM_PIC]	= { IBFILES, "DAM-PIC.BPK",	LOOSE_FRAMES, SCALED, 64, 21, 24 },
	[RL_DAM_SED]	= { IBFILES, "DAM-SED.BPK",	LOOSE_FRAMES, SCALED, 64, 21, 24 },
	[RL_DAM_CAM]	= { IBFILES, "DAM-CAM.BPK",	LOOSE_FRAMES, SCALED, 64, 21, 24 },
	[RL_DAM_POR]	= { IBFILES, "DAM-POR.BPK",	LOOSE_FRAMES, SCALED, 64, 21, 24 },
	[RL_DAM_LOT]	= { IBFILES, "DAM-LOT.BPK",	LOOSE_FRAMES, SCALED, 64, 21, 24 },
	[RL_SMALLBAR]	= { IBFILES, "SMALLBAR.BPK",	LOOSE_FRAMES, SCALED, 64, 32, 8 },	// 4 race slots, with and without weapons
	[RL_BIGNUM6]	= { IBFILES, "BIGNUM6.BPK",	LOOSE_FRAMES, SCALED, 8, 10, 10 },	// (an 11th frame in the classic file is never used)
	[RL_SMALFO4A]	= { IBFILES, "SMALFO4A.BPK",	LOOSE_FRAMES, SCALED, 6, 6, 64 },	// the race font
	[RL_OWN_NUM1]	= { IBFILES, "OWN-NUM1.BPK",	LOOSE_FRAMES, SCALED, 32, 32, 22 },
	[RL_OTH_NUM1]	= { IBFILES, "OTH-NUM1.BPK",	LOOSE_FRAMES, SCALED, 24, 24, 22 },
	[RL_POSNUM2]	= { IBFILES, "POSNUM2.BPK",	LOOSE_IMAGE, 0, 16, 16, 1 },		// never drawn; its buffer stays classic (bss.c)
	[RL_RASTI1]		= { IBFILES, "RASTI1.BPK",	LOOSE_IMAGE, SCALED, 64, 32, 1 },
	[RL_GOALNUM2]	= { IBFILES, "GOALNUM2.BPK",	LOOSE_IMAGE, SCALED, 22, 28, 1 },
	[RL_SIDEBOM1]	= { IBFILES, "SIDEBOM1.BPK",	LOOSE_IMAGE, SCALED, 8, 6, 1 },
	[RL_DAMSLID]	= { IBFILES, "DAMSLID.BPK",	LOOSE_IMAGE, SCALED, 64, 9, 1 },
	[RL_BOARDS]		= { IBFILES, "BOARDS.BPK",	LOOSE_IMAGE, SCALED, 64, 960, 1 },	// all side panel variants, picked by offset

	[RL_FACE01+0]	= { MENU, "FACE01.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },	// racer_t.face = n
	[RL_FACE01+1]	= { MENU, "FACE02.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+2]	= { MENU, "FACE03.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+3]	= { MENU, "FACE04.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+4]	= { MENU, "FACE05.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+5]	= { MENU, "FACE06.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+6]	= { MENU, "FACE07.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+7]	= { MENU, "FACE08.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+8]	= { MENU, "FACE09.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+9]	= { MENU, "FACE10.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+10]	= { MENU, "FACE11.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+11]	= { MENU, "FACE12.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+12]	= { MENU, "FACE13.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+13]	= { MENU, "FACE14.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+14]	= { MENU, "FACE15.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+15]	= { MENU, "FACE16.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+16]	= { MENU, "FACE17.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+17]	= { MENU, "FACE18.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+18]	= { MENU, "FACE19.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACE01+19]	= { MENU, "FACE20.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },
	[RL_FACEXX]	= { MENU, "FACEXX.BPK",	LOOSE_IMAGE, 0, 64, 64, 1 },	// the empty place in a roster
	[RL_REAPER_X]	= { MENU, "REAPER_X.BPK",	LOOSE_IMAGE, 0, 104, 128, 1 },	// the post-race events' pictures
	[RL_EVENT_2]	= { MENU, "EVENT_2.BPK",	LOOSE_IMAGE, 0, 104, 128, 1 },
	[RL_SPONS1B]	= { MENU, "SPONS1B.BPK",	LOOSE_IMAGE, 0, 104, 128, 1 },
	[RL_DRUGDEAL]	= { MENU, "DRUGDEAL.BPK",	LOOSE_IMAGE, 0, 104, 128, 1 },
	[RL_DEALER2B]	= { MENU, "DEALER2B.BPK",	LOOSE_IMAGE, 0, 96, 96, 1 },	// the black market's dealer
	[RL_TSHAPE01+0]	= { MENU, "TSHAPE01.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },	// track maps, 0 = transparent
	[RL_TSHAPE01+1]	= { MENU, "TSHAPE02.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+2]	= { MENU, "TSHAPE03.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+3]	= { MENU, "TSHAPE04.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+4]	= { MENU, "TSHAPE05.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+5]	= { MENU, "TSHAPE06.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+6]	= { MENU, "TSHAPE07.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+7]	= { MENU, "TSHAPE08.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+8]	= { MENU, "TSHAPE09.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+9]	= { MENU, "TSHAPE10.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+10]	= { MENU, "TSHAPE11.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+11]	= { MENU, "TSHAPE12.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+12]	= { MENU, "TSHAPE13.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+13]	= { MENU, "TSHAPE14.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+14]	= { MENU, "TSHAPE15.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+15]	= { MENU, "TSHAPE16.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+16]	= { MENU, "TSHAPE17.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+17]	= { MENU, "TSHAPE18.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_TSHAPE01+18]	= { MENU, "TSHAPE19.BPK",	LOOSE_IMAGE, 0, 360, 274, 1 },
	[RL_ENGI1+0]	= { MENU, "ENGI1.BPK",	LOOSE_FRAMES, 0, 96, 64, 24, engine_enc_table[0] },
	[RL_ENGI1+1]	= { MENU, "ENGI2.BPK",	LOOSE_FRAMES, 0, 96, 64, 24, engine_enc_table[1] },
	[RL_ENGI1+2]	= { MENU, "ENGI3.BPK",	LOOSE_FRAMES, 0, 96, 64, 24, engine_enc_table[2] },
	[RL_ENGI1+3]	= { MENU, "ENGI4.BPK",	LOOSE_FRAMES, 0, 96, 64, 24, engine_enc_table[3] },
	[RL_TIRE1+0]	= { MENU, "TIRE1.BPK",	LOOSE_FRAMES, 0, 96, 64, 12, tires_enc_table[0] },
	[RL_TIRE1+1]	= { MENU, "TIRE2.BPK",	LOOSE_FRAMES, 0, 96, 64, 12, tires_enc_table[1] },
	[RL_TIRE1+2]	= { MENU, "TIRE3.BPK",	LOOSE_FRAMES, 0, 96, 64, 12, tires_enc_table[2] },
	[RL_TIRE1+3]	= { MENU, "TIRE4.BPK",	LOOSE_FRAMES, 0, 96, 64, 12, tires_enc_table[3] },
	[RL_ARMOR1+0]	= { MENU, "ARMOR1.BPK",	LOOSE_FRAMES, 0, 96, 64, 16, armor_enc_table[0] },
	[RL_ARMOR1+1]	= { MENU, "ARMOR2.BPK",	LOOSE_FRAMES, 0, 96, 64, 16, armor_enc_table[1] },
	[RL_ARMOR1+2]	= { MENU, "ARMOR3.BPK",	LOOSE_FRAMES, 0, 96, 64, 16, armor_enc_table[2] },
	[RL_ARMOR1+3]	= { MENU, "ARMOR4.BPK",	LOOSE_FRAMES, 0, 96, 64, 16, armor_enc_table[3] },
	[RL_REPAANI]	= { MENU, "REPAANI.BPK",	LOOSE_FRAMES, 0, 96, 64, 24, repair_anim_enc },
	[RL_CONTANI]	= { MENU, "CONTANI.BPK",	LOOSE_FRAMES, 0, 96, 64, 23, continue_anim_enc },
	[RL_SHOPCAR1+0]	= { MENU, "KUPLA.BPK",	LOOSE_FRAMES, 0, 96, 64, 64, car_enc_table[0] },	// the shop's car pictures (not ENGINE.BPA's race sprites)
	[RL_SHOPCAR1+1]	= { MENU, "PICKUP.BPK",	LOOSE_FRAMES, 0, 96, 64, 64, car_enc_table[1] },
	[RL_SHOPCAR1+2]	= { MENU, "SEDAN.BPK",	LOOSE_FRAMES, 0, 96, 64, 64, car_enc_table[2] },
	[RL_SHOPCAR1+3]	= { MENU, "CAMARO.BPK",	LOOSE_FRAMES, 0, 96, 64, 64, car_enc_table[3] },
	[RL_SHOPCAR1+4]	= { MENU, "PORSCHE.BPK",	LOOSE_FRAMES, 0, 96, 64, 64, car_enc_table[4] },
	[RL_SHOPCAR1+5]	= { MENU, "LOTUS.BPK",	LOOSE_FRAMES, 0, 96, 64, 64, car_enc_table[5] },

	[RL_TRACK_INF]	= { NULL, "-INF.BIN",		LOOSE_RAW, 0, 0, 0, 0 },
	[RL_TRACK_IMA]	= { NULL, "-IMA.BPK",		LOOSE_TRACK_IMAGE, SCALED|LOOSE_RAWPAL, 0, 0, 1 },
	[RL_TRACK_MAS]	= { NULL, "-MAS.BPK",		LOOSE_TRACK_IMAGE, 0, 0, 0, 1 },		// collision map, world space
	[RL_TRACK_VAI]	= { NULL, "-VAI.BPK",		LOOSE_TRACK_IMAGE, LOOSE_QUARTER, 0, 0, 1 },	// AI map
	[RL_TRACK_LR1]	= { NULL, "-LR1.BPK",		LOOSE_TRACK_IMAGE, LOOSE_QUARTER, 0, 0, 1 },	// wall sensor map
	[RL_TRACK_SHA]	= { NULL, "-SHA.BPK",		LOOSE_DATA, 0, 0, 0, 0 },
	[RL_TRACK_SCE]	= { NULL, "-SCE.BPK",		LOOSE_DATA, 0, 0, 0, 0 },
	[RL_TRACK_SKI]	= { NULL, "-SKI.TAB",		LOOSE_RAW, 0, 0, 0, 0 },
	[RL_TRACK_LIT]	= { NULL, "-LIT.TAB",		LOOSE_RAW, 0, 0, 0, 0 },
	[RL_TRACK_BLO]	= { NULL, "-BLO.TAB",		LOOSE_RAW, 0, 0, 0, 0 },
	[RL_TRACK_DRV]	= { NULL, "-DRV.DAT",		LOOSE_RAW, 0, 0, 0, 0 },
	[RL_TRACK_OHI]	= { NULL, "-OHI.DAT",		LOOSE_RAW, 0, 0, 0, 0 },
	[RL_TRACK_FLIP_PAL]	= { NULL, "-FLIP.PAL",	LOOSE_RAW, LOOSE_OPTIONAL, 0, 0, 0 },	// reversed track's palette
};

void race_loose_archive_name(char * out, int id, const char * track){

	if(race_loose_assets[id].archive != NULL){

		strcpy(out, race_loose_assets[id].archive);
	}
	else {

		strcat(strcpy(out, track), ".BPA");
	}
}

void race_loose_entry_name(char * out, int id, const char * track){

	if(race_loose_assets[id].archive != NULL){

		strcpy(out, race_loose_assets[id].entry);
	}
	else {

		strcat(strcpy(out, track), race_loose_assets[id].entry);
	}
}

void race_loose_path(char * out, int id, const char * track, int frame){

	char 	archive[0x20];
	char 	entry[0x20];
	char * 	dot;

	race_loose_archive_name(archive, id, track);
	if((dot = strrchr(archive, '.')) != NULL) *dot = 0;
	race_loose_entry_name(entry, id, track);

	switch(race_loose_assets[id].kind){
	case LOOSE_RAW:
		sprintf(out, RACE_LOOSE_DIR "/%s/%s", archive, entry);
		break;
	case LOOSE_DATA:
		sprintf(out, RACE_LOOSE_DIR "/%s/%s.data", archive, entry);
		break;
	case LOOSE_FRAMES:
		sprintf(out, RACE_LOOSE_DIR "/%s/%s.frame%03d.gif", archive, entry, frame);
		break;
	default:
		sprintf(out, RACE_LOOSE_DIR "/%s/%s%s", archive, entry, (frame == RACE_LOOSE_RAWPAL) ? ".rawpal" : ".gif");
		break;
	}
}

// Opens a loose file, extracting it first when it's missing.
static FILE * race_loose_open(int id, int frame, char * path){

	FILE * 	fp;
	char 	err[0x200];

	race_loose_path(path, id, track_name, frame);
	if((fp = fopen(path, "rb")) != NULL) return fp;

	race_loose_extract_asset(id, track_name, 0);
	if((fp = fopen(path, "rb")) != NULL) return fp;

	sprintf(err, "Loose asset [%s] not found, and it couldn't be extracted from the .BPA files", path);
	asset_fatal_error(err);
	return NULL;
}

static long race_loose_file_size(FILE * fp){

	long 	size;

	fseek(fp, 0, SEEK_END);
	size = ftell(fp);
	fseek(fp, 0, SEEK_SET);
	return size;
}

static void race_loose_read_frame(int id, int frame, __POINTER__ dst, size_t dst_size){

	FILE * 	fp;
	long 	file_size;
	char 	path[0x200];
	char 	err[0x280];

	fp = race_loose_open(id, frame, path);
	file_size = race_loose_file_size(fp);

	if((size_t)file_size != dst_size){

		fclose(fp);
		sprintf(err, "Loose asset [%s] is %ld bytes, expected %u -- stale or broken extraction?", path, file_size, (__DWORD__)dst_size);
		asset_fatal_error(err);
		return;
	}

	if(fread(dst, 1, dst_size, fp) != dst_size){

		fclose(fp);
		sprintf(err, "Loose asset [%s]: short read", path);
		asset_fatal_error(err);
		return;
	}

	fclose(fp);
}

void race_loose_read(int id, __POINTER__ dst, size_t dst_size){

	race_loose_read_frame(id, -1, dst, dst_size);
}

void race_loose_rawpal_read(int id, __POINTER__ dst, size_t dst_size){

	race_loose_read_frame(id, RACE_LOOSE_RAWPAL, dst, dst_size);
}

__POINTER__ race_loose_read_alloc(int id, size_t * size){

	FILE * 		fp;
	long 		file_size;
	__POINTER__ dst;
	char 		path[0x200];
	char 		err[0x280];

	fp = race_loose_open(id, -1, path);
	file_size = race_loose_file_size(fp);

	dst = allocateMemory((__DWORD__)file_size);
	if(fread(dst, 1, (size_t)file_size, fp) != (size_t)file_size){

		fclose(fp);
		dRMemory_free(dst);
		sprintf(err, "Loose asset [%s]: short read", path);
		asset_fatal_error(err);
		return NULL;
	}

	fclose(fp);
	*size = (size_t)file_size;
	return dst;
}

// One GIF, which must be exactly w x h.
static void race_loose_gif_load(int id, int frame, __POINTER__ dst, int w, int h){

	FILE * 		fp;
	char 		path[0x200];
	char 		err[0x280];
	int 		gif_w, gif_h;
	__POINTER__ pixels;

	fp = race_loose_open(id, frame, path);
	fclose(fp);

	pixels = gif_indexed_decode_file(path, &gif_w, &gif_h);

	if((gif_w != w)||(gif_h != h)){

		dRMemory_free(pixels);
		sprintf(err, "Loose GIF [%s] is %dx%d, expected %dx%d -- stale extraction, or an edit at the wrong size?", path, gif_w, gif_h, w, h);
		asset_fatal_error(err);
		return;
	}

	memcpy(dst, pixels, (size_t)(w*h));
	dRMemory_free(pixels);
}

// The size an image of asset id is loaded at.
static void race_loose_image_size(int id, int * w, int * h){

	const race_loose_asset_t * 	asset;

	asset = &race_loose_assets[id];

	if(asset->kind == LOOSE_TRACK_IMAGE){

		*w = TRX_WIDTH;
		*h = TRX_HEIGHT;

		if(asset->flags&LOOSE_QUARTER){

			*w >>= 2;
			*h >>= 2;
		}
	}
	else {

		*w = asset->w;
		*h = asset->h;
	}

	if(asset->flags&LOOSE_SCALED){

		*w = RS_X(*w);
		*h = RS_Y(*h);
	}
}

void race_loose_image_load(int id, __POINTER__ dst){

	int 	w, h;

	race_loose_image_size(id, &w, &h);
	race_loose_gif_load(id, -1, dst, w, h);
}

void race_loose_frames_load(int id, __POINTER__ dst, int first, int count){

	int 	w, h, n;

	race_loose_image_size(id, &w, &h);

	n = -1;
	while(++n < count) race_loose_gif_load(id, first+n, dst+w*h*n, w, h);
}

__POINTER__ race_loose_image_alloc(int id){

	__POINTER__ dst;
	int 		w, h;

	race_loose_image_size(id, &w, &h);
	dst = allocateMemory((__DWORD__)(w*h));
	race_loose_gif_load(id, -1, dst, w, h);
	return dst;
}

__POINTER__ race_loose_frames_alloc(int id){

	__POINTER__ dst;
	int 		w, h;

	race_loose_image_size(id, &w, &h);
	dst = allocateMemory((__DWORD__)(w*h*race_loose_assets[id].frames));
	race_loose_frames_load(id, dst, 0, race_loose_assets[id].frames);
	return dst;
}
