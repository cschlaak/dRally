#include "drally.h"



// SHADOWS
void race_render_shadows(void){

	int 	dist0, dist1, dist2, n;

	n = -1;
	while(++n < (int)num_shadows){	// NUM OF SHADOWS

		dist0 = abs(X_coord_table[shadow_vert_idx3[n]]-TRX_VIEWPORT_TL_X-WORLD_VIEW_CX);
		dist1 = abs(X_coord_table[shadow_vert_idx2[n]]-TRX_VIEWPORT_TL_X-WORLD_VIEW_CX);
		dist2 = abs(X_coord_table[shadow_vert_idx1[n]]-TRX_VIEWPORT_TL_X-WORLD_VIEW_CX);

		if((dist0 < WORLD_VIEW_CX)||(dist1 < WORLD_VIEW_CX)||(dist2 < WORLD_VIEW_CX)){

			dist0 = abs(Y_coord_table[shadow_vert_idx3[n]]-TRX_VIEWPORT_TL_Y-WORLD_VIEW_CY);
			dist1 = abs(Y_coord_table[shadow_vert_idx2[n]]-TRX_VIEWPORT_TL_Y-WORLD_VIEW_CY);
			dist2 = abs(Y_coord_table[shadow_vert_idx1[n]]-TRX_VIEWPORT_TL_Y-WORLD_VIEW_CY);

			if((dist0 < WORLD_VIEW_CY)||(dist1 < WORLD_VIEW_CY)||(dist2 < WORLD_VIEW_CY)){

				gfx_triangle_draw_shaded(
					VARJO_TAB,
					Y_coord_table[shadow_vert_idx1[n]]-TRX_VIEWPORT_TL_Y,
					X_coord_table[shadow_vert_idx1[n]]-TRX_VIEWPORT_TL_X+WORLD_VIEW_X,
					Y_coord_table[shadow_vert_idx2[n]]-TRX_VIEWPORT_TL_Y,
					X_coord_table[shadow_vert_idx2[n]]-TRX_VIEWPORT_TL_X+WORLD_VIEW_X,
					Y_coord_table[shadow_vert_idx3[n]]-TRX_VIEWPORT_TL_Y,
					X_coord_table[shadow_vert_idx3[n]]-TRX_VIEWPORT_TL_X+WORLD_VIEW_X);
			}
		}
	}
}
