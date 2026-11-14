#include "drally.h"
#include "bpk.h"
#include "drally_structs_free.h"
#include "drmemory.h"

	static __BYTE__ cinem_bitbuf[0x101];
	static __BYTE__ cinem_bitbuf_byte;
	static pal256_t cinem_palette;

	static __BYTE__ * DecodedFrame;
	static __BYTE__ * EncodedFrame;
	static __DWORD__ cinem_num_frames;
	static __BYTE__ * cinem_frame_sfx;
	static __BYTE__ * cinem_frame_offsets;
	static __BYTE__ * cinem_lzw_table_c;
	static __BYTE__ * cinem_lzw_table_b;
	static __DWORD__ * cinem_lzw_table_d;
	static __DWORD__ cinem_bits_width;
	static __DWORD__ cinem_dict_size;
	static __DWORD__ LOC_RESET;
	static __DWORD__ LOC_END;
	static __DWORD__ cinem_dict_end;
	static __BYTE__ * cinem_bitbuf_ptr;

static __DWORD__ cinem_byte_count = 0;
static __DWORD__ cinem_bits_left = 0;
static __DWORD__ read_p = 0;
static __DWORD__ write_p = 0;
static __DWORD__ cinem_frame_idx = 0;

static __DWORD__ cinem_read_bits(void){

	__DWORD__ 	n, rslt;

	if(cinem_bits_left == 0){

		if(cinem_byte_count == 0){

			cinem_byte_count = EncodedFrame[read_p++];
			cinem_bitbuf_ptr = cinem_bitbuf;

			n = -1;
			while(++n < cinem_byte_count) cinem_bitbuf[n] = EncodedFrame[read_p++];
		}

		if(cinem_byte_count) cinem_byte_count--;
		cinem_bitbuf_byte = *cinem_bitbuf_ptr++;
		cinem_bits_left += 8;
	}

	rslt = cinem_bitbuf_byte>>(8-cinem_bits_left);

	while(cinem_bits_left < cinem_bits_width){

		if(cinem_byte_count == 0){

			cinem_byte_count = EncodedFrame[read_p++];
			cinem_bitbuf_ptr = cinem_bitbuf;

			n = -1;
			while(++n < cinem_byte_count) cinem_bitbuf[n] = EncodedFrame[read_p++];
		}

		if(cinem_byte_count) cinem_byte_count--;
		cinem_bitbuf_byte = *cinem_bitbuf_ptr++;
		cinem_bits_left += 8;
		rslt |= cinem_bitbuf_byte<<(cinem_bits_left-8);
	}

	cinem_bits_left -= cinem_bits_width;
  
	return rslt&~(-1<<cinem_bits_width);
}

static void cinem_lzw_decompress(void){

	__DWORD__ 	r, n, df_bits, next, val, code, prev_code;

	read_p = write_p = val = cinem_byte_count = cinem_bits_left = 0;

	n = -1;
	while(++n < 0x100){

		cinem_palette[n].r = EncodedFrame[read_p++];
		cinem_palette[n].g = EncodedFrame[read_p++];
		cinem_palette[n].b = EncodedFrame[read_p++];
	}

	df_bits = EncodedFrame[read_p++];
	cinem_lzw_table_c = allocateMemory(0x1001*sizeof(__BYTE__));
	cinem_lzw_table_b = allocateMemory(0x1001*sizeof(__BYTE__));
	cinem_lzw_table_d = (__DWORD__ *)allocateMemory(0x1001*sizeof(__DWORD__));
	cinem_bits_width = df_bits+1;
	cinem_dict_size = 2<<df_bits;
	cinem_dict_end = (1<<df_bits)+2;
	LOC_RESET = 1<<df_bits;
	LOC_END = (1<<df_bits)+1;
	
	n = r = prev_code = 0;
	while((next = cinem_read_bits()) != LOC_END){

		if(next == LOC_RESET){

			if(!r&&++r){

				cinem_bits_width = df_bits+1;
				cinem_dict_size = 2<<df_bits;
				cinem_dict_end = (1<<df_bits)+2;
			}
		}
		else {

			if(r&&!--r){

				DecodedFrame[write_p++] = prev_code = val = next%cinem_dict_end;
			}
			else {

				code = next;

				if(code >= cinem_dict_end){
				
					code = prev_code;
					cinem_lzw_table_c[n++] = val;
				}

				while(code >= ((1u<<df_bits)+2)){

					cinem_lzw_table_c[n++] = cinem_lzw_table_b[code];
					code = cinem_lzw_table_d[code];
				}

				cinem_lzw_table_c[n++] = code;

				if(cinem_dict_size > cinem_dict_end){

					cinem_lzw_table_b[cinem_dict_end] = val = code;
					cinem_lzw_table_d[cinem_dict_end] = prev_code;
					prev_code = next;
					cinem_dict_end++;
				}

				if((cinem_dict_size <= cinem_dict_end)&&(cinem_bits_width < 0xc)){

					cinem_bits_width++;
					cinem_dict_size *= 2;
				}

				while(n > 0) DecodedFrame[write_p++] = cinem_lzw_table_c[--n];
			}
		}
	}

	dRMemory_free(cinem_lzw_table_c);
	dRMemory_free(cinem_lzw_table_b);
	dRMemory_free((__POINTER__)cinem_lzw_table_d);
}

