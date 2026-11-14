#ifndef __RACE_LOOSE_ASSETS_H
#define __RACE_LOOSE_ASSETS_H

#include "types.h"

/*
	Assets as loose files: the race's (race_assets_load.c,
	race_track_info_load.c, race_info_screen_controls.c) and some of the
	menus' -- the racers' portraits, the event and dealer pictures, the
	shop's car pictures, its upgrade and repair/continue animations, the track maps
	(menu_assets_bundle.c, career_assets_load.c, race_prepare_to_race.c).
	Read from "assets/<archive name without .BPA>/", which the game extracts
	from the .BPA files itself (race_loose_extract.c) -- on the first start,
	with --extract-assets, or file by file whenever one is missing. Images
	are GIFs, the race's at RACE_SCALE_X x _Y, the menus' at their classic size
	(hand-editable; an existing file is never overwritten, unless
	--extract-assets --force).

	race_loose_assets[] describes every one of them -- archive, entry, kind,
	classic size -- for both the loaders and the extractor. File names, one
	per kind:

	  LOOSE_RAW          "<entry>"                 stored as is (.TAB, .DAT, .BIN, .PAL)
	  LOOSE_DATA         "<entry>.data"            a BPK's decoded bytes (-SHA, -SCE)
	  LOOSE_IMAGE        "<entry>.gif"             a BPK image
	  LOOSE_FRAMES       "<entry>.frameNNN.gif"    a BPK sprite sheet, one GIF per frame
	  LOOSE_TRACK_IMAGE  "<entry>.gif"             a track image (its palette at 0xa, its
	                                               pixels at 0x30a), at the track's size
	                     "<entry>.rawpal"          ... and that palette (LOOSE_RAWPAL)

	A track's assets (archive NULL) are "<track><entry>" in "<track>.BPA", e.g.
	TR0-IMA.BPK in TR0.BPA. Any mismatch in a file's size is fatal (a stale
	or broken extraction).
*/

typedef enum {
	LOOSE_RAW,
	LOOSE_DATA,
	LOOSE_IMAGE,
	LOOSE_FRAMES,
	LOOSE_TRACK_IMAGE
} race_loose_kind_t;

#define LOOSE_SCALED	1	// at RACE_SCALE_X x _Y (else at classic size: world-space game data, POSNUM2.BPK)
#define LOOSE_QUARTER	2	// a track image at a quarter of the track's size
#define LOOSE_RAWPAL	4	// a track image's palette is also needed, as "<entry>.rawpal"
#define LOOSE_OPTIONAL	8	// not in every archive (a track's -FLIP.PAL)

typedef struct race_loose_asset_s {
	const char *	archive;	// NULL: the track's
	const char *	entry;
	__BYTE__ 		kind;
	__BYTE__ 		flags;
	__WORD__ 		w, h;		// classic size of the image / of one frame
	__WORD__ 		frames;		// LOOSE_FRAMES: frames in the file
	const __DWORD__ * frame_enc;	// LOOSE_FRAMES whose frames are separate BPK streams: each one's
								// encoded size (the original exe's tables, e.g. engine_enc_table[])
} race_loose_asset_t;

