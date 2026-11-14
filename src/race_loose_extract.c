#include "drally.h"
#include "bpa.h"
#include "bpk.h"
#include "gif_indexed_encode.h"
#include "race_loose_assets.h"

#if defined(_WIN32)
#include <direct.h>
#define loose_mkdir(path)	_mkdir(path)
#else
#include <sys/stat.h>
#define loose_mkdir(path)	mkdir(path, 0755)
#endif


/*
	Extracts the loose assets (race_loose_assets.h) from the .BPA files next
	to the executable: BPK entries decoded (a sheet whose frames are separate
	BPK streams frame by frame, race_loose_asset_t.frame_enc), images cut into
	their frames, scaled (nearest-neighbour; the race's to RACE_SCALE_X x _Y, the
	menus' kept classic) and written as GIFs, everything else as its bytes.
	Works from classic .BPA files and from ones already at 2x
	(tools/bpa.py --scale-dir), told apart per entry by the decoded size.

	An existing file is kept unless overwrite: hand edits survive, and a
	deleted file comes back. race_loose_assets_prepare() runs it all once
	(at the start, recorded in a marker file); the loaders run it for an
	asset whose file is missing (race_loose_assets.c).

	The GIFs' colours (for image editors only, the game uses the indices):
	for the race's images ENGINE.BPA's <name>.PAL if there is one (KEYCOM3),
	else its INFO2.PAL; for the menus' MENU.BPA's <name>.PAL, else its
	MENU.PAL; a track image its own palette.
*/

#define LOOSE_MARKER		RACE_LOOSE_DIR "/EXTRACTED.TXT"
#define LOOSE_FORMAT		3	// 2: + the menus' portraits, pictures, track maps and shop animations; 3: + the shop's cars
#define TRACK_PALETTE_OFS	0xa
#define TRACK_PIXELS_OFS	0x30a
#define LOOSE_MAX_TRACKS	20

static int file_exists(const char * path){

	FILE * 	fp;

	if((fp = fopen(path, "rb")) == NULL) return 0;
	fclose(fp);
	return 1;
}

static int write_file(const char * path, const __BYTE__ * data, size_t size){

	FILE * 	fp;
	int 	ok;

	if((fp = fopen(path, "wb")) == NULL) return 0;
	ok = (fwrite(data, 1, size, fp) == size);
	if(fclose(fp) != 0) ok = 0;
	if(!ok) remove(path);
	return ok;
}

// "assets" and "assets/<archive>" (from a file path in it).
static void make_dirs(const char * path){

	char 	dir[0x200];
	char * 	slash;

	loose_mkdir(RACE_LOOSE_DIR);
	strcpy(dir, path);
	if((slash = strrchr(dir, '/')) != NULL){

		*slash = 0;
		loose_mkdir(dir);
	}
}

// Reads an entry of an open .BPA (malloc()ed); NULL if it isn't there.
static __BYTE__ * bpa_entry_load(BPA * bpa, const char * entry, size_t * size){

	__BYTE__ * 	data;

	if(!bpa_find(bpa, entry)) return NULL;

	*size = bpa_entry_size(bpa);
	if((data = (__BYTE__ *)malloc(*size ? *size : 1)) == NULL) return NULL;
	bpa_read(bpa, data);
	return data;
}

// Decodes a BPK of unknown decoded size (malloc()ed).
static __BYTE__ * bpk_decode_all(const __BYTE__ * src, size_t src_size, size_t * size){

	__BYTE__ * 	dst;
	size_t 		capacity;
	int 		decoded;

	capacity = 8*src_size+0x10000;

	while(1){

		if((dst = (__BYTE__ *)malloc(capacity)) == NULL) return NULL;
		decoded = bpk_decode2_safe(dst, capacity, (__POINTER__)src, src_size);

		if((decoded >= 0)&&((size_t)decoded < capacity)){

			*size = (size_t)decoded;
			return dst;
		}

		free(dst);
		capacity *= 2;	// filled up: maybe there's more
	}
}

// Decodes a sheet whose frames are separate BPK streams, one after another
// (frame_enc[]: each one's encoded size), into frames of frame_size bytes
// (malloc()ed). NULL if one doesn't decode to exactly frame_size.
static __BYTE__ * bpk_decode_frames(const __BYTE__ * src, size_t src_size, const __DWORD__ * frame_enc, int frames, size_t frame_size, size_t * size){

	__BYTE__ * 	dst;
	size_t 		offset;
	int 		n;

	if((dst = (__BYTE__ *)malloc(frames*frame_size)) == NULL) return NULL;

	offset = 0;
	n = -1;
	while(++n < frames){

		if((offset+frame_enc[n] > src_size)||(bpk_decode2_safe(dst+n*frame_size, frame_size, (__POINTER__)src+offset, frame_enc[n]) != (int)frame_size)){

			printf("[dRally.Assets] frame %d doesn't decode to %u bytes\n", n, (__DWORD__)frame_size);
			free(dst);
			return NULL;
		}

		offset += frame_enc[n];
	}

	*size = frames*frame_size;
	return dst;
}