void cinem_play_with_music(
		const char * 	a_haf_file,
		int 			a_msx_fmt,		// 1 - S3M
		const char * 	a_msx_file,
		int		 		a_sfx_fmt,		// 2 - XM
		const char * 	a_sfx_file,
		int 			a_skip,
		int 			a_height){

	// in dr implementation video frame is cropped beginning from the top if a_height is less than 120

	__DWORD__ 	ch_n, n, skipped;
	__DWORD__ 	frame_start, frame_size;
	pal256_t 	pal;
	char 	buffer[0x100];
	FILE *	fd;

    __DWORD__   time;
    double  seconds;
	int 	total_length;
	__POINTER__ encoded;
	size_t encoded_size;

	strcat(strcpy(buffer, cdrom_drive_path), a_haf_file);
	DecodedFrame = allocateMemory(0xfa00);	// 320x200
	EncodedFrame = allocateMemory(0xfa00);	// 320x200

	if(a_msx_fmt) dRally_Sound_load(a_msx_fmt, a_msx_file, a_sfx_fmt, a_sfx_file, 6);

	system_exit_flag_set();
	__VGA13_SETMODE();
	system_game_state_set_with_exit_hook(70, 1);

	if(a_msx_fmt){
	
		dRally_Sound_setSampleRate(SOUND_MIX_RATE);
		dRally_Sound_play();
	}

	fd = strupr_fopen(buffer, "rb");
	cinem_num_frames = 0;
	fread(&cinem_num_frames, 2, 1, fd);
	cinem_num_frames = SDL_Swap32LE(cinem_num_frames);
	cinem_frame_sfx = allocateMemory(cinem_num_frames);
	cinem_frame_offsets = allocateMemory(cinem_num_frames);
	fread(cinem_frame_sfx, cinem_num_frames, 1, fd);
	fread(cinem_frame_offsets, cinem_num_frames, 1, fd);

	// TOTAL LENGTH
	total_length = 0;
	n = -1;
	while(++n < cinem_num_frames) total_length += cinem_frame_offsets[n];
	printf("[dRally.CINEM] HAF: %s\n", a_haf_file);
	printf("[dRally.CINEM] Frames: %d, Length: %d [%.2fs]\n", cinem_num_frames, total_length, (double)total_length/70.0/*71.4285714286*/);

	DISPLAY_CLEAR_PALETTE();
	encoded = bpa_read_entry_alloc("MENU.BPA", "FRAMES.BPK", &encoded_size);
	bpk_decode4_safe(0x300, 0, (__POINTER__)&pal, encoded, encoded_size);
	bpk_decode4_safe(0xfa00, 0x300, VGA13_ACTIVESCREEN, encoded, encoded_size);
	dRMemory_free(encoded);
	__VGA13_PRESENTSCREEN__();

	n = -1;
	while(++n < 0x10) __DISPLAY_SET_PALETTE_COLOR(pal[n].b, pal[n].g, pal[n].r, n);

	__VGA13_PRESENTSCREEN__();
    time = (Uint32)SDL_GetTicks();

	ch_n = 0;
	cinem_frame_idx = -1;
	while((++cinem_frame_idx < cinem_num_frames)&&!(skipped = (a_skip&&input_poll_key()))){

		frame_start = __GET_FRAME_COUNTER();
		frame_size = 0;
		fread(&frame_size, 2, 1, fd);
		frame_size = SDL_Swap32LE(frame_size);
		fread(EncodedFrame, frame_size, 1, fd);
		cinem_lzw_decompress();
		n = cinem_frame_offsets[cinem_frame_idx]+frame_start;

		if(__GET_FRAME_COUNTER() >= n) n = __GET_FRAME_COUNTER()+1;

		while(__GET_FRAME_COUNTER() < n);

		n = 0xf;
		while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(cinem_palette[n].b, cinem_palette[n].g, cinem_palette[n].r, n);

		if(a_height > 0x78) a_height = 0x78;
		memcpy(VGA13_ACTIVESCREEN+((200-a_height)/2)*320, DecodedFrame+((0x78-a_height)/2)*320, a_height*320);
		__VGA13_PRESENTSCREEN__();

		if(cinem_frame_sfx[cinem_frame_idx]){

			dRally_Sound_pushEffect(++ch_n, cinem_frame_sfx[cinem_frame_idx], 0, 0x10000, 0x10000, 0x8000);
			ch_n %= 6;
		}
	}

	if(!skipped){

		time = (Uint32)SDL_GetTicks()-time;
		seconds = (double)time/1000.0;
		printf("[dRally.CINEM] Real playing time: %.2fs\n", seconds);
	}

	fclose(fd);
	DISPLAY_CLEAR_PALETTE();
		
	n = 0;
	while(n < 6) dRally_Sound_freeEffectChannel(++n);

	dRMemory_free(DecodedFrame);
	dRMemory_free(EncodedFrame);
	dRMemory_free(cinem_frame_sfx);
	dRMemory_free(cinem_frame_offsets);
}
