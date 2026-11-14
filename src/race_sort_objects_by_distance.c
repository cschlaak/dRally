#include "drally.h"
#include "drally_structs_free.h"
#include "drmath.h"


// OBJECT ORDER
static void race_sort_objects_helper(int lo_i, int hi_i){

	__DWORD__ 	tmp;
	int 	id1, id2, id1_saved, n;


	id1 = lo_i;
	do {

		id2 = hi_i;
		id1_saved = id1;
		n = track_3d_objects[(id1+id2)/2].DistanceSq;

		do {

			while((int)track_3d_objects[id1].DistanceSq < n) id1++;
			while(n < (int)track_3d_objects[id2].DistanceSq) id2--;

			if(id1 <= id2){

				tmp = track_3d_objects[id2].DistanceSq;
				track_3d_objects[id2].DistanceSq = track_3d_objects[id1].DistanceSq;
				track_3d_objects[id1].DistanceSq = tmp;

				tmp = track_3d_objects[id2].DrawOrder;
				track_3d_objects[id2].DrawOrder = track_3d_objects[id1].DrawOrder;
				track_3d_objects[id1].DrawOrder = tmp;

				id1++;
				id2--;
			}

		} while(id1 < id2);

		if(id1_saved < id2) race_sort_objects_helper(id1_saved, id2);

	} while(id1 < hi_i);
}

void race_sort_objects_by_distance_tick(void){

	int 		n;

	n = -1;
	while(++n < NUM_OF_OBJECTS){

		track_3d_objects[n].DistanceSq = dRMath_sum2squares_i(track_3d_objects[n].X_REL_VIEWPORT_CENTER, track_3d_objects[n].Y_REL_VIEWPORT_CENTER);
		track_3d_objects[n].DrawOrder = n;
	}

	race_sort_objects_helper(0, NUM_OF_OBJECTS-1);
}
