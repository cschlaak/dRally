#include "drally.h"
#include "drally_structs_free.h"

static void buffer_reverse_in_place(__POINTER__ ptr, __DWORD__ dim){

	int		n;

	n = -1;
	while(++n < (int)(dim/2)) switch_b(ptr+n, ptr+dim-n-1);
}

static void buffer_swap(__POINTER__ ptr1, __POINTER__ ptr2, int dim){

	int		n;

	n = -1;
	while(++n < dim) switch_b(ptr1+n, ptr2+n);
}

// REVERSE TRACK
void race_reverse_track_mode(void){

	__DWORD__ 		u_tmp;
	int 		i, j, dim, m, n;
	track_texture_t * 	q;
	__BYTE__ 		b_tmp;
	__POINTER__ 	spins;
	car_state_t * 	car_state_list;

	car_state_list = racers;

	// TRX_IMA is native resolution (RS2() the pixel count) -- TRX_MAS
	// (collision map) and the rest below stay world-space/classic-sized.
	buffer_reverse_in_place(TRX_IMA, RS2(TRX_WIDTH*TRX_HEIGHT));
	buffer_reverse_in_place(TRX_MAS, TRX_WIDTH*TRX_HEIGHT);
	buffer_reverse_in_place(TRX_VAI, TRX_WIDTH_QTR*TRX_HEIGHT_QTR);
	buffer_reverse_in_place(TRX_LR1, TRX_WIDTH_QTR*TRX_HEIGHT_QTR);

	// Each car's 96-frame spin block: a flat reversal of the whole block
	// (turns every frame by 180 degrees and reverses the frame order), then
	// the frame order of each half (frames 0-47 and 48-95) is reversed again.
	// Sizes are in sizeof(img40x40) (one frame) / sizeof(car_spins_t) (one
	// car's block), so this pure byte-level permutation stays correct for
	// the native (RS_X(40) x RS_Y(40) per frame) car_spin_sprites.
	n = -1;
	while(++n < 4){

		spins = (__POINTER__)car_spin_sprites[n];

		buffer_reverse_in_place(spins, sizeof(car_spins_t));

		i = -1;
		while(++i < 24) buffer_swap(spins+i*sizeof(img40x40), spins+(47-i)*sizeof(img40x40), sizeof(img40x40));

		i = -1;
		while(++i < 24) buffer_swap(spins+(48+i)*sizeof(img40x40), spins+(95-i)*sizeof(img40x40), sizeof(img40x40));
	}

	// RACE_PEDESTR_BPK is now native (RS2(0x100) bytes/frame, 16x16
	// classic); frame count (0x24 = 36) is unchanged. Same per-frame
	// flat-reversal pattern as car_spin_sprites' block 1 above, just scaled.
	j = -1;
	while(++j < 0x24){

		i = -1;
		while(++i < RS2(0x100)/2){

			b_tmp = RACE_PEDESTR_BPK[RS2(0x100)*j+i];
			RACE_PEDESTR_BPK[RS2(0x100)*j+i] = RACE_PEDESTR_BPK[RS2(0x100)*j+RS2(0x100)-1-i];
			RACE_PEDESTR_BPK[RS2(0x100)*j+RS2(0x100)-1-i] = b_tmp;
		}
	}

	n = -1;
	while(++n < 4){

		car_state_list[n].XLocation = (float)(int)(TRX_WIDTH-1-(int)(double)car_state_list[n].XLocation);
		car_state_list[n].YLocation = (float)(int)(TRX_HEIGHT-1-(int)(double)car_state_list[n].YLocation);
		car_state_list[n].ImgIndex = (car_state_list[n].ImgIndex+48)%96;
		car_state_list[n].PrevDirection = (float)(3.75*(double)(int)car_state_list[n].ImgIndex);
		car_state_list[n].Direction = (float)(3.75*(double)(int)car_state_list[n].ImgIndex);
		car_state_list[n].ImgOffset = car_state_list[n].ImgIndex*sizeof(img40x40)+n*sizeof(car_spins_t);
	}

	n = -1;
	while(++n < 0x10){

		if((int)PICKUP_SLOT(n).x > 0){
		
			PICKUP_SLOT(n).x = TRX_WIDTH-1-PICKUP_SLOT(n).x;
		}
				
		if((int)PICKUP_SLOT(n).y > 0){
		
			PICKUP_SLOT(n).y = TRX_HEIGHT-1-PICKUP_SLOT(n).y;
		}
	}

	n = -1;
	while(++n < 0x14){

		if(spectators[n].x > 0){
		
			spectators[n].x = TRX_WIDTH-1-spectators[n].x-0x10;
		}

		if(spectators[n].y > 0){
		
			spectators[n].y = TRX_HEIGHT-1-spectators[n].y-0x10;
		}
	}

	n = -1;
	while(++n < (int)num_track_objects){

		X_coord_table[n] = TRX_WIDTH-1-X_coord_table[n];
		Y_coord_table[n] = TRX_HEIGHT-1-Y_coord_table[n];
	}

	m = -1;
	while(++m < NUM_OF_OBJECTS){

		n = -1;
		while(++n < track_3d_objects[m].PointsN){

			track_3d_objects[m].CONST_X___8[n] = 0-track_3d_objects[m].CONST_X___8[n];
			track_3d_objects[m].CONST_Y_134[n] = 0-track_3d_objects[m].CONST_Y_134[n];
		}

		u_tmp = 0-track_3d_objects[m].BoundX1;
		track_3d_objects[m].BoundX1 = (int)(-1.0*(double)(int)track_3d_objects[m].BoundX0);
		track_3d_objects[m].BoundX0 = u_tmp;

		u_tmp = 0-track_3d_objects[m].BoundY1;
		track_3d_objects[m].BoundY1 = (int)(-1.0*(double)(int)track_3d_objects[m].BoundY0);
		track_3d_objects[m].BoundY0 = u_tmp;

		track_3d_objects[m].TRX_X = TRX_WIDTH-1-track_3d_objects[m].TRX_X;
		track_3d_objects[m].TRX_Y = TRX_HEIGHT-1-track_3d_objects[m].TRX_Y;
	} // w

	i = -1;
	while(++i < NUM_OF_TEXTURES){

		q = &track_textures[i];

		q->XPos = 0x100*(TRX_WIDTH-1)-q->XPos-q->width*q->Depth;
		q->YPos = 0x100*(TRX_HEIGHT-1)-q->YPos-q->height*q->Depth;

		dim = q->width*q->height;
		j = -1;
		while(++j < dim/2){

			b_tmp = track_object_data_buf[q->offset+j];
			track_object_data_buf[q->offset+j] = track_object_data_buf[dim+q->offset-j-1];
			track_object_data_buf[dim+q->offset-j-1] = b_tmp;
		}
	}

	return;
}
