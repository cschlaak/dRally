#include "drally.h"
#include "drally_structs_free.h"



// How far behind the leader, along the leader's own path (world px), a
// teleported player is put down: a car length and a bit. The spot may be up
// to TELEPORT_GAP_MAX back when the nearer ones are taken by other cars.
#define TELEPORT_GAP		36.0
#define TELEPORT_GAP_MAX	120.0

// No other car's centre may be closer than this to the spot.
#define TELEPORT_CLEARANCE	24.0

// Half a car sprite (40x40, drawn centred): a car has left the screen once
// its centre is this far past the edge of the view.
#define CAR_HALF			20.0

// What a teleport costs: a quarter of full health (0x400 per percent, 100%).
#define TELEPORT_DAMAGE		(0x400*25)

// Ticks after a teleport before the same car can be teleported again.
#define TELEPORT_COOLDOWN	70

// Ticks of each local player's path kept -- about a second.
#define TRAIL_LEN			64

// Where a local player was on one tick, and how far along the lap.
typedef struct trail_point_s {
	float 		x;
	float 		y;
	float 		direction;
	float 		speed;
	__DWORD__ 	img_index;
	__DWORD__ 	lap_segment;
	__BYTE__ 	lap;
} trail_point_t;

static trail_point_t	trail[4][TRAIL_LEN];	// per car, a ring: newest at trail_head[]
static int 				trail_head[4];
static int 				trail_count[4];
static int 				cooldown[4];

void race_local_players_teleport_init(void){

	memset(trail_head, 0, sizeof(trail_head));
	memset(trail_count, 0, sizeof(trail_count));
	memset(cooldown, 0, sizeof(cooldown));
}

static void trail_record(int car_idx){

	trail_point_t * 	p;
	car_state_t * 		car;

	car = &racers[car_idx];
	trail_head[car_idx] = (trail_head[car_idx]+1)%TRAIL_LEN;
	p = &trail[car_idx][trail_head[car_idx]];

	p->x = car->XLocation;
	p->y = car->YLocation;
	p->direction = car->Direction;
	p->speed = car->Speed;
	p->img_index = car->ImgIndex;
	p->lap_segment = car->LapSegment;
	p->lap = car->Lap;

	if(trail_count[car_idx] < TRAIL_LEN) trail_count[car_idx]++;
}

// The world point (x, y) is within margin of the view (inside it for a
// negative margin).
static int in_view(double x, double y, double margin){

	if(x < (double)TRX_VIEWPORT_TL_X-margin) return 0;
	if(x > (double)(TRX_VIEWPORT_TL_X+WORLD_VIEW_W)+margin) return 0;
	if(y < (double)TRX_VIEWPORT_TL_Y-margin) return 0;
	if(y > (double)(TRX_VIEWPORT_TL_Y+WORLD_VIEW_H)+margin) return 0;

	return 1;
}

static int progress(int car_idx){

	return (int)racers[car_idx].LapSegment+(int)track_lap_cells*(int)racers[car_idx].Lap;
}

// No car but car_idx is near (x, y).
static int spot_clear(double x, double y, int car_idx){

	double 	dx, dy;
	int 	n;

	n = -1;
	while(++n < NUM_OF_CARS){

		if(n == car_idx) continue;

		dx = (double)racers[n].XLocation-x;
		dy = (double)racers[n].YLocation-y;
		if(dx*dx+dy*dy < TELEPORT_CLEARANCE*TELEPORT_CLEARANCE) return 0;
	}

	return 1;
}

// The first point of the leader's path at least TELEPORT_GAP back that is on
// the screen and free, or 0 (the leader hasn't come far enough yet, or
// everything behind it is taken).
static trail_point_t * spot_behind(int leader_idx, int car_idx){

	trail_point_t * 	p;
	double 				dist, prev_x, prev_y, dx, dy;
	int 				i;

	dist = 0.0;
	prev_x = (double)racers[leader_idx].XLocation;
	prev_y = (double)racers[leader_idx].YLocation;

	i = 0;	// (point 0 is the leader's current position)
	while(++i < trail_count[leader_idx]){

		p = &trail[leader_idx][(trail_head[leader_idx]-i+TRAIL_LEN)%TRAIL_LEN];
		dx = (double)p->x-prev_x;
		dy = (double)p->y-prev_y;
		dist += sqrt(dx*dx+dy*dy);
		prev_x = (double)p->x;
		prev_y = (double)p->y;

		if(dist > TELEPORT_GAP_MAX) break;
		if(dist < TELEPORT_GAP) continue;
		if(in_view(prev_x, prev_y, 0.0)&&spot_clear(prev_x, prev_y, car_idx)) return p;
	}

	return 0;
}

