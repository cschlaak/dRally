#include "pxl.h"

void pxlCopy(pxl_2D * dst, pxl_2D * src, pxl_Flags flags){

	int 	x_idx, y_idx;
	__BYTE__ 	pixel_byte;

	switch(flags){
	case PXL_ENTIRE:
		y_idx = -1;
		while(++y_idx < src->dimension.height){

			x_idx = -1;
			while(++x_idx < src->dimension.width){
				
				dst->data[dst->dimension.width*(dst->position.y+y_idx)+dst->position.x+x_idx] = src->data[src->dimension.width*(src->position.y+y_idx)+src->position.x+x_idx];
			}
		}
		break;
	case PXL_ENTIRE|PXL_CHROMA:
		y_idx = -1;
		while(++y_idx < src->dimension.height){

			x_idx = -1;
			while(++x_idx < src->dimension.width){

				pixel_byte = src->data[src->dimension.width*(src->position.y+y_idx)+src->position.x+x_idx];
				if(pixel_byte != src->chroma) dst->data[dst->dimension.width*(dst->position.y+y_idx)+dst->position.x+x_idx] = pixel_byte;
			}
		}
		break;
	case PXL_RECTANGLE:
		y_idx = -1;
		while(++y_idx < src->view.height){

			x_idx = -1;
			while(++x_idx < src->view.width){
				
				dst->data[dst->dimension.width*(dst->position.y+y_idx)+dst->position.x+x_idx] = src->data[src->dimension.width*(src->position.y+y_idx)+src->position.x+x_idx];
			}
		}
		break;
	case PXL_RECTANGLE|PXL_CHROMA:
		y_idx = -1;
		while(++y_idx < src->view.height){

			x_idx = -1;
			while(++x_idx < src->view.width){
				
				pixel_byte = src->data[src->dimension.width*(src->position.y+y_idx)+src->position.x+x_idx];
				if(pixel_byte != src->chroma) dst->data[dst->dimension.width*(dst->position.y+y_idx)+dst->position.x+x_idx] = pixel_byte;
			}
		}
		break;
	default:
		break;
	}
}

pxl_2D * pxlSetPosition(pxl_2D * dst, int x, int y){

	dst->position.x = x;
	dst->position.y = y;

	return dst;
}

pxl_2D * pxlSetRectangle(pxl_2D * dst, int width, int height){

	dst->view.width = width;
	dst->view.height = height;

	return dst;
}

void pxlSet(pxl_2D * dst, __POINTER__ data, int width, int height){

	dst->data = data;
	dst->dimension.width = width;
	dst->dimension.height = height;
	pxlSetPosition(dst, 0, 0);
	pxlSetRectangle(dst, width, height);
}

void pxlSetChroma(pxl_2D * dst, int c){

	dst->chroma = c&0xff;
}
