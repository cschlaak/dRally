#include "drally.h"
#include "drmemory.h"
#include "drally_structs_free.h"
#include "race_loose_assets.h"

static __BYTE__ track_object_flags[0x400];
static __BYTE__ track_vehicle_sprite[0x100]; // dead asset (loaded but never blitted) -- left classic-sized





__BYTE__ VARJO_TAB[0x100];
__BYTE__ TRX_LIT_TAB[0x100];
__BYTE__ TRX_BLO_TAB[0x100];
__BYTE__ TRX_SKI_TAB[0x100];


#define CAR_SPIN_FRAMES 96

// All frames of a sprite sheet (race_loose_assets[]: its size and frame count).
static void race_sheet_load(int id, __POINTER__ dst){

	race_loose_frames_load(id, dst, 0, race_loose_assets[id].frames);
}

void race_assets_load(void){

	int 			i, n, car, id;
	char 			fname[0x10];
	pal256_t 		pal;
	__BYTE__ * 		CarSpinsStripe;
	car_setup_t *	car_setup_list;
	__POINTER__ decoded;
	size_t decoded_size;


	strcat(strcpy(TRX_BPA, track_name), ".BPA");

	// the track image's own VGA palette (0x300 bytes at 0xa in -IMA.BPK),
	// kept beside its GIF as "-IMA.BPK.rawpal"
	race_loose_rawpal_read(RL_TRACK_IMA, (__POINTER__)&pal, sizeof(pal));

	n = -1;
	while(++n < 0x100) track_palette[n] = pal[n];

	race_loose_image_load(RL_TRACK_IMA, TRX_IMA);

	if(track_is_reversed != 0){

		FILE * fd;

		race_loose_read(RL_TRACK_FLIP_PAL, (__POINTER__)&pal, sizeof(pal));
		strcat(strcpy(fname, track_name), "-FLIP.SCX");

		if((fd = fopen(fname, "rb")) != 0){

			fseek(fd, 0xa, SEEK_SET);
			fread(&pal, sizeof(pal256_t), 1, fd);
			fclose(fd);
		}

		n = -1;
		while(++n < 0x100) track_palette[n] = pal[n];
	}

	ctrl_buf_idx = 0x100;

	race_loose_image_load(RL_TRACK_MAS, TRX_MAS);
	race_loose_image_load(RL_TRACK_VAI, TRX_VAI);
	race_loose_image_load(RL_TRACK_LR1, TRX_LR1);


	car_setup_list = car_setup;

	n = -1;
	while(++n < NUM_OF_CARS){

		car = car_params[n].Car;
		id = ((car_setup_list[n].Spikes == 1)&&(car < 6)) ? RL_KUPLA_S+car : RL_KUPLA+car;	// (no SPECIAL with spikes)
		CarSpinsStripe = (__BYTE__ *)car_spin_sprites[n];
		race_loose_frames_load(id, CarSpinsStripe, 0, CAR_SPIN_FRAMES);

		i = -1;
		while(++i < sizeof(car_spins_t)){

			if((CarSpinsStripe[i] >= 0xf)&&(CarSpinsStripe[i] <= 0x18)) CarSpinsStripe[i] += 0xa*n;
		}
	}

	race_sheet_load(RL_MINES1A, RACE_MINES1A_BPK);
	race_sheet_load(RL_BLOWI, RACE_BLOWI_BPK);
	n = -1;
	while(++n < 6) race_sheet_load(RL_FLAME1+n, RACE_FLAMEX_BPK[n]);
	race_sheet_load(RL_SHOTS, RACE_SHOTS_BPK);
	// pickup/obstacle icons, painted 1:1 into the native TRX_IMA (race_pickup_paint.c)
	race_sheet_load(track_is_reversed ? RL_OBST_REV : RL_OBSTACLE, RACE_OBSTACLE_BPK);
	race_sheet_load(RL_PEDESTR, RACE_PEDESTR_BPK);
	race_sheet_load(RL_SPLAT3, RACE_SPLATX_BPK[0]);
	race_sheet_load(RL_SPLAT4, RACE_SPLATX_BPK[1]);
	race_sheet_load(RL_ROCKET1, RACE_ROCKETX_BPK[0]);
	race_sheet_load(RL_ROCKET2, RACE_ROCKETX_BPK[1]);
	race_sheet_load(RL_BURN1A, RACE_BURN1A_BPK);
	race_sheet_load(RL_SMOKE, RACE_SMOKE_BPK);

	decoded = race_loose_read_alloc(RL_TRACK_SHA, &decoded_size);
	memcpy(&num_track_objects, decoded+0, 4);
	num_track_objects = SDL_Swap32LE(num_track_objects);
	memcpy(&num_shadows, decoded+4, 4);
	num_shadows = SDL_Swap32LE(num_shadows);
	memcpy(X_coord_table, decoded+8, 4*num_track_objects);
	memcpy(Y_coord_table, decoded+4*num_track_objects+8, 4*num_track_objects);
	memcpy(track_object_flags, decoded+8*num_track_objects+8, 4*num_track_objects);
	memcpy(shadow_vert_idx3, decoded+0xc*num_track_objects+8, 4*num_shadows);
	memcpy(shadow_vert_idx2, decoded+4*num_shadows+0xc*num_track_objects+8, 4*num_shadows);
	memcpy(shadow_vert_idx1, decoded+8*num_shadows+0xc*num_track_objects+8, 4*num_shadows);
	dRMemory_free(decoded);
	for (int i = 0; i < 256; i++) {
		X_coord_table[i] = SDL_Swap32LE(X_coord_table[i]);
		Y_coord_table[i] = SDL_Swap32LE(Y_coord_table[i]);
		((int*)track_object_flags)[i] = SDL_Swap32LE(((int*)track_object_flags)[i]); // TODO unused?
		shadow_vert_idx3[i] = SDL_Swap32LE(shadow_vert_idx3[i]);
		shadow_vert_idx2[i] = SDL_Swap32LE(shadow_vert_idx2[i]);
		shadow_vert_idx1[i] = SDL_Swap32LE(shadow_vert_idx1[i]);
	}

	decoded = race_loose_read_alloc(RL_TRACK_SCE, &decoded_size);

	NUM_OF_OBJECTS = 0;
    memcpy((__POINTER__)&NUM_OF_OBJECTS, decoded+0, 1);
	NUM_OF_OBJECTS = SDL_Swap32LE(NUM_OF_OBJECTS);
    memcpy((__POINTER__)&track_3d_objects, decoded+1, sizeof(track_object_t)*NUM_OF_OBJECTS);
	for (int i = 0; i < NUM_OF_OBJECTS; i++)
	{
		track_object_t* obj = &track_3d_objects[i];
		obj->PointsN = SDL_Swap32LE(obj->PointsN);
		obj->TrianglesN = SDL_Swap32LE(obj->TrianglesN);
		for (int j = 0; j < 75; j++) {
			obj->CONST_X___8[j] = SDL_Swap32LE(obj->CONST_X___8[j]);
			obj->CONST_Y_134[j] = SDL_Swap32LE(obj->CONST_Y_134[j]);
			obj->CONST_Z_260[j] = SDL_Swap32LE(obj->CONST_Z_260[j]);
			obj->PointsX[j] = SDL_Swap32LE(obj->PointsX[j]);
			obj->PointsY[j] = SDL_Swap32LE(obj->PointsY[j]);
		}
		for (int j = 0; j < 100; j++) {
			obj->IndicesP1[j] = SDL_Swap32LE(obj->IndicesP1[j]);
			obj->IndicesP2[j] = SDL_Swap32LE(obj->IndicesP2[j]);
			obj->IndicesP3[j] = SDL_Swap32LE(obj->IndicesP3[j]);
			obj->__84c[j] = SDL_Swap32LE(obj->__84c[j]);
		}
		obj->BoundX0 = SDL_Swap32LE(obj->BoundX0);
		obj->BoundX1 = SDL_Swap32LE(obj->BoundX1);
		obj->BoundY0 = SDL_Swap32LE(obj->BoundY0);
		obj->BoundY1 = SDL_Swap32LE(obj->BoundY1);
		obj->TRX_X = SDL_Swap32LE(obj->TRX_X);
		obj->TRX_Y = SDL_Swap32LE(obj->TRX_Y);
		obj->X_REL_VIEWPORT_CENTER = SDL_Swap32LE(obj->X_REL_VIEWPORT_CENTER);
		obj->Y_REL_VIEWPORT_CENTER = SDL_Swap32LE(obj->Y_REL_VIEWPORT_CENTER);
		obj->Hidden = SDL_Swap32LE(obj->Hidden);
		obj->DistanceSq = SDL_Swap32LE(obj->DistanceSq);
		obj->DrawOrder = SDL_Swap32LE(obj->DrawOrder);
	}
	NUM_OF_TEXTURES = 0;
	memcpy((__POINTER__)&NUM_OF_TEXTURES, decoded+sizeof(track_object_t)*NUM_OF_OBJECTS+1, 1);
	NUM_OF_TEXTURES = SDL_Swap32LE(NUM_OF_TEXTURES);

	if(NUM_OF_TEXTURES > 0) memcpy((__POINTER__)&track_textures, decoded+sizeof(track_object_t)*NUM_OF_OBJECTS+2, sizeof(track_texture_t)*NUM_OF_TEXTURES);
	for (int i = 0; i < NUM_OF_TEXTURES; i++)
	{
		track_texture_t* texture = &track_textures[i];
		texture->width = SDL_Swap32LE(texture->width);
		texture->height = SDL_Swap32LE(texture->height);
		texture->offset = SDL_Swap32LE(texture->offset);
		texture->XPos = SDL_Swap32LE(texture->XPos);
		texture->YPos = SDL_Swap32LE(texture->YPos);
		texture->Depth = SDL_Swap32LE(texture->Depth);
		texture->XScreen = SDL_Swap32LE(texture->XScreen);
		texture->YScreen = SDL_Swap32LE(texture->YScreen);
		texture->__20 = SDL_Swap32LE(texture->__20);
		texture->ObjectIdx = SDL_Swap32LE(texture->ObjectIdx);
		texture->TriangleIdx = SDL_Swap32LE(texture->TriangleIdx);
	}
/*
	n = -1;
	while(++n < NUM_OF_TEXTURES){

		printf("[%2d] %dx%d, +%d, X=%d, Y=%d, M=%d\n", n, 
			track_textures[n].width,
			track_textures[n].height,
			track_textures[n].offset,
			track_textures[n].XPos,
			track_textures[n].YPos,
			track_textures[n].Depth
		);
	}
*/
    switch(track_name[2]){
    case '0':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
		memcpy(track_object_data_buf, decoded+sizeof(track_texture_t)*NUM_OF_TEXTURES+sizeof(track_object_t)*NUM_OF_OBJECTS+2, 0x493e0);
        break;
    case '1':
    case '2':
		memcpy(track_object_data_buf, decoded+sizeof(track_texture_t)*NUM_OF_TEXTURES+sizeof(track_object_t)*NUM_OF_OBJECTS+2, 0x5f370);
        break;
    default:
        break;
    }
	dRMemory_free(decoded);

	race_loose_read(RL_TRACK_SKI, TRX_SKI_TAB, sizeof(TRX_SKI_TAB));
	race_loose_read(RL_TRACK_BLO, TRX_BLO_TAB, sizeof(TRX_BLO_TAB));
	race_loose_read(RL_TRACK_LIT, TRX_LIT_TAB, sizeof(TRX_LIT_TAB));
	race_loose_read(RL_VARJO_TAB, VARJO_TAB, sizeof(VARJO_TAB));
	race_loose_read(RL_TRACK_DRV, (__POINTER__)TRX_DRV_DAT, sizeof(TRX_DRV_DAT));
	for (int i = 0; i < 512; i++) {
		TRX_DRV_DAT[i] = SDL_SwapFloatLE(TRX_DRV_DAT[i]);
	}
	race_loose_read(RL_TRACK_OHI, (__POINTER__)TRX_OHI_DAT, sizeof(TRX_OHI_DAT));
	for (int i = 0; i < 256; i++) {
		TRX_OHI_DAT[i] = SDL_Swap32LE(TRX_OHI_DAT[i]);
	}
	race_sheet_load(RL_GEN_FLA, GEN_FLA_BPK);
	race_sheet_load(RL_GEN_LAM, GEN_LAM_BPK);
	race_loose_image_load(RL_GEN_MES, GEN_MES_BPK);	// pause/race-over message box, see race_msg.c
	race_loose_image_load(RL_DAMSLID, DAMSLID_BPK);

	// track_section_map (the panel background itself) is assembled from 4
	// pieces of BOARDS.BPK at different classic-scale row offsets. BOARDS.BPK
	// is one flat image (not cut into frames), so each piece is picked out by
	// its classic byte offset/size scaled by RS2() (scaling a full-width flat
	// image grows every whole-row byte region by exactly RACE_SCALE_X*RACE_SCALE_Y).
	{
		// BOARDS.BPK's full stream (64x960 classic) holds ALL 8 own-panel
		// variants (4 car slots x 2 flag groups) plus all 4 other-panel
		// blocks -- one shared multi-variant file for every car/flag
		// combination.
		__POINTER__ boards_native = allocateMemory(RS2(64*960));

		race_loose_image_load(RL_BOARDS, boards_native);

		if(car_params[MY_CAR_IDX].Weapons == 0){

			memcpy(track_section_map, boards_native+RS2(0x1a00*MY_CAR_IDX+0x8800), RS2(0x1a00));
		}
		else {

			memcpy(track_section_map, boards_native+RS2(0x2200*MY_CAR_IDX), RS2(0x1a00));
		}

		n = -1;
		if(++n == MY_CAR_IDX) n++;
		memcpy(track_section_map+RS2(0x1a00), boards_native+RS2(0x2200*n+0x1a00), RS2(0x800));
		if(++n == MY_CAR_IDX) n++;
		memcpy(track_section_map+RS2(0x2200), boards_native+RS2(0x2200*n+0x1a00), RS2(0x800));
		if(++n == MY_CAR_IDX) n++;
		memcpy(track_section_map+RS2(0x2a00), boards_native+RS2(0x2200*n+0x1a00), RS2(0x800));

		dRMemory_free(boards_native);
	}

	race_loose_image_load(RL_RASTI1, RASTI1_BPK);

	// the damage preview of the player's car model: 6 frames, those of its race slot
	car = car_params[MY_CAR_IDX].Car;
	if(car < 6) race_loose_frames_load(RL_DAM_KUP+car, hud_health_strip, 6*MY_CAR_IDX, 6);

	race_sheet_load(RL_BIGNUM6, lap_marker_sprites);
	// 6x6 (classic) race font: HUD panel, pickup popups, F1 info screen,
	// pause/race-over message box.
	race_sheet_load(RL_SMALFO4A, font_6x6_glyphs_native);
	// track_vehicle_sprite: never drawn, left classic-sized (above), as is its file
	race_loose_image_load(RL_POSNUM2, track_vehicle_sprite);
	race_sheet_load(RL_OWN_NUM1, panel_car_strip);
	race_sheet_load(RL_OTH_NUM1, panel_road_strip);
	race_loose_image_load(RL_GOALNUM2, GOALNUM2_BPK);
	race_loose_image_load(RL_SIDEBOM1, SIDEBOM1_BPK);

	// the side panel's car bar: one frame per race slot, the first 4 with weapons
	race_loose_frames_load(RL_SMALLBAR, hud_car_damage_strip, MY_CAR_IDX+((car_params[MY_CAR_IDX].Weapons == 0) ? 4 : 0), 1);
}
