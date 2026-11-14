#include "drally.h"
#include "drmemory.h"
#include "gif_indexed_decode.h"


typedef struct gif_dict_entry_s {
	__WORD__	prefix;
	__BYTE__	suffix;
} gif_dict_entry_t;

#define GIF_MAX_CODES 4096

static gif_dict_entry_t	gif_dict[GIF_MAX_CODES];
static __BYTE__			gif_trace_stack[GIF_MAX_CODES];

static const __BYTE__ *	gif_bitsrc;
static size_t				gif_bitsrc_size;
static size_t				gif_bitsrc_pos;
static __DWORD__			gif_bitbuf;
static int					gif_bitcount;

static void gif_bitreader_reset(const __BYTE__ * src, size_t src_size){

	gif_bitsrc = src;
	gif_bitsrc_size = src_size;
	gif_bitsrc_pos = 0;
	gif_bitbuf = 0;
	gif_bitcount = 0;
}

/* Returns the next `code_size`-bit code (LSB-first, standard GIF packing),
   or -1 once the flattened sub-block stream is exhausted mid-code. */
static int gif_read_code(int code_size){

	while(gif_bitcount < code_size){

		if(gif_bitsrc_pos >= gif_bitsrc_size) return -1;
		gif_bitbuf |= ((__DWORD__)gif_bitsrc[gif_bitsrc_pos++]) << gif_bitcount;
		gif_bitcount += 8;
	}

	{
		int code = (int)(gif_bitbuf & (((__DWORD__)1 << code_size) - 1));
		gif_bitbuf >>= code_size;
		gif_bitcount -= code_size;
		return code;
	}
}

/*
	Standard GIF LZW decompression (variable code width 9-12 bits, clear/
	end-of-information control codes) -- the same algorithm family as this
	project's own hand-rolled bpk.c decoder, just GIF's specific bit-packing
	and dictionary-reset convention. Writes exactly dst_size bytes (the
	caller already knows width*height from the image descriptor) and stops
	there even if the encoded stream has more to say, matching
	bpk_decode2_safe()'s "silent stop at dst_size" contract.
*/
static void gif_lzw_decode(const __BYTE__ * src, size_t src_size, int min_code_size, __BYTE__ * dst, __DWORD__ dst_size){

	int			clear_code = 1 << min_code_size;
	int			end_code = clear_code + 1;
	int			code_size = min_code_size + 1;
	int			next_code = end_code + 1;
	int			prev_code = -1;
	__DWORD__	out_pos = 0;

	gif_bitreader_reset(src, src_size);

	while(out_pos < dst_size){

		int			code = gif_read_code(code_size);
		int			stack_top = 0;
		int			trace_code;
		__BYTE__	first_byte;

		if(code < 0) asset_fatal_error("GIF: truncated LZW stream");

		if(code == clear_code){

			code_size = min_code_size + 1;
			next_code = end_code + 1;
			prev_code = -1;
			continue;
		}

		if(code == end_code) break;

		if(code < next_code){

			trace_code = code;
		}
		else if((code == next_code) && (prev_code >= 0)){

			trace_code = prev_code;
		}
		else {

			asset_fatal_error("GIF: invalid LZW code sequence");
			return;
		}

		while(trace_code > end_code){

			gif_trace_stack[stack_top++] = gif_dict[trace_code].suffix;
			trace_code = gif_dict[trace_code].prefix;
		}
		gif_trace_stack[stack_top++] = (__BYTE__)trace_code;
		first_byte = gif_trace_stack[stack_top-1];

		while((stack_top > 0) && (out_pos < dst_size)) dst[out_pos++] = gif_trace_stack[--stack_top];

		/* KwKwK case: the code named "one past the last assigned entry" means
		   "prev_code's string, plus its own first byte appended again". */
		if((code == next_code) && (out_pos < dst_size)) dst[out_pos++] = first_byte;

		if((prev_code >= 0) && (next_code < GIF_MAX_CODES)){

			gif_dict[next_code].prefix = (__WORD__)prev_code;
			gif_dict[next_code].suffix = first_byte;
			next_code++;
			if((next_code == (1 << code_size)) && (code_size < 12)) code_size++;
		}

		prev_code = code;
	}
}

static __WORD__ gif_read_u16le(const __BYTE__ * p){

	return (__WORD__)(p[0] | (p[1] << 8));
}

