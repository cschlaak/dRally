#include "drally.h"
#include "drmemory.h"
#include "drally_structs_free.h"



void race_alloc(void){

	// TRX_IMA is the visual track bitmap, rendered at the race view's fixed
	// native (RACE_SCALE_X x _Y) resolution -- see race_main.c's background copy.
	// Nothing else (TRX_MAS/TRX_VAI/TRX_LR1: collision, AI navigation,
	// wall-sensor lookup) needs that extra resolution, so they stay exactly
	// as they were, at world-space (TRX_WIDTH x TRX_HEIGHT) resolution.
	TRX_IMA = allocateMemory(RS2(TRX_WIDTH*TRX_HEIGHT));
	TRX_MAS = allocateMemory(TRX_WIDTH*TRX_HEIGHT);
	TRX_VAI = allocateMemory(TRX_WIDTH_QTR*TRX_HEIGHT_QTR);
	TRX_LR1 = allocateMemory(TRX_WIDTH_QTR*TRX_HEIGHT_QTR);
	track_object_data_buf = allocateMemory(0x5f370);
	// BACKBUFFER is the race view's own scrolling framebuffer (the world,
	// up to the max-zoom virtual screen -- see race_scale.h), native
	// resolution, RACE_BB_STRIDE bytes per row, one guard row in front.
	// RACE_HUD_PANEL_BUFFER is the HUD layer, composited on top at half size (race_view.c).
	BACKBUFFER = allocateMemory(RACE_BB_STRIDE*RS_Y(RACE_BB_ROWS_CLASSIC)+RACE_BB_STRIDE)+RACE_BB_STRIDE;
	RACE_HUD_PANEL_BUFFER = allocateMemory(RACE_BB_STRIDE*RS_Y(0xca)+RACE_BB_STRIDE)+RACE_BB_STRIDE;
	car_spin_sprites = (car_spins_t *)allocateMemory(4*sizeof(car_spins_t));
	// All sizes below are native: RS2(classic byte size).
	GEN_FLA_BPK = allocateMemory(RS2(0x4b000)); // 80x60 x64 frames classic
	GEN_LAM_BPK = allocateMemory(RS2(0x3840)); // 80x60 x3 frames classic
	SIDEBOM1_BPK = allocateMemory(RS2(0x30)); // 8x6 classic
	DAMSLID_BPK = allocateMemory(RS2(0x240)); // 64x9 classic
	GEN_MES_BPK = allocateMemory(RS2(0x3c90)); // 204x76 classic
	CPY_GEN_MES_BPK = allocateMemory(RS2(0x3c90));
	RASTI1_BPK = allocateMemory(RS2(0x800)); // 64x32 classic
	GOALNUM2_BPK = allocateMemory(RS2(0x268)); // 22x28 classic
	// 8x8 x48 frames/buffer classic.
	RACE_FLAMEX_BPK[0] = allocateMemory(RS2(0xc00));
	RACE_FLAMEX_BPK[1] = allocateMemory(RS2(0xc00));
	RACE_FLAMEX_BPK[2] = allocateMemory(RS2(0xc00));
	RACE_FLAMEX_BPK[3] = allocateMemory(RS2(0xc00));
	RACE_FLAMEX_BPK[4] = allocateMemory(RS2(0xc00));
	RACE_FLAMEX_BPK[5] = allocateMemory(RS2(0xc00));
	RACE_MINES1A_BPK = allocateMemory(RS2(0x140)); // 8x8 x5 frames classic
	RACE_BLOWI_BPK = allocateMemory(RS2(0x600)); // 16x16 x6 frames classic
	RACE_SHOTS_BPK = allocateMemory(RS2(0x480)); // 8x8 x18 frames classic
	RACE_OBSTACLE_BPK = allocateMemory(RS2(0x800)); // 16x16 x8 frames classic
	RACE_PEDESTR_BPK = allocateMemory(RS2(0x2400)); // 16x16 x36 frames classic
	RACE_SPLATX_BPK[0] = allocateMemory(RS2(0x800)); // 16x16 x8 frames classic
	RACE_SPLATX_BPK[1] = allocateMemory(RS2(0x800));
	RACE_ROCKETX_BPK[0] = allocateMemory(RS2(0x1800)); // 16x16 x24 frames classic
	RACE_ROCKETX_BPK[1] = allocateMemory(RS2(0x1800));
	RACE_BURN1A_BPK = allocateMemory(RS2(0x800)); // 16x16 x8 frames classic
	RACE_SMOKE_BPK = allocateMemory(RS2(0xc0)); // 8x8 x3 frames classic
}

void race_free(void){

	dRMemory_free(TRX_IMA);
	dRMemory_free(TRX_MAS);
	dRMemory_free(TRX_VAI);
	dRMemory_free(TRX_LR1);
	dRMemory_free(track_object_data_buf);
	dRMemory_free(BACKBUFFER-RACE_BB_STRIDE);
	dRMemory_free(RACE_HUD_PANEL_BUFFER-RACE_BB_STRIDE);
	dRMemory_free((__POINTER__)car_spin_sprites);
	dRMemory_free(GEN_FLA_BPK);
	dRMemory_free(SIDEBOM1_BPK);
	dRMemory_free(GEN_LAM_BPK);
	dRMemory_free(DAMSLID_BPK);
	dRMemory_free(GEN_MES_BPK);
	dRMemory_free(CPY_GEN_MES_BPK);
	dRMemory_free(RASTI1_BPK);
	dRMemory_free(GOALNUM2_BPK);
	dRMemory_free(RACE_FLAMEX_BPK[0]);
	dRMemory_free(RACE_FLAMEX_BPK[1]);
	dRMemory_free(RACE_FLAMEX_BPK[2]);
	dRMemory_free(RACE_FLAMEX_BPK[3]);
	dRMemory_free(RACE_FLAMEX_BPK[4]);
	dRMemory_free(RACE_FLAMEX_BPK[5]);
	dRMemory_free(RACE_MINES1A_BPK);
	dRMemory_free(RACE_BLOWI_BPK);
	dRMemory_free(RACE_SHOTS_BPK);
	dRMemory_free(RACE_OBSTACLE_BPK);
	dRMemory_free(RACE_PEDESTR_BPK);
	dRMemory_free(RACE_SPLATX_BPK[0]);
	dRMemory_free(RACE_SPLATX_BPK[1]);
	dRMemory_free(RACE_ROCKETX_BPK[0]);
	dRMemory_free(RACE_ROCKETX_BPK[1]);
	dRMemory_free(RACE_BURN1A_BPK);
	dRMemory_free(RACE_SMOKE_BPK);
	dRMemory_free((__POINTER__)trig_lookup_table);
	dRMemory_free((__POINTER__)cos_lookup_table);
}
