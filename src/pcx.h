#ifndef __PCX_H
#define __PCX_H

#include "drally.h"

// PCX screenshots (F12 in a race, the menu screenshot key)
#pragma pack(push,1)
typedef struct rgb888_s {
	__BYTE__ 	r;
	__BYTE__ 	g;
	__BYTE__ 	b;
} rgb888_t;

typedef struct pcx_header_s {

	__BYTE__ 	fixed_id;		// +00	The fixed header field valued at a hexadecimal 0x0A (= 10 in decimal).
	__BYTE__ 	version; 		// +01	The version number referring to the Paintbrush software release, which might be:
								//		0	PC Paintbrush version 2.5 using a fixed EGA palette
								//		2	PC Paintbrush version 2.8 using a modifiable EGA palette
								//		3	PC Paintbrush version 2.8 using no palette
								//		4	PC Paintbrush for Windows
								//		5	PC Paintbrush version 3.0, including 24-bit images
	__BYTE__ 	encoding;		// +02	The method used for encoding the image data. Can be:
								//		0	No encoding (rarely used)
								//		1	Run-length encoding (RLE)
	__BYTE__ 	depth;			// +03	The number of bits constituting one pixel in a plane. Possible values are:
								//		1	The image has two colors (monochrome)
								//		2	The image has four colors
								//		4	The image has 16 colors
								//		8	The image has 256 colors
	__WORD__	x_min;			// +04	The minimum x co-ordinate of the image position.
	__WORD__	y_min;			// +06	The minimum y co-ordinate of the image position.
	__WORD__	x_max;			// +08	The maximum x co-ordinate of the image position.
	__WORD__	y_max;			// +0a	The maximum y co-ordinate of the image position.
	__WORD__	h_dpi;			// +0c	The horizontal image resolution in DPI.
	__WORD__	v_dpi;			// +0e	The vertical image resolution in DPI.
	__BYTE__ 	ega_pal[0x30];	// +10 	The EGA palette for 16-color images.
	__BYTE__	rsrvd0; 		// +40	The first reserved field, usually set to zero.
	__BYTE__	planes;			// +41	The number of color planes constituting the pixel data. Mostly chosen to be 1, 3, or 4.
	__WORD__	scanline;		// +42	The number of bytes of one color plane representing a single scan line.
	__WORD__ 	col_mode;		// +44	The mode in which to construe the palette:
								//		1	The palette contains monochrome or color information
								//		2	The palette contains grayscale information
	__WORD__	screen_h;		// +46	The horizontal resolution of the source system's screen.
	__WORD__	screen_v;		// +48	The vertical resolution of the source system's screen.
	__BYTE__ 	rsrvd1[0x36];	// +4A	The second reserved field, intended for future extensions, and usually set to zero bytes.
} pcx_header_t;
#pragma pack(pop)

void pcx_screenshot_save(__POINTER__ screen, int width, int height);
void PCX_GET_PALETTE_COLOR(rgb888_t * dst, unsigned char n);

#endif // __PCX_H
