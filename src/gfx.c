#include "drally.h"
#include "drmath.h"


// Scaled along with the native Y range these scanline tables need to index
// (see the X/Y scaling at the top of each gfx_triangle_draw_* entry point
// below) -- OFFSET's classic value was exactly at capacity for the classic
// Y range, so scaling Y without widening these would let an off-screen
// vertex index out of bounds.
// Also scaled by the maximum race view zoom (race_view.c), whose virtual
// screen is up to RACE_VIEW_ZOOM_HALF_MAX/2 times taller.
#define OFFSET RS_Y(400*RACE_VIEW_ZOOM_HALF_MAX/2)

static int scanline_left_a[RS_Y(1000*RACE_VIEW_ZOOM_HALF_MAX/2)];
static int scanline_right_a[RS_Y(1000*RACE_VIEW_ZOOM_HALF_MAX/2)];
static int scanline_left_b[RS_Y(1000*RACE_VIEW_ZOOM_HALF_MAX/2)];
static int scanline_right_b[RS_Y(1000*RACE_VIEW_ZOOM_HALF_MAX/2)];

static int raster_bounds_clip_y(int * min_y, int * max_y){

    if((*min_y < 0x00)&&(*max_y <= (*min_y = 0x00))) return 0;
    if((*max_y > RS_Y(WORLD_SCREEN_H))&&(*min_y >= (*max_y = RS_Y(WORLD_SCREEN_H)))) return 0;

    return !(*min_y == *max_y);
}

static void scanline_edge_interpolate_float(int y_bias, int low_y_x, int low_y, int high_y_x, int high_y, float * scanline_dst){

    float       delta_x, start_x;
    int         row_index, delta_y, start_y;


    start_x = (float)low_y_x;
    start_y = low_y;
    delta_x = (float)high_y_x-start_x;
	delta_y = high_y-start_y;

	if(delta_y != 0){

        row_index = -1;
		while(++row_index < (delta_y+y_bias)) scanline_dst[start_y+OFFSET+row_index] = start_x+(float)row_index*delta_x/(float)delta_y+0.5f;
	}
}

static void scanline_edge_interpolate_fixed(int y_bias, int low_y_x, int low_y, int high_y_x, int high_y, int * scanline_dst){

	int 	    step_fixed, start_fixed;
    int         row_index, delta_x, delta_y, start_x, start_y;


    start_x = low_y_x;
    start_y = low_y;
    delta_x = high_y_x-start_x;
	delta_y = high_y-start_y;

	if(delta_y != 0){

		step_fixed = (delta_x<<0x10)/delta_y;
		start_fixed = (start_x<<0x10)+0x8000;

        row_index = -1;
		while(++row_index < (delta_y+y_bias)) scanline_dst[start_y+OFFSET+row_index] = start_fixed+row_index*step_fixed;
	}
}

static void triangle_vertices_sort_by_y(int * X1, int * Y1, int * Z1, int * X2, int * Y2, int * Z2, int * X3, int * Y3, int * Z3){

    int     low_index, high_index, sorted_args[9];

	if(Z3) sorted_args[0] = *Z3;
	sorted_args[1] = *Y3;
	sorted_args[2] = *X3;
	if(Z2) sorted_args[3] = *Z2;
	sorted_args[4] = *Y2;
	sorted_args[5] = *X2;
    if(Z1) sorted_args[6] = *Z1;
    sorted_args[7] = *Y1;
    sorted_args[8] = *X1;

    low_index = (*Y1 < *Y2) ? !(*Y2 < *Y3) : 2*!(*Y1 < *Y3);
    high_index = (*Y1 < *Y2) ? 2*(*Y1 < *Y3) : (*Y2 < *Y3);

   *X1 = sorted_args[3*high_index+2];
   *Y1 = sorted_args[3*high_index+1];
   if(Z1) *Z1 = sorted_args[3*high_index];
   *X2 = sorted_args[3*(3-(low_index+high_index))+2];
   *Y2 = sorted_args[3*(3-(low_index+high_index))+1];
   if(Z2) *Z2 = sorted_args[3*(3-(low_index+high_index))];
   *X3 = sorted_args[3*low_index+2];
   *Y3 = sorted_args[3*low_index+1];
   if(Z3) *Z3 = sorted_args[3*low_index];
}