// Puts the car down at p, as the leader was there (heading, speed, lap
// progress), and takes the teleport's toll.
static void teleport_to(int car_idx, trail_point_t * p){

	car_state_t * 	car;
	float 			speed;

	car = &racers[car_idx];

	speed = p->speed;
	if(speed < 0.0f) speed = 0.0f;
	if(speed > car_params[car_idx].MaxSpeed) speed = car_params[car_idx].MaxSpeed;

	car->XLocation = p->x;
	car->YLocation = p->y;
	car->PrevX = p->x;
	car->PrevY = p->y;
	car->Direction = p->direction;
	car->PrevDirection = p->direction;
	car->ImgIndex = p->img_index;
	car->ImgOffset = sizeof(car_spins_t)*car_idx+sizeof(img40x40)*p->img_index;
	car->Speed = speed;
	car->Slide = 0.0f;
	car->SteerBuild = 0.0f;
	car->Spin = 0.0f;
	car->PushVX = 0.0f;
	car->PushVY = 0.0f;
	car->MoveDX = 0.0f;
	car->MoveDY = 0.0f;
	car->WallHitCount = 0;
	car->CarHitCount = 0;

	// the leader's progress there, so the lap counter goes on from the new
	// place (it only ever counts the next segment)
	car->LapSegment = p->lap_segment;
	car->Lap = p->lap;

	// no tire marks from the old place to the new one
	race_car_wheel_points_update(car_idx);
	race_car_wheel_points_settle(car_idx);

	if((int)car_params[car_idx].Health > TELEPORT_DAMAGE) car_params[car_idx].Health -= TELEPORT_DAMAGE;
	else car_params[car_idx].Health = 0;

	trail_count[car_idx] = 0;	// its path jumps here
	cooldown[car_idx] = TELEPORT_COOLDOWN;
}

static void teleport_if_off_screen(int car_idx, int leader_idx){

	trail_point_t * 	p;

	if(cooldown[car_idx] > 0) return;
	if((int)car_params[car_idx].Health <= 0) return;	// wrecks stay where they died
	if(racers[car_idx].Finished != 0) return;
	if(in_view((double)racers[car_idx].XLocation, (double)racers[car_idx].YLocation, CAR_HALF)) return;
	if(progress(car_idx) >= progress(leader_idx)) return;	// not behind: the camera turns to it soon

	p = spot_behind(leader_idx, car_idx);
	if(p != 0) teleport_to(car_idx, p);	// (else again next tick)
}

/*
	Extra local players (the host's second player in a network race, see
	race_prepare_to_race.c) share one camera, which follows whichever local
	human is in the lead (CAMERA_FOLLOW_CAR_IDX, race_viewport_camera_follow.c).
	One who falls behind and leaves the screen is teleported to just behind
	the leader -- onto the leader's own path of the last second, so on the
	road, facing along it, at the leader's speed then -- and loses a quarter
	of full health (which can wreck the car). Called every tick after the lap
	counter (race_main.c).

	Without one (single player, or a network race without the host's second
	player) MY_CAR_IDX == CAMERA_FOLLOW_CAR_IDX and EXTRA_LOCAL_PLAYER_CAR_IDX
	is all -1, so this does nothing.
*/
void race_local_players_teleport_update(void){

	int 	n, car_idx, extra;

	extra = 0;
	n = -1;
	while(++n < 3) if(EXTRA_LOCAL_PLAYER_CAR_IDX[n] >= 0) extra = 1;
	if(!extra) return;

	n = -1;
	while(++n < 4) if(cooldown[n] > 0) cooldown[n]--;

	trail_record(MY_CAR_IDX);
	n = -1;
	while(++n < 3) if(EXTRA_LOCAL_PLAYER_CAR_IDX[n] >= 0) trail_record(EXTRA_LOCAL_PLAYER_CAR_IDX[n]);

	if(MY_CAR_IDX != CAMERA_FOLLOW_CAR_IDX) teleport_if_off_screen(MY_CAR_IDX, CAMERA_FOLLOW_CAR_IDX);

	n = -1;
	while(++n < 3){

		car_idx = EXTRA_LOCAL_PLAYER_CAR_IDX[n];
		if((car_idx >= 0)&&(car_idx != CAMERA_FOLLOW_CAR_IDX)) teleport_if_off_screen(car_idx, CAMERA_FOLLOW_CAR_IDX);
	}
}
