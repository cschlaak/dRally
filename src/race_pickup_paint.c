#include "drally.h"
#include "drally_structs_free.h"


/*
	A pickup is drawn straight into the track bitmap (TRX_IMA, native
	resolution): its RS_X(16) x RS_Y(16) icon footprint is centred on the slot's
	spawn point. The track pixels underneath are kept in the slot's native
	snapshot, so taking, blinking and expiring can put them back.
*/

static __BYTE__ * pickup_footprint(pickup_slot_t * slot){

	return TRX_IMA+RS_X(TRX_WIDTH)*RS_Y((int)slot->y-8)+RS_X((int)slot->x-8);
}

void race_pickup_snapshot_save(pickup_slot_t * slot){

	__BYTE__ *	track;
	int 		row;

	track = pickup_footprint(slot);

	row = -1;
	while(++row < PICKUP_SNAPSHOT_H) memcpy(slot->snapshot[row], track+RS_X(TRX_WIDTH)*row, PICKUP_SNAPSHOT_W);
}

void race_pickup_snapshot_restore(pickup_slot_t * slot){

	__BYTE__ *	track;
	int 		row;

	track = pickup_footprint(slot);

	row = -1;
	while(++row < PICKUP_SNAPSHOT_H) memcpy(track+RS_X(TRX_WIDTH)*row, slot->snapshot[row], PICKUP_SNAPSHOT_W);
}

// The icon of slot->type (RACE_OBSTACLE_BPK frame type-1, native RS_X(16)
// x RS_Y(16), index 0 transparent).
void race_pickup_icon_paint(pickup_slot_t * slot){

	__BYTE__ *	icon;
	__BYTE__ *	track;
	int 		row, col;

	icon = RACE_OBSTACLE_BPK+RS2(0x100)*((int)slot->type-1);
	track = pickup_footprint(slot);

	row = -1;
	while(++row < RS_Y(0x10)){

		col = -1;
		while(++col < RS_X(0x10)) if(icon[RS_X(0x10)*row+col] != 0) track[RS_X(TRX_WIDTH)*row+col] = icon[RS_X(0x10)*row+col];
	}
}
