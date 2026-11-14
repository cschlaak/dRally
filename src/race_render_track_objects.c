#include "drally.h"
#include "drally_structs_free.h"
#include "drmath.h"
#include "drally_race.h"

static __DWORD__ render_obj_texture_idx;


	static __BYTE__ shade_table_dark[0x100];
	static __BYTE__ shade_table_mid[0x100];
	static __BYTE__ shade_table_light[0x100];


static __DWORD__ project_div_round(int numerator, int denominator){
//numerator(-171196, 106908), denominator(94, 299)

	__DWORD__ 	quotient;

	quotient = (int)(0x100*(__DWORD__)numerator)/denominator;

	return (int)(quotient+0x80)>>8;

//	return (256*numerator/denominator+128)/256;
}

// Tree vertex shade (0-7) from the vertex's model coordinates.
static __DWORD__ tree_vertex_shade(int model_x, int model_y){

	__BYTE__ 	shift;

	shift = 0x36*((100-model_x)>>8)+8;

	return abs((75*model_y)>>shift)&7;
}

static int objMap(int object_i){ return track_3d_objects[NUM_OF_OBJECTS-object_i-1].DrawOrder; }

// OBJECTS
void race_render_track_objects(void){

	__DWORD__ 		vertex_color_p3, vertex_color_p2, vertex_color_p1;
	int 		a, b, c, n, object_i, xi, yi;
	int 		X1, Y1, X2, Y2, X3, Y3;	// the triangle being drawn
	track_object_t *	p;
	track_texture_t * 	q;


	object_i = -1;
	while(++object_i < NUM_OF_OBJECTS){

		p = &track_3d_objects[objMap(object_i)];

		if(p->Hidden != 1){

			n = -1;
			while(++n < p->PointsN){

				//p->PointsX[n] = project_div_round(0x100*p->X_REL_VIEWPORT_CENTER+p->CONST_X___8[n], p->CONST_Z_260[n])+WORLD_VIEW_CX;
				//p->PointsY[n] = project_div_round(0x100*p->Y_REL_VIEWPORT_CENTER+p->CONST_Y_134[n], p->CONST_Z_260[n])+WORLD_VIEW_CY;

				p->PointsX[n] = WORLD_VIEW_CX+(256*(256*p->X_REL_VIEWPORT_CENTER+p->CONST_X___8[n])/p->CONST_Z_260[n]+128)/256;
				p->PointsY[n] = WORLD_VIEW_CY+(256*(256*p->Y_REL_VIEWPORT_CENTER+p->CONST_Y_134[n])/p->CONST_Z_260[n]+128)/256;
			}

			n = -1;
			while(++n < p->TrianglesN){

				X1 = p->PointsX[p->IndicesP1[n]];
				Y1 = p->PointsY[p->IndicesP1[n]];
				X2 = p->PointsX[p->IndicesP2[n]];
				Y2 = p->PointsY[p->IndicesP2[n]];
				X3 = p->PointsX[p->IndicesP3[n]];
				Y3 = p->PointsY[p->IndicesP3[n]];

				// back-face cull (screen-space winding)
				if((X2-X1)*(Y3-Y1)-((Y2-Y1)*(X3-X1)) <= 0){

					a = abs(X1-WORLD_VIEW_CX);
					b = abs(X2-WORLD_VIEW_CX);
					c = abs(X3-WORLD_VIEW_CX);

					if((a < WORLD_VIEW_CX)||(b < WORLD_VIEW_CX)||(c < WORLD_VIEW_CX)){
						
						a = abs(Y1-WORLD_VIEW_CY);
						b = abs(Y2-WORLD_VIEW_CY);
						c = abs(Y3-WORLD_VIEW_CY);

						if((a < WORLD_VIEW_CY)||(b < WORLD_VIEW_CY)||(c < WORLD_VIEW_CY)){
							
							switch(p->__84c[n]-0x80){
							case 0:	// TREE
								vertex_color_p1 = tree_vertex_shade(p->CONST_X___8[p->IndicesP1[n]], p->CONST_Y_134[p->IndicesP1[n]]);
								vertex_color_p2 = tree_vertex_shade(p->CONST_X___8[p->IndicesP2[n]], p->CONST_Y_134[p->IndicesP2[n]]);
								vertex_color_p3 = tree_vertex_shade(p->CONST_X___8[p->IndicesP3[n]], p->CONST_Y_134[p->IndicesP3[n]]);
								gfx_triangle_draw_textured(
									vertex_color_p3+0x6d,
									Y3,
									X3+WORLD_VIEW_X,
									vertex_color_p2+0x6d,
									Y2,
									X2+WORLD_VIEW_X,
									vertex_color_p1+0x6d,
									Y1,
									X1+WORLD_VIEW_X
								);
								break;
							case 1:	// SHADOW
								gfx_triangle_draw_shaded(
									shade_table_light,
									Y3,
									X3+WORLD_VIEW_X,
									Y2,
									X2+WORLD_VIEW_X,
									Y1,
									X1+WORLD_VIEW_X
								);
								break;
							case 2:	// SHADOW
								gfx_triangle_draw_shaded(
									shade_table_mid,
									Y3,
									X3+WORLD_VIEW_X,
									Y2,
									X2+WORLD_VIEW_X,
									Y1,
									X1+WORLD_VIEW_X
								);
								break;
							case 3:	// SHADOW
								gfx_triangle_draw_shaded(
									shade_table_dark,
									Y3,
									X3+WORLD_VIEW_X,
									Y2,
									X2+WORLD_VIEW_X,
									Y1,
									X1+WORLD_VIEW_X
								);
								break;
							case 10:	// TREE
								gfx_triangle_draw_textured(
									track_object_vert_count[objMap(object_i)][p->IndicesP3[n]]+0x6c,
									Y3,
									X3+WORLD_VIEW_X,
									track_object_vert_count[objMap(object_i)][p->IndicesP2[n]]+0x6c,
									Y2,
									X2+WORLD_VIEW_X,
									track_object_vert_count[objMap(object_i)][p->IndicesP1[n]]+0x6c,
									Y1,
									X1+WORLD_VIEW_X
								);
								break;
							default:	// OBJECT
								gfx_triangle_draw_filled(
									p->__84c[n]&0xff,
									Y3,
									X3+WORLD_VIEW_X,
									Y2,
									X2+WORLD_VIEW_X,
									Y1,
									X1+WORLD_VIEW_X
								);
								break;
							}
						} // i
					} // i
				} // i

				if(dRally_Race_getSettings(RACE_TEXTURES)){
				
					render_obj_texture_idx = obj_texture_map[objMap(object_i)][n];

					if(render_obj_texture_idx != -1){

						q = &track_textures[render_obj_texture_idx];

						//q->XScreen = project_div_round(q->XPos-0x100*(TRX_VIEWPORT_TL_X+WORLD_VIEW_CX), q->Depth)+WORLD_VIEW_CX;
						//q->YScreen = project_div_round(q->YPos-0x100*(TRX_VIEWPORT_TL_Y+WORLD_VIEW_CY), q->Depth)+WORLD_VIEW_CY;

						q->XScreen = WORLD_VIEW_CX+(256*(q->XPos-256*(TRX_VIEWPORT_TL_X+WORLD_VIEW_CX))/q->Depth+128)/256;
						q->YScreen = WORLD_VIEW_CY+(256*(q->YPos-256*(TRX_VIEWPORT_TL_Y+WORLD_VIEW_CY))/q->Depth+128)/256;

						if(((int)(0-q->width) < (int)q->XScreen)&&((int)q->XScreen < WORLD_VIEW_W)){

							if(((int)(0-q->height) < (int)q->YScreen)&&((int)q->YScreen < WORLD_VIEW_H)){

								// track_object_data_buf holds variable-size sprites
								// (per-sprite width/height/offset from
								// track_textures[], populated by a -SCE.BPK
								// decode this pass doesn't touch) -- rather
								// than re-laying out that whole variable-size
								// table at native resolution, this stays a
								// classic-resolution source and gets a
								// nearest-neighbor SxS replication at blit
								// time instead (race_scale_blit_upscale).
								// xi/yi/width/height/all clip math below stay
								// entirely classic-scale (world virtual screen,
								// see race_view.c); only the final blit
								// scales.
								xi = (int)q->XScreen+WORLD_VIEW_X+0x60;
								yi = (int)q->YScreen;

								int width = q->width;
								int stride = width;
								int height = q->height;
								__BYTE__ *src = track_object_data_buf + q->offset;

								// y clip
								if (yi < 0) {
									src += (-yi) * width;
									height += yi;
									yi = 0;
								}
								int ydiff = yi + height - WORLD_SCREEN_H;
								if (ydiff > 0) {
									height -= ydiff;
								}

								// x clip
								int xdiff = WORLD_VIEW_X + 0x60 + (-xi);
								if (xdiff > 0) {
									src += xdiff;
									width -= xdiff;
									xi += xdiff;
								}
								xdiff = xi + width - (0x60 + WORLD_SCREEN_W);
								if (xdiff > 0) {
									width -= xdiff;
								}

								if (width <= 0 || height <= 0) {
									continue;
								}

								race_scale_blit_upscale(BACKBUFFER + RACE_BB_STRIDE*RS_Y(yi) + RS_X(xi), RACE_BB_STRIDE, src, stride, width, height, 1);
							}
						}
					} // i
				} // i
			} // w
		} // i
	} // w
}