static BPA * bpa_open_existing(const char * archive){

	if(!file_exists(archive)) return NULL;
	return bpa_open(archive);
}

// 6-bit VGA (0..63) or 8-bit colours to 8 bits.
static void palette_to_rgb(const __BYTE__ * pal, __BYTE__ * rgb){

	int 	n, max;

	max = 0;
	n = -1;
	while(++n < 0x300) if(pal[n] > max) max = pal[n];

	n = -1;
	while(++n < 0x300) rgb[n] = (max <= 0x3f) ? (__BYTE__)(pal[n]<<2) : pal[n];
}

// For a non-track image: a menu one's (MENU.BPA) its <name>.PAL there, else
// MENU.PAL; a race one's (ENGINE.BPA, IBFILES.BPA) ENGINE.BPA's <name>.PAL,
// else its INFO2.PAL; else greys.
static void palette_for_entry(const char * archive, const char * entry, __BYTE__ * rgb){

	BPA * 		bpa;
	__BYTE__ * 	pal;
	size_t 		size;
	char 		name[0x20];
	char * 		dot;
	int 		n, menu;

	n = -1;
	while(++n < 0x100) rgb[3*n] = rgb[3*n+1] = rgb[3*n+2] = (__BYTE__)n;

	menu =(strcmp(archive, "MENU.BPA") == 0);
	if((bpa = bpa_open_existing(menu ? "MENU.BPA" : "ENGINE.BPA")) == NULL) return;

	strcpy(name, entry);
	if((dot = strrchr(name, '.')) != NULL) *dot = 0;
	strcat(name, ".PAL");

	if((pal = bpa_entry_load(bpa, name, &size)) == NULL) pal = bpa_entry_load(bpa, menu ? "MENU.PAL" : "INFO2.PAL", &size);
	if((pal != NULL)&&(size >= 0x300)) palette_to_rgb(pal, rgb);

	free(pal);
	bpa_close(bpa);
}

// Nearest-neighbour resample of an sw x sh image to dw x dh (up or down).
static void resample(const __BYTE__ * src, int sw, int sh, __BYTE__ * dst, int dw, int dh){

	int 	x, y;
	const __BYTE__ * 	row;

	y = -1;
	while(++y < dh){

		row = src+sw*(int)((long long)y*sh/dh);
		x = -1;
		while(++x < dw) *dst++ = row[(long long)x*sw/dw];
	}
}

// Writes frame images of w x h (classic) from decoded, which holds them at
// classic size or at 2x; scaled to RACE_SCALE_X x _Y or kept classic.
static int write_images(int id, const char * track, const __BYTE__ * decoded, size_t size, int w, int h, int frames, const __BYTE__ * rgb, int overwrite){

	const race_loose_asset_t * 	asset;
	char 		path[0x200];
	char 		entry[0x20];
	__BYTE__ * 	out;
	size_t 		classic;
	int 		src_scale, dw, dh, n, ok;

	asset = &race_loose_assets[id];
	race_loose_entry_name(entry, id, track);

	classic = (size_t)w*h*frames;
	if(size >= 4*classic){

		src_scale = 2;
	}
	else if(size >= classic){

		src_scale = 1;
	}
	else {

		printf("[dRally.Assets] %s: %u bytes decoded, expected %u (%d frame(s) of %dx%d) -- not extracted\n", entry, (__DWORD__)size, (__DWORD__)classic, frames, w, h);
		return 0;
	}

	dw = (asset->flags&LOOSE_SCALED) ? RS_X(w) : w;
	dh = (asset->flags&LOOSE_SCALED) ? RS_Y(h) : h;

	if((out = (__BYTE__ *)malloc((size_t)dw*dh)) == NULL) return 0;

	ok = 1;
	n = -1;
	while(ok&&(++n < frames)){

		race_loose_path(path, id, track, (asset->kind == LOOSE_FRAMES) ? n : -1);
		if(!overwrite&&file_exists(path)) continue;

		resample(decoded+(size_t)n*(w*src_scale)*(h*src_scale), w*src_scale, h*src_scale, out, dw, dh);
		make_dirs(path);
		ok = gif_indexed_encode_file(path, out, dw, dh, rgb);
		if(!ok) printf("[dRally.Assets] Couldn't write %s\n", path);
	}

	free(out);
	return ok;
}