// Trees
void gfx_triangle_draw_textured(int Z3, int Y3, int X3, int Z2, int Y2, int X2, int Z1, int Y1, int X1){

    int     mid_y, shade, shade_step, TREE_XL, TREE_XR;

    // X/Y are classic screen-space from every caller; scale once here so
    // the whole rasterizer (and every caller in race_render_track_objects.c/
    // race_render_shadows.c/race_render_cars.c's headlights) works in
    // native terms without each call site needing its own scaling. Z is a
    // color/shade index here, not a coordinate -- left untouched.
    X1 = RS_X(X1); Y1 = RS_Y(Y1); X2 = RS_X(X2); Y2 = RS_Y(Y2); X3 = RS_X(X3); Y3 = RS_Y(Y3);

    triangle_vertices_sort_by_y(&X1, &Y1, &Z1, &X2, &Y2, &Z2, &X3, &Y3, &Z3);

    scanline_edge_interpolate_fixed(0, X1, Y1, X2, Y2, scanline_left_a);
    scanline_edge_interpolate_fixed(0, X2, Y2, X3, Y3, scanline_left_a);
    scanline_edge_interpolate_fixed(0, X1, Y1, X3, Y3, scanline_right_a);
    scanline_edge_interpolate_fixed(1, Z1, Y1, Z2, Y2, scanline_left_b);
    scanline_edge_interpolate_fixed(1, Z2, Y2, Z3, Y3, scanline_left_b);
    scanline_edge_interpolate_fixed(1, Z1, Y1, Z3, Y3, scanline_right_b);

    if(raster_bounds_clip_y(&Y1, &Y3)){

        int* LEFT = &scanline_right_a[OFFSET];
        int* RIGHT = &scanline_left_a[OFFSET];
        int* BOTTOM = &scanline_left_b[OFFSET];
        int* TOP = &scanline_right_b[OFFSET];
        unsigned char* dest = &BACKBUFFER[RACE_BB_MARGIN];

        // shade gradient per pixel, sampled on the middle row
        mid_y = (Y1 + Y3) / 2;
        shade_step = (LEFT[mid_y] - RIGHT[mid_y]) >> 0x10;
        shade_step = (shade_step != 0) ? (TOP[mid_y] - BOTTOM[mid_y]) / shade_step : 0;

        while (Y1 < Y3) {

            TREE_XL = dRMath_min_i(LEFT[Y1], RIGHT[Y1]) >> 0x10;
            TREE_XL = dRMath_max_i(TREE_XL, RS_X(WORLD_VIEW_X));
            TREE_XR = dRMath_max_i(LEFT[Y1], RIGHT[Y1]) >> 0x10;
            TREE_XR = dRMath_min_i(TREE_XR, RS_X(WORLD_SCREEN_W));
            shade = (LEFT[Y1] < RIGHT[Y1]) ? TOP[Y1] : BOTTOM[Y1];

            // Span loops walk a pointer (these cover most of the race view's
            // pixels, especially zoomed out).
            if (TREE_XL < TREE_XR) {

                unsigned char* span = dest + RACE_BB_STRIDE * Y1 + TREE_XL;
                unsigned char* span_end = span + (TREE_XR - TREE_XL);

                while (span_end - span >= 4) {	// unrolled: in unoptimized builds the loop overhead dominates

                    span[0] = shade >> 0x10; shade += shade_step;
                    span[1] = shade >> 0x10; shade += shade_step;
                    span[2] = shade >> 0x10; shade += shade_step;
                    span[3] = shade >> 0x10; shade += shade_step;
                    span += 4;
                }

                while (span < span_end) {

                    *span++ = shade >> 0x10;
                    shade += shade_step;
                }
            }

            Y1++;
        }
    }
}

