#include "drally.h"
#include "drally_structs_free.h"


// SOMETHING WITH 3D-LIKE OBJECTS
void race_object_visibility_update(void){

	int 		i, j, n;


	n = -1;
	while(++n < NUM_OF_OBJECTS){

		track_3d_objects[n].X_REL_VIEWPORT_CENTER = track_3d_objects[n].TRX_X-TRX_VIEWPORT_TL_X-WORLD_VIEW_CX;
		track_3d_objects[n].Y_REL_VIEWPORT_CENTER = track_3d_objects[n].TRX_Y-TRX_VIEWPORT_TL_Y-WORLD_VIEW_CY;
		track_3d_objects[n].Hidden = 0;

		if(track_name[2] != 0x30){

			j = track_3d_objects[n].BoundX1+0x100*WORLD_VIEW_CX;
			i = 0x100*track_3d_objects[n].X_REL_VIEWPORT_CENTER;
			if(i > j) track_3d_objects[n].Hidden = 1;

			j = track_3d_objects[n].BoundX0-0x100*WORLD_VIEW_CX;
			i = 0x100*track_3d_objects[n].X_REL_VIEWPORT_CENTER;
			if(i < j) track_3d_objects[n].Hidden = 1;

			j = track_3d_objects[n].BoundY1+0x100*WORLD_VIEW_CY;
			i = 0x100*track_3d_objects[n].Y_REL_VIEWPORT_CENTER;
			if(i > j) track_3d_objects[n].Hidden = 1;

			j = track_3d_objects[n].BoundY0-0x100*WORLD_VIEW_CY;
			i = 0x100*track_3d_objects[n].Y_REL_VIEWPORT_CENTER;
			if(i < j) track_3d_objects[n].Hidden = 1;
		}
	}
}