// A track image: the track's size (its -INF.BIN), the palette at 0xa, the
// pixels at 0x30a.
static int extract_track_image(int id, const char * track, BPA * bpa, const __BYTE__ * decoded, size_t size, int overwrite){

	const race_loose_asset_t * 	asset;
	char 		path[0x200];
	char 		inf_name[0x20];
	__BYTE__ * 	inf;
	__BYTE__ 	rgb[0x300];
	size_t 		inf_size;
	int 		w, h, ok;

	asset = &race_loose_assets[id];

	if(size < TRACK_PIXELS_OFS){

		printf("[dRally.Assets] %s%s is too small for a track image\n", track, asset->entry);
		return 0;
	}

	race_loose_entry_name(inf_name, RL_TRACK_INF, track);
	if(((inf = bpa_entry_load(bpa, inf_name, &inf_size)) == NULL)||(inf_size < 8)){

		free(inf);
		printf("[dRally.Assets] %s: no track size (%s)\n", track, inf_name);
		return 0;
	}

	w = inf[0]|(inf[1]<<8)|(inf[2]<<16)|(inf[3]<<24);
	h = inf[4]|(inf[5]<<8)|(inf[6]<<16)|(inf[7]<<24);
	free(inf);

	if(asset->flags&LOOSE_QUARTER){

		w >>= 2;
		h >>= 2;
	}

	ok = 1;

	if(asset->flags&LOOSE_RAWPAL){

		race_loose_path(path, id, track, RACE_LOOSE_RAWPAL);

		if(overwrite||!file_exists(path)){

			make_dirs(path);
			ok = write_file(path, decoded+TRACK_PALETTE_OFS, 0x300);
		}
	}

	palette_to_rgb(decoded+TRACK_PALETTE_OFS, rgb);
	return ok&&write_images(id, track, decoded+TRACK_PIXELS_OFS, size-TRACK_PIXELS_OFS, w, h, 1, rgb, overwrite);
}

// All of an asset's files there?
static int asset_files_exist(int id, const char * track){

	const race_loose_asset_t * 	asset;
	char 	path[0x200];
	int 	n;

	asset = &race_loose_assets[id];

	if(asset->kind == LOOSE_FRAMES){

		n = -1;
		while(++n < asset->frames){

			race_loose_path(path, id, track, n);
			if(!file_exists(path)) return 0;
		}

		return 1;
	}

	if(asset->flags&LOOSE_RAWPAL){

		race_loose_path(path, id, track, RACE_LOOSE_RAWPAL);
		if(!file_exists(path)) return 0;
	}

	race_loose_path(path, id, track, -1);
	return file_exists(path);
}

int race_loose_extract_asset(int id, const char * track, int overwrite){

	const race_loose_asset_t * 	asset;
	BPA * 		bpa;
	char 		archive[0x20];
	char 		entry[0x20];
	char 		path[0x200];
	__BYTE__ 	rgb[0x300];
	__BYTE__ * 	raw;
	__BYTE__ * 	decoded;
	size_t 		raw_size, decoded_size;
	int 		ok;

	asset = &race_loose_assets[id];
	if(!overwrite&&asset_files_exist(id, track)) return 1;

	race_loose_archive_name(archive, id, track);
	race_loose_entry_name(entry, id, track);

	if((asset->kind == LOOSE_IMAGE)||(asset->kind == LOOSE_FRAMES)) palette_for_entry(archive, entry, rgb);	// (opens the archive: before it's opened below)

	if((bpa = bpa_open_existing(archive)) == NULL){

		printf("[dRally.Assets] %s not found -- can't extract %s\n", archive, entry);
		return 0;
	}

	if((raw = bpa_entry_load(bpa, entry, &raw_size)) == NULL){

		bpa_close(bpa);
		if(asset->flags&LOOSE_OPTIONAL) return 1;
		printf("[dRally.Assets] %s doesn't contain %s\n", archive, entry);
		return 0;
	}

	if(asset->kind == LOOSE_RAW){

		race_loose_path(path, id, track, -1);
		make_dirs(path);
		ok = write_file(path, raw, raw_size);
		free(raw);
		bpa_close(bpa);
		return ok;
	}

	if(asset->frame_enc != NULL){

		decoded = bpk_decode_frames(raw, raw_size, asset->frame_enc, asset->frames, (size_t)asset->w*asset->h, &decoded_size);
		if(decoded == NULL) printf("[dRally.Assets] %s: its frames don't decode as expected -- not extracted\n", entry);
	}
	else {

		decoded = bpk_decode_all(raw, raw_size, &decoded_size);
	}

	free(raw);

	if(decoded == NULL){

		bpa_close(bpa);
		return 0;
	}

	switch(asset->kind){
	case LOOSE_DATA:
		race_loose_path(path, id, track, -1);
		make_dirs(path);
		ok = write_file(path, decoded, decoded_size);
		break;
	case LOOSE_TRACK_IMAGE:
		ok = extract_track_image(id, track, bpa, decoded, decoded_size, overwrite);
		break;
	default:
		ok = write_images(id, track, decoded, decoded_size, asset->w, asset->h, (asset->kind == LOOSE_FRAMES) ? asset->frames : 1, rgb, overwrite);
		break;
	}

	free(decoded);
	bpa_close(bpa);
	return ok;
}