// Objects
void gfx_triangle_draw_filled(__BYTE__ fill_color, int Y3, int X3, int Y2, int X2, int Y1, int X1){

    int     OBJ_XL, OBJ_XR;

    // X/Y are classic screen-space from every caller -- see the identical
    // comment in gfx_triangle_draw_textured() above.
    X1 = RS_X(X1); Y1 = RS_Y(Y1); X2 = RS_X(X2); Y2 = RS_Y(Y2); X3 = RS_X(X3); Y3 = RS_Y(Y3);

    triangle_vertices_sort_by_y(&X1, &Y1, NULL, &X2, &Y2, NULL, &X3, &Y3, NULL);

    scanline_edge_interpolate_fixed(0, X1, Y1, X2, Y2, scanline_left_a);
    scanline_edge_interpolate_fixed(0, X2, Y2, X3, Y3, scanline_left_a);
    scanline_edge_interpolate_fixed(0, X1, Y1, X3, Y3, scanline_right_a);

    if(raster_bounds_clip_y(&Y1, &Y3)){

        int* LEFT = &scanline_right_a[OFFSET];
        int* RIGHT = &scanline_left_a[OFFSET];
        unsigned char* dest = &BACKBUFFER[RACE_BB_MARGIN];

        while (Y1 < Y3) {

            OBJ_XL = dRMath_min_i(LEFT[Y1], RIGHT[Y1]) >> 0x10;
            OBJ_XL = dRMath_max_i(OBJ_XL, RS_X(WORLD_VIEW_X));
            OBJ_XR = dRMath_max_i(LEFT[Y1], RIGHT[Y1]) >> 0x10;
            OBJ_XR = dRMath_min_i(OBJ_XR, RS_X(WORLD_SCREEN_W));

            if (OBJ_XL < OBJ_XR) memset(dest + RACE_BB_STRIDE * Y1 + OBJ_XL, fill_color, OBJ_XR - OBJ_XL);

            Y1++;
        }
    }
}

// Shadows
void gfx_triangle_draw_shaded(__BYTE__ * shade_table, int Y3, int X3, int Y2, int X2, int Y1, int X1){

    int     SHD_XL, SHD_XR;

    // X/Y are classic screen-space from every caller (shadows, and car
    // headlights via race_render_cars.c) -- see the identical comment in
    // gfx_triangle_draw_textured() above.
    X1 = RS_X(X1); Y1 = RS_Y(Y1); X2 = RS_X(X2); Y2 = RS_Y(Y2); X3 = RS_X(X3); Y3 = RS_Y(Y3);

    triangle_vertices_sort_by_y(&X1, &Y1, NULL, &X2, &Y2, NULL, &X3, &Y3, NULL);

    scanline_edge_interpolate_fixed(0, X1, Y1, X2, Y2, scanline_left_a);
	scanline_edge_interpolate_fixed(0, X2, Y2, X3, Y3, scanline_left_a);
	scanline_edge_interpolate_fixed(0, X1, Y1, X3, Y3, scanline_right_a);

    if(raster_bounds_clip_y(&Y1, &Y3)){

        int* LEFT = &scanline_right_a[OFFSET];
        int* RIGHT = &scanline_left_a[OFFSET];
        unsigned char* dest = &BACKBUFFER[RACE_BB_MARGIN];

        while (Y1 < Y3) {

            SHD_XL = dRMath_min_i(LEFT[Y1], RIGHT[Y1]) >> 0x10;
            SHD_XL = dRMath_max_i(SHD_XL, RS_X(WORLD_VIEW_X));
            SHD_XR = dRMath_max_i(LEFT[Y1], RIGHT[Y1]) >> 0x10;
            SHD_XR = dRMath_min_i(SHD_XR, RS_X(WORLD_SCREEN_W));

            if (SHD_XL < SHD_XR) {

                unsigned char* span = dest + RACE_BB_STRIDE * Y1 + SHD_XL;
                unsigned char* span_end = span + (SHD_XR - SHD_XL);

                while (span_end - span >= 4) {	// unrolled, see gfx_triangle_draw_textured()

                    span[0] = shade_table[span[0]];
                    span[1] = shade_table[span[1]];
                    span[2] = shade_table[span[2]];
                    span[3] = shade_table[span[3]];
                    span += 4;
                }

                while (span < span_end) {

                    *span = shade_table[*span];
                    span++;
                }
            }

            Y1++;
        }
	}
}
