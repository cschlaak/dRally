#include "drally.h"
#include "gif_indexed_encode.h"

/*
	GIF LZW (8-bit minimum code size, codes of 9-12 bits, LSB first, in
	sub-blocks of up to 255 bytes) -- the counterpart of gif_lzw_decode() in
	gif_indexed_decode.c. Each code is written with the width the decoder
	will be using at that point: the decoder adds a table entry one code
	later than the encoder, so the width is the smallest one that holds
	next_code (the encoder's next free entry). A full table (4096 entries)
	is reset with a clear code.
*/

#define GIF_CLEAR_CODE	0x100
#define GIF_END_CODE	0x101
#define GIF_FIRST_CODE	0x102
#define GIF_MAX_CODE	0x1000
#define GIF_HASH_SIZE	0x2003		// prime, about twice GIF_MAX_CODE

typedef struct gif_writer_s {
	FILE * 		fp;
	__BYTE__ 	block[0xff];
	int 		block_len;
	__DWORD__ 	bits;
	int 		bit_count;
	int 		ok;
} gif_writer_t;

static int 		hash_key[GIF_HASH_SIZE];	// (prefix<<8)|byte, -1 = free
static __WORD__ hash_code[GIF_HASH_SIZE];

static void gif_put_byte(gif_writer_t * w, __BYTE__ b){

	w->block[w->block_len++] = b;

	if(w->block_len == 0xff){

		if((fputc(0xff, w->fp) == EOF)||(fwrite(w->block, 1, 0xff, w->fp) != 0xff)) w->ok = 0;
		w->block_len = 0;
	}
}

static void gif_put_code(gif_writer_t * w, int code, int width){

	w->bits |= (__DWORD__)code<<w->bit_count;
	w->bit_count += width;

	while(w->bit_count >= 8){

		gif_put_byte(w, (__BYTE__)w->bits);
		w->bits >>= 8;
		w->bit_count -= 8;
	}
}

static void gif_flush(gif_writer_t * w){

	if(w->bit_count > 0) gif_put_byte(w, (__BYTE__)w->bits);
	w->bits = 0;
	w->bit_count = 0;

	if(w->block_len > 0){

		if((fputc(w->block_len, w->fp) == EOF)||(fwrite(w->block, 1, w->block_len, w->fp) != (size_t)w->block_len)) w->ok = 0;
		w->block_len = 0;
	}

	if(fputc(0, w->fp) == EOF) w->ok = 0;	// block terminator
}

static int gif_code_width(int next_code){

	int 	width;

	width = 9;
	while((width < 12)&&((1<<width) < next_code)) width++;
	return width;
}

static void gif_hash_reset(void){

	memset(hash_key, 0xff, sizeof(hash_key));
}

static void gif_lzw_encode(gif_writer_t * w, const __BYTE__ * pixels, __DWORD__ count){

	__DWORD__ 	n;
	int 		prefix, next_code, key, slot;

	gif_hash_reset();
	next_code = GIF_FIRST_CODE;
	gif_put_code(w, GIF_CLEAR_CODE, 9);

	prefix = pixels[0];

	n = 0;
	while(++n < count){

		key = (prefix<<8)|pixels[n];
		slot = key%GIF_HASH_SIZE;

		while((hash_key[slot] != -1)&&(hash_key[slot] != key)) slot = (slot+1)%GIF_HASH_SIZE;

		if(hash_key[slot] == key){

			prefix = hash_code[slot];
			continue;
		}

		gif_put_code(w, prefix, gif_code_width(next_code));

		if(next_code < GIF_MAX_CODE){

			hash_key[slot] = key;
			hash_code[slot] = (__WORD__)next_code++;
		}
		else {

			gif_put_code(w, GIF_CLEAR_CODE, 12);
			gif_hash_reset();
			next_code = GIF_FIRST_CODE;
		}

		prefix = pixels[n];
	}

	gif_put_code(w, prefix, gif_code_width(next_code));
	gif_put_code(w, GIF_END_CODE, gif_code_width(next_code+1));
	gif_flush(w);
}

int gif_indexed_encode_file(const char * path, const __BYTE__ * pixels, int width, int height, const __BYTE__ * rgb){

	gif_writer_t 	w;
	__BYTE__ 		header[13];
	__BYTE__ 		descriptor[10];

	if((width <= 0)||(height <= 0)||(width > 0xffff)||(height > 0xffff)) return 0;
	if((w.fp = fopen(path, "wb")) == NULL) return 0;

	w.block_len = 0;
	w.bits = 0;
	w.bit_count = 0;
	w.ok = 1;

	memcpy(header, "GIF89a", 6);
	header[6] = (__BYTE__)width;
	header[7] = (__BYTE__)(width>>8);
	header[8] = (__BYTE__)height;
	header[9] = (__BYTE__)(height>>8);
	header[10] = 0xf7;		// global colour table, 8 bits per channel, 256 entries
	header[11] = 0;			// background colour
	header[12] = 0;			// aspect ratio
	if(fwrite(header, 1, 13, w.fp) != 13) w.ok = 0;
	if(fwrite(rgb, 1, 0x300, w.fp) != 0x300) w.ok = 0;

	descriptor[0] = 0x2c;
	descriptor[1] = descriptor[2] = descriptor[3] = descriptor[4] = 0;	// at 0, 0
	descriptor[5] = (__BYTE__)width;
	descriptor[6] = (__BYTE__)(width>>8);
	descriptor[7] = (__BYTE__)height;
	descriptor[8] = (__BYTE__)(height>>8);
	descriptor[9] = 0;		// no local colour table, not interlaced
	if(fwrite(descriptor, 1, 10, w.fp) != 10) w.ok = 0;

	if(fputc(8, w.fp) == EOF) w.ok = 0;	// LZW minimum code size
	gif_lzw_encode(&w, pixels, (__DWORD__)width*(__DWORD__)height);
	if(fputc(0x3b, w.fp) == EOF) w.ok = 0;	// trailer

	if(fclose(w.fp) != 0) w.ok = 0;
	if(!w.ok) remove(path);

	return w.ok;
}
