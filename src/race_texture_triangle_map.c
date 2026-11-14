#include "drally.h"
#include "drally_structs_free.h"



// SOMETHING WITH TEXTURES
void race_texture_triangle_map(void){

	int 	object_i, triangle_i, texture_i;

	object_i = -1;
	while(++object_i < NUM_OF_OBJECTS){

		triangle_i = -1;
		while(++triangle_i < track_3d_objects[object_i].TrianglesN){

			obj_texture_map[object_i][triangle_i] = -1;

			texture_i = -1;
			while(++texture_i < NUM_OF_TEXTURES){

				if((object_i == track_textures[texture_i].ObjectIdx)&&(triangle_i == track_textures[texture_i].TriangleIdx)){

					if(obj_texture_map[object_i][triangle_i] == -1){

						obj_texture_map[object_i][triangle_i] = texture_i;
					}
					else {

						obj_texture_map[object_i][triangle_i-1] = texture_i;
					}
				}
			}
		}
	}
}