__POINTER__ gif_indexed_decode_file(const char * path, int * out_width, int * out_height){

	FILE *		fp;
	long		file_size;
	__BYTE__ *	file_data;
	size_t		idx;
	int			gct_flag, gct_size;
	int			width, height;
	__POINTER__	dst;
	__BYTE__ *	lzw_flat;
	__DWORD__	lzw_flat_size;

	fp = fopen(path, "rb");
	if(!fp){

		char err[0x100];
		sprintf(err, "GIF: cannot open %s", path);
		asset_fatal_error(err);
		return 0;
	}

	fseek(fp, 0, SEEK_END);
	file_size = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	if(file_size < 13){

		fclose(fp);
		asset_fatal_error("GIF: file too small to be valid");
		return 0;
	}

	file_data = allocateMemory((__DWORD__)file_size);
	if(fread(file_data, 1, (size_t)file_size, fp) != (size_t)file_size){

		fclose(fp);
		dRMemory_free(file_data);
		asset_fatal_error("GIF: short read");
		return 0;
	}
	fclose(fp);

	if(memcmp(file_data, "GIF87a", 6) != 0 && memcmp(file_data, "GIF89a", 6) != 0){

		dRMemory_free(file_data);
		asset_fatal_error("GIF: bad header signature");
		return 0;
	}

	gct_flag = (file_data[10] >> 7) & 1;
	gct_size = gct_flag ? (1 << ((file_data[10] & 7) + 1)) : 0;

	idx = 13 + (size_t)(3 * gct_size);

	/* Skip any Extension blocks (Graphic Control, Comment, Application,
	   ...) that might precede the Image Descriptor -- our own writer
	   (Pillow) doesn't emit any for a single still frame today, but
	   skipping them costs little and keeps this robust if that changes. */
	while((idx < (size_t)file_size) && (file_data[idx] == 0x21)){

		idx += 2; /* introducer + label */
		while(1){

			int block_len;
			if(idx >= (size_t)file_size){

				dRMemory_free(file_data);
				asset_fatal_error("GIF: truncated extension block");
				return 0;
			}
			block_len = file_data[idx++];
			if(block_len == 0) break;
			idx += (size_t)block_len;
		}
	}

	if((idx >= (size_t)file_size) || (file_data[idx] != 0x2c)){

		dRMemory_free(file_data);
		asset_fatal_error("GIF: no image descriptor found");
		return 0;
	}

	width = gif_read_u16le(file_data + idx + 5);
	height = gif_read_u16le(file_data + idx + 7);

	{
		__BYTE__ image_packed = file_data[idx + 9];
		int local_ct_flag = (image_packed >> 7) & 1;
		int interlace_flag = (image_packed >> 6) & 1;

		if(local_ct_flag || interlace_flag){

			dRMemory_free(file_data);
			asset_fatal_error("GIF: local color table / interlacing not supported (unexpected writer)");
			return 0;
		}
	}

	idx += 10;

	{
		int min_code_size = file_data[idx++];
		size_t sub_block_start = idx;
		__DWORD__ total_len = 0;

		/* First pass: total up the sub-block payload lengths so the flat
		   buffer can be allocated exactly once. */
		while(1){

			int block_len;
			if(sub_block_start >= (size_t)file_size){

				dRMemory_free(file_data);
				asset_fatal_error("GIF: truncated image data sub-blocks");
				return 0;
			}
			block_len = file_data[sub_block_start++];
			if(block_len == 0) break;
			total_len += (__DWORD__)block_len;
			sub_block_start += (size_t)block_len;
		}

		lzw_flat_size = total_len;
		lzw_flat = allocateMemory(lzw_flat_size ? lzw_flat_size : 1);

		{
			size_t		read_pos = idx;
			__DWORD__	write_pos = 0;

			while(1){

				int block_len = file_data[read_pos++];
				if(block_len == 0) break;
				memcpy(lzw_flat + write_pos, file_data + read_pos, (size_t)block_len);
				write_pos += (__DWORD__)block_len;
				read_pos += (size_t)block_len;
			}
		}

		dst = allocateMemory((__DWORD__)(width * height));
		gif_lzw_decode(lzw_flat, lzw_flat_size, min_code_size, dst, (__DWORD__)(width * height));
		dRMemory_free(lzw_flat);
	}

	dRMemory_free(file_data);

	*out_width = width;
	*out_height = height;
	return dst;
}