typedef enum {
	// ENGINE.BPA: car spin sprites, car order (car_param_t.Car), then with spikes
	RL_KUPLA, RL_PICKUP, RL_SEDAN, RL_CAMARO, RL_PORCHE, RL_LOTUS, RL_SPECIAL,
	RL_KUPLA_S, RL_PICKUP_S, RL_SEDAN_S, RL_CAMARO_S, RL_PORCHE_S, RL_LOTUS_S,
	RL_MINES1A, RL_BLOWI,
	RL_FLAME1, RL_FLAME2, RL_FLAME3, RL_FLAME4, RL_FLAME5, RL_FLAME6,
	RL_SHOTS, RL_OBSTACLE, RL_OBST_REV, RL_PEDESTR, RL_SPLAT3, RL_SPLAT4,
	RL_ROCKET1, RL_ROCKET2, RL_BURN1A, RL_SMOKE, RL_GEN_FLA, RL_GEN_LAM, RL_GEN_MES,
	RL_KEYCOM3, RL_INFO2, RL_VARJO_TAB,
	// IBFILES.BPA: damage strips in car order
	RL_DAM_KUP, RL_DAM_PIC, RL_DAM_SED, RL_DAM_CAM, RL_DAM_POR, RL_DAM_LOT,
	RL_SMALLBAR, RL_BIGNUM6, RL_SMALFO4A, RL_OWN_NUM1, RL_OTH_NUM1, RL_POSNUM2,
	RL_RASTI1, RL_GOALNUM2, RL_SIDEBOM1, RL_DAMSLID, RL_BOARDS,
	// MENU.BPA (classic size): the racers' portraits (racer_t.face), event and
	// dealer pictures, the track maps (in race_schedule[] order), the shop's
	// upgrade animations per level, its repair and continue animations, its car
	// pictures (car order: racer_t.car)
	RL_FACE01, RL_FACE20 = RL_FACE01+19,
	RL_FACEXX, RL_REAPER_X, RL_EVENT_2, RL_SPONS1B, RL_DRUGDEAL, RL_DEALER2B,
	RL_TSHAPE01, RL_TSHAPE19 = RL_TSHAPE01+18,
	RL_ENGI1, RL_ENGI4 = RL_ENGI1+3,
	RL_TIRE1, RL_TIRE4 = RL_TIRE1+3,
	RL_ARMOR1, RL_ARMOR4 = RL_ARMOR1+3,
	RL_REPAANI, RL_CONTANI,
	RL_SHOPCAR1, RL_SHOPCAR6 = RL_SHOPCAR1+5,
	// <track>.BPA
	RL_TRACK_INF, RL_TRACK_IMA, RL_TRACK_MAS, RL_TRACK_VAI, RL_TRACK_LR1,
	RL_TRACK_SHA, RL_TRACK_SCE, RL_TRACK_SKI, RL_TRACK_LIT, RL_TRACK_BLO,
	RL_TRACK_DRV, RL_TRACK_OHI, RL_TRACK_FLIP_PAL,
	RL_COUNT
} race_loose_asset_id_t;

#define RL_FIRST_TRACK_ASSET	RL_TRACK_INF

extern const race_loose_asset_t race_loose_assets[RL_COUNT];

#define RACE_LOOSE_DIR		"assets"
#define RACE_LOOSE_RAWPAL	-2		// race_loose_path()'s frame for a track image's palette

// "assets/<dir>/<file>" of asset id (a track's: of track, e.g. "TR0");
// frame: LOOSE_FRAMES' frame, RACE_LOOSE_RAWPAL, else ignored.
void race_loose_path(char * out, int id, const char * track, int frame);
void race_loose_archive_name(char * out, int id, const char * track);	// e.g. "ENGINE.BPA", "TR0.BPA"
void race_loose_entry_name(char * out, int id, const char * track);		// e.g. "BLOWI.BPK", "TR0-IMA.BPK"

// The loaders: the current track's (track_name) for a track asset. A missing
// file is extracted first (race_loose_extract_asset()).
void race_loose_read(int id, __POINTER__ dst, size_t dst_size);			// LOOSE_RAW: exactly dst_size bytes
__POINTER__ race_loose_read_alloc(int id, size_t * size);				// LOOSE_RAW / LOOSE_DATA (dRMemory_free())
void race_loose_rawpal_read(int id, __POINTER__ dst, size_t dst_size);	// LOOSE_RAWPAL's palette
void race_loose_image_load(int id, __POINTER__ dst);						// LOOSE_IMAGE / LOOSE_TRACK_IMAGE
void race_loose_frames_load(int id, __POINTER__ dst, int first, int count);	// LOOSE_FRAMES
__POINTER__ race_loose_image_alloc(int id);		// LOOSE_IMAGE into a new buffer (dRMemory_free())
__POINTER__ race_loose_frames_alloc(int id);	// all of LOOSE_FRAMES' frames into a new buffer (dRMemory_free())

// race_loose_extract.c
int race_loose_extract_asset(int id, const char * track, int overwrite);	// 1 if its files are there (or it's optional and absent)
void race_loose_assets_prepare(void);	// game start: extracts everything once (a marker file records it)
int race_loose_extract_all(int overwrite);	// --extract-assets [--force]; 1 if all went well

#endif
