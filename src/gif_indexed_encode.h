#ifndef __GIF_INDEXED_ENCODE_H
#define __GIF_INDEXED_ENCODE_H

#include "types.h"

/*
	Writes width x height palette-index bytes as a single-image, non-interlaced
	GIF with a 256-colour global table (rgb: 0x300 bytes, 8 bits per channel) --
	exactly the variant gif_indexed_decode.c reads, so the index values come
	back unchanged; the colours are only for image editors. 1 on success.
*/
int gif_indexed_encode_file(const char * path, const __BYTE__ * pixels, int width, int height, const __BYTE__ * rgb);

#endif