// A race scale as the marker file and the messages write it: "4" for 4x4
// (as older markers have it), "5x6" otherwise.
static void scale_text(char * out, int scale_x, int scale_y){

	if(scale_x == scale_y) sprintf(out, "%d", scale_x);
	else sprintf(out, "%dx%d", scale_x, scale_y);
}

// What the marker file holds once everything is extracted.
static void marker_text(char * out){

	char 	scale[0x10];

	scale_text(scale, RACE_SCALE_X, RACE_SCALE_Y);
	sprintf(out, "dRally race assets: format %d, scale %s\n", LOOSE_FORMAT, scale);	// (the race's scale; "race" kept for older markers)
}

int race_loose_extract_all(int overwrite){

	char 	track[0x10];
	char 	archive[0x20];
	char 	marker[0x80];
	int 	id, n, ok, tracks;

	ok = 1;

	id = -1;
	while(++id < RL_FIRST_TRACK_ASSET){

		if((id == 0)||strcmp(race_loose_assets[id].archive, race_loose_assets[id-1].archive)) printf("[dRally.Assets] %s\n", race_loose_assets[id].archive);
		if(!race_loose_extract_asset(id, NULL, overwrite)) ok = 0;
	}

	tracks = 0;
	n = -1;
	while(++n < LOOSE_MAX_TRACKS){

		sprintf(track, "TR%d", n);
		strcat(strcpy(archive, track), ".BPA");
		if(!file_exists(archive)) continue;

		printf("[dRally.Assets] %s\n", archive);
		tracks++;

		id = RL_FIRST_TRACK_ASSET-1;
		while(++id < RL_COUNT) if(!race_loose_extract_asset(id, track, overwrite)) ok = 0;
	}

	if(tracks == 0){

		printf("[dRally.Assets] No track archives (TR0.BPA, ...) found\n");
		ok = 0;
	}

	if(ok){

		marker_text(marker);
		make_dirs(LOOSE_MARKER);
		write_file(LOOSE_MARKER, (const __BYTE__ *)marker, strlen(marker));
	}

	return ok;
}

void race_loose_assets_prepare(void){

	FILE * 	fp;
	char 	expected[0x80];
	char 	found[0x80];
	char 	err[0x200];
	char 	found_scale[0x10];
	char 	needed_scale[0x10];
	int 	format, scale_x, scale_y, n;

	marker_text(expected);

	if((fp = fopen(LOOSE_MARKER, "rb")) != NULL){

		memset(found, 0, sizeof(found));
		fread(found, 1, sizeof(found)-1, fp);
		fclose(fp);

		if(strcmp(found, expected) == 0) return;

		n = sscanf(found, "dRally race assets: format %d, scale %dx%d", &format, &scale_x, &scale_y);
		if(n == 2) scale_y = scale_x;

		if((n >= 2)&&((scale_x != RACE_SCALE_X)||(scale_y != RACE_SCALE_Y))){

			scale_text(found_scale, scale_x, scale_y);
			scale_text(needed_scale, RACE_SCALE_X, RACE_SCALE_Y);
			sprintf(err, RACE_LOOSE_DIR "/ holds race graphics at %sx, this build needs %sx. Move it away (it may hold your edits) to have it extracted again, or run with --extract-assets --force to overwrite it.", found_scale, needed_scale);
			asset_fatal_error(err);
			return;
		}
	}

	printf("\nPreparing the graphics in " RACE_LOOSE_DIR "/ (only once)...\n");

	if(race_loose_extract_all(0)){

		printf("Done.\n");
	}
	else {

		printf("Some graphics couldn't be extracted (see above) -- will try again next time.\n");
	}
}
