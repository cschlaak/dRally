#ifndef __GIF_INDEXED_DECODE_H
#define __GIF_INDEXED_DECODE_H

/*
	Decodes a single-image, non-interlaced, 8-bit-palette GIF (exactly what
	tools/bpa.py's --extract-loose mode writes -- see convert_pngs_to_gif())
	into a raw index-byte buffer, discarding the color table entirely: the
	engine applies its own runtime VGA palette to these same index values,
	so only the pixel indices matter, never the GIF's own stored colors.

	Returns an allocateMemory()-obtained buffer of exactly width*height
	bytes (caller frees with dRMemory_free()); *out_width/*out_height
	receive the image's dimensions. Fatal-errors (via asset_fatal_error(),
	same non-recoverable exit(0x70) convention as bpa_entry.c) on a missing
	file or anything about the GIF that isn't exactly what our own writer
	produces (local color table, interlacing, multiple images, truncated
	data) -- this is not a general-purpose GIF reader.
*/
__POINTER__ gif_indexed_decode_file(const char * path, int * out_width, int * out_height);

#endif
