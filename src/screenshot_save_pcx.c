#include "drally.h"
#include "pcx.h"

static void pcx_newHeader(pcx_header_t * pcx_h){

	memset(pcx_h, 0, sizeof(pcx_header_t));
	pcx_h->fixed_id = 0xa;
}

// Saves an 8-bit screen (and the current palette) as the next free HS-PICnn.PCX.
void pcx_screenshot_save(__POINTER__ screen, int width, int height){

	int 			n;
	rgb888_t 		col;
	char 			fname[] = "HS-PIC00.PCX";
	pcx_header_t	pcx_h;

	pcx_newHeader(&pcx_h);
	pcx_h.version = 5;
	pcx_h.encoding = 1;
	pcx_h.depth = 8;
	pcx_h.x_max = width-1;
	pcx_h.y_max = height-1;
	pcx_h.planes = 1;
	pcx_h.scanline = width;
	pcx_h.col_mode = 1;
	pcx_h.x_max = SDL_Swap16LE(pcx_h.x_max);
	pcx_h.y_max = SDL_Swap16LE(pcx_h.y_max);
	pcx_h.scanline = SDL_Swap16LE(pcx_h.scanline);
	pcx_h.col_mode = SDL_Swap16LE(pcx_h.col_mode);

	n = 0;
	while((++n < 0x64)&&GET_FILE_SIZE(fname)){

		fname[6] = '0'+(n/0xa);
		fname[7] = '0'+(n%0xa);
	}

	pcx_file = fopen(fname, "wb");
	fwrite(&pcx_h, 1, sizeof(pcx_h), pcx_file);

	n = -1;
	while(++n < height) pcx_rle_row_encode(screen+width*n, width);

	fputc(0xc, pcx_file);

	n = -1;
	while(++n < 0x100){

		PCX_GET_PALETTE_COLOR(&col, n);
		fwrite(&col, sizeof(col), 1, pcx_file);
	}

	fclose(pcx_file);
}

// take menu screenshot
void screenshot_save_pcx(void){

	pcx_screenshot_save(VESA101_ACTIVESCREEN_PTR, MENU_W, 0x1e0);
}
