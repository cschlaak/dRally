#ifndef __DRALLY_STRUCTS_FREE_H
#define __DRALLY_STRUCTS_FREE_H

#include "drally.h"

#pragma pack(push,1)
/*
	Per-car race state / parameters / setup. Layouts are byte-exact (the
	+offset comments) -- the race state packets and the original's data
	depend on them, so NEVER reorder or resize fields here. Names were derived from how each
	field is used; fields whose purpose isn't clear yet keep their offset
	name (__XXX).
*/
typedef struct car_state_s {
    __DWORD__   LapSegment;         // +000 progress segments passed this lap (TRX_VAI numbering, see race_lap_position_update.c)
    __DWORD__   ScreenX;            // +004 sprite anchor on the world view (race_render_cars.c), classic units
    __DWORD__   ScreenY;            // +008
    __DWORD__   ImgIndex;           // +00c
    __DWORD__   ImgOffset;          // +010
    __DWORD__   WallContact;        // +014 this tick: touching a solid track pixel (its class, or 1)
    __DWORD__   CarHitX;            // +018 this tick: car-car collision on the x axis (sign)
    __DWORD__   CarHitY;            // +01c this tick: car-car collision on the y axis (sign)
    __DWORD__   Ctrls[0x10];        // +020
    __DWORD__   ActionFlags[0x10];  // +060
    __DWORD__   ActionFlags_i;      // +0a0 ActionFlags ring buffer write index
    __DWORD__   ActionFlags_r;      // +0a4 ActionFlags ring buffer read index
    float       TurnRate;           // +0a8 degrees per steering tick
    float       Direction;          // +0ac
    float       Speed;              // +0b0
    float       XLocation;          // +0b4
    float       YLocation;          // +0b8
    float       Slide;              // +0bc sideways slip from steering at speed (tire marks, skid sound)
    float       SteerBuild;         // +0c0 grows while steering (+-2/tick up to 36), decays by 1
    // Collision probe points relative to the car (race_physics_engine.c):
    // "nose" = straight ahead (Direction+180), A/B = +-26 deg (front) or
    // the rear corners, sides = +-90 deg. Each includes this tick's move.
    float       ProbeFrontAX;       // +0c4 18 px, Direction+206
    float       ProbeFrontAY;       // +0c8
    float       ProbeFrontBX;       // +0cc 18 px, Direction+154
    float       ProbeFrontBY;       // +0d0
    float       ProbeRearAX;        // +0d4 18 px, Direction+334
    float       ProbeRearAY;        // +0d8
    float       ProbeRearBX;        // +0dc 18 px, Direction+26
    float       ProbeRearBY;        // +0e0
    float       ProbeSideAX;        // +0e4  8 px, Direction+270
    float       ProbeSideAY;        // +0e8
    float       ProbeSideBX;        // +0ec  8 px, Direction+90
    float       ProbeSideBY;        // +0f0
    float       ProbeNoseX;         // +0f4 22 px, Direction+180
    float       ProbeNoseY;         // +0f8
    float       PushVX;             // +0fc external velocity (collisions, explosions), decays
    float       PushVY;             // +100
    float       Spin;               // +104 added to Direction every tick (hits, mines, surfaces)
    __BYTE__    Lap;                // +108
    __BYTE__    Position;           // +109
    __DWORD__   Finished;           // +10a
    float       Wheel1X;            // +10e wheel/tire-mark points: current ...
    float       Wheel1Y;            // +112
    float       Wheel1PrevX;        // +116 ... and previous tick (race_track_surface_marks.c)
    float       Wheel1PrevY;        // +11a
    float       Wheel2X;            // +11e
    float       Wheel2Y;            // +122
    float       Wheel2PrevX;        // +126
    float       Wheel2PrevY;        // +12a
    float       Wheel3X;            // +12e
    float       Wheel3Y;            // +132
    float       Wheel3PrevX;        // +136
    float       Wheel3PrevY;        // +13a
    float       Wheel4X;            // +13e
    float       Wheel4Y;            // +142
    float       Wheel4PrevX;        // +146
    float       Wheel4PrevY;        // +14a
    float       PrevX;              // +14e position/heading at the end of the previous tick
    float       PrevY;              // +152   (restored on collision -- race_main.c)
    float       PrevDirection;      // +156
    float       MoveDX;             // +15a this tick's movement
    float       MoveDY;             // +15e
    float       UnstickDX;          // +162 random nudge while freeing a car stuck in a wall
    float       UnstickDY;          // +166
    __DWORD__   UnstickRadius;      // +16a
    __DWORD__   UnstickTries;       // +16e
    __DWORD__   ContactX;           // +172 contact point relative to the car (wall/car hits)
    __DWORD__   ContactY;           // +176
    __DWORD__   __unused_17a;       // +17a (unused: the original only ever counted it down from 0)
    __DWORD__   __unused_17e;       // +17e (unused: an AI steer/brake mode at >= 100, never set above 0)
    __DWORD__   AiBrakeTimer;       // +182 AI brakes while > 0 (set when stuck on walls)
    __DWORD__   AiBoostTimer;       // +186 AI turbo boost while > 0
    __DWORD__   __unused_18a;       // +18a (unused: only ever cleared)
    __DWORD__   WallContactType;    // +18e track class of the last wall hit (picks the hit sound)
    __DWORD__   WallHitCount;       // +192 +2 per wall-contact tick, -1 per tick
    __DWORD__   CarHitCount;        // +196 +2 per car-collision tick, -1 per tick
    __DWORD__   EnginePitchBase;    // +19a engine sound frequency: base ...
    __DWORD__   EnginePitchRange;   // +19e ... + range * speed fraction (from engine level)
    __DWORD__   MineTimer;          // +1a2
    __DWORD__   MineCooldown;       // +1a6 ticks until the next mine can be dropped
    __DWORD__   ShotFrame0;         // +1aa machine-gun hit sparks, newest ...
    __DWORD__   ShotFrame1;         // +1ae
    __DWORD__   ShotFrame2;         // +1b2 ... oldest (sprite frame + 1, 0 = none)
    __DWORD__   MuzzleFlash;        // +1b6
    __DWORD__   ShotX0;             // +1ba spark positions (world), newest ...
    __DWORD__   ShotY0;             // +1be
    __DWORD__   ShotX1;             // +1c2
    __DWORD__   ShotY1;             // +1c6
    __DWORD__   ShotX2;             // +1ca ... oldest
    __DWORD__   ShotY2;             // +1ce
    __DWORD__   MuzzleX;            // +1d2 muzzle flash position (world)
    __DWORD__   MuzzleY;            // +1d6
    __DWORD__   BurnFrame;          // +1da wreck fire animation frame
    __DWORD__   AnimTick;           // +1de frame counter of the last burn / rocket-flame frame step
    __DWORD__   DustLeftTimer[15];  // +1e2 tire dust puffs (age, 0 = free)
    __DWORD__   DustRightTimer[15]; // +21e
    __DWORD__   DustLeftX[15];      // +25a
    __DWORD__   DustRightX[15];     // +296
    __DWORD__   DustLeftY[15];      // +2d2
    __DWORD__   DustRightY[15];     // +30e
    __DWORD__   DustSpawnTick;      // +34a a dust puff every 6 ticks while sliding
    __DWORD__   Drug;               // +34e
    __DWORD__   BloodTrailTicks;    // +352 blood tire marks after running someone over
    __DWORD__   HornPlaying;        // +356
    __DWORD__   AiHorn;             // +35a AI honks while set
} car_state_t;

typedef struct car_param_s {
    __DWORD__   Car;                // +00 car model (0-5, 6 = the adversary's car)
    float       MaxSpeed;           // +04 0 once the car is wrecked/finished
    float       MaxSpeedBase;       // +08 MaxSpeed as set up for the race
    float       SlideFactor;        // +0c how much the car slides when steering (better tires: less)
    float       TurnBias;           // +10 per-model constant (8.3-9.7, car_turn_bias_table): steering drift, and x2.3 the
                                    //     distance behind the car where mines/rocket flames appear
    float       TurnRate;           // +14 degrees per steering tick
    __DWORD__   Health;             // +18 0x400 per percent; <= 0 = wrecked
    __DWORD__   Armor;              // +1c reduces damage (0x400 = invulnerable)
    __DWORD__   RocketFuel;         // +20 bought rocket fuel (stronger turbo)
    __DWORD__   Spikes;             // +24 spiked bumpers
    __DWORD__   Mines;              // +28 mines left
    __DWORD__   Weapons;            // +2c weapons race (machine gun, ammo pickups)
    __DWORD__   Ammo;               // +30 max 0x19000
    __DWORD__   Turbo;              // +34 turbo fuel, max 0x19000
    __DWORD__   ColorR;             // +38 car color (palette values)
    __DWORD__   ColorG;             // +3c
    __DWORD__   ColorB;             // +40
    __BYTE__    Name[0xc];          // +44
    __DWORD__   MoneyPickups;       // +50 money pickups collected (big ones count 10)
    __DWORD__   FinishPosition;     // +54
    __DWORD__   RocketFuelActive;   // +58 rocket-fuel boost firing this tick
    __DWORD__   NumGuns;            // +5c
    __DWORD__   GunCycle;           // +60 which gun fires next
    __DWORD__   GunAngle[4];        // +64 muzzle direction relative to the car (degrees, signed)
    __DWORD__   GunDistance[4];     // +74 muzzle distance from the car centre
    __DWORD__   GunType[4];         // +84
} car_param_t;

typedef struct car_setup_s {
    __BYTE__    Name[0xc];          // +00
    __DWORD__   MoneyPickups;       // +0c copied back from car_param_t after the race
    __DWORD__   Damage;             // +10 percent
    __DWORD__   EngineLevel;        // +14
    __DWORD__   TiresLevel;         // +18
    __DWORD__   ArmorLevel;         // +1c
    __DWORD__   RocketFuel;         // +20
    __DWORD__   Spikes;             // +24
    __DWORD__   Mines;              // +28
    __DWORD__   Weapons;            // +2c
    __DWORD__   Car;                // +30
    __DWORD__   ColorR;             // +34
    __DWORD__   ColorG;             // +38
    __DWORD__   ColorB;             // +3c
    __DWORD__   FinishPosition;     // +40
    __DWORD__   Difficulty;         // +44 (slot 0: -1 = multiplayer connection lost)
    __DWORD__   ReversedTrack;      // +48 (slot 0 only)
    __DWORD__   SteroidsJob;        // +4c (slot 0 only) steroids-deal pickup placed on the track
    __DWORD__   MoneyPerPickup;     // +50 (slot 0 only) prize per money pickup
} car_setup_t;

// Byte-exact layouts (raw-offset code elsewhere depends on them): fail the
// build if a field edit ever changes a size.
typedef char car_state_t_size_check[(sizeof(car_state_t) == 0x35e) ? 1 : -1];
typedef char car_param_t_size_check[(sizeof(car_param_t) == 0x94) ? 1 : -1];
typedef char car_setup_t_size_check[(sizeof(car_setup_t) == 0x54) ? 1 : -1];

// The race slots (bss.c): state, parameters and setup per car.
extern car_state_t racers[4];
extern car_param_t car_params[4];
extern car_setup_t car_setup[4];

// One pickup slot (pickups_state[], PICKUP_STATE_STRIDE bytes each): a
// spawn point from the track's .INF, the pickup currently on it, and the
// "+N" popup shown after it was taken. Pickup type n is frame n-1 of
// RACE_OBSTACLE_BPK: 1 ammo, 2 turbo, 3 money, 4 drug, 5 repair (spawned
// during the race, race_pickup_spawn_cycle.c), 6 steroids, 7 big money,
// 8 big repair (placed at the start only, race_pickup_init.c).
typedef struct pickup_slot_s {
	__DWORD__	x;				// +000 spawn point (world); 0 = slot unused
	__DWORD__	y;				// +004
	__DWORD__	type;			// +008 pickup lying there, 0 = none
	__DWORD__	respawn_delay;	// +00C ticks until the slot may get a new pickup
	__DWORD__	age;			// +010 ticks since it appeared: blinks near, vanishes at PICKUP_LIFETIME
	__DWORD__	popup_timer;	// +014 "+N" popup after pickup, counts down
	__DWORD__	popup_type;		// +018 type that was picked up
	__DWORD__	popup_value;	// +01C N (repair %) shown in the popup
	__BYTE__	snapshot[PICKUP_SNAPSHOT_H][PICKUP_SNAPSHOT_W];	// +020 native track pixels under the icon
} pickup_slot_t;
typedef char pickup_slot_t_size_check[(sizeof(pickup_slot_t) == PICKUP_STATE_STRIDE) ? 1 : -1];

#define PICKUP_SLOT(n)		(((pickup_slot_t *)pickups_state)[n])
#define PICKUP_LIFETIME		0x7d0

// race_pickup_paint.c: the pickup icon in the native track bitmap (TRX_IMA).
void race_pickup_snapshot_save(pickup_slot_t * slot);
void race_pickup_snapshot_restore(pickup_slot_t * slot);
void race_pickup_icon_paint(pickup_slot_t * slot);
typedef struct kb_control_s  {
    __DWORD__   turbo_boost;        // +00
    __DWORD__   horn;               // +04
    __DWORD__   steer_left;         // +08
    __DWORD__   steer_right;        // +0c
    __DWORD__   brake;              // +10
    __DWORD__   drop_mine;          // +14
    __DWORD__   accelerate;         // +18
    __DWORD__   machine_gun;        // +1c
} kb_control_t;
extern kb_control_t kb_control;	// bss.c, DR.CFG

// Native resolution -- despite the name, this is RS_X(40) x RS_Y(40): the car
// sprite sheet is loaded pre-upscaled from classic 40x40 source frames (see
// race_assets_load.c), and every direct pixel sample into it (collision/AI
// checks via RACE_CAR_SPIN_PIXEL(), race_ai_control.c) scales its
// world-space sample coordinates to match. Kept the name to avoid a
// repo-wide rename.
#include "race_scale.h"
typedef __BYTE__ img40x40[RS_Y(40)][RS_X(40)];
typedef img40x40 car_spins_t[96];

typedef char char40[40];
typedef char char80[80];
typedef char char12[12];
typedef struct cardata_s {
    char12      		name;                           // +000
    __DWORD__   		price;                          // +00C
    char40      		txt_info[6];                    // +010
    char40      		txt_winfo[6];                   // +100
    char40      		txt_bought[6];                  // +1F0
    char40      		txt_engine_upgrades[4][6];      // +2E0
    __DWORD__   		n_engine_upgrades;              // +6A0
    __DWORD__   		n_tire_upgrades;                // +6A4
    __DWORD__   		n_armor_upgrades;               // +6A8
    __DWORD__   		price_engine_upgrades[4];       // +6AC
    __DWORD__   		price_tire_upgrades[4];         // +6BC
    __DWORD__   		price_armor_upgrades[4];        // +6CC
    __SIGNED_DWORD__   	price_repair;                   // +6DC
} cardata_t;

// A VGA palette entry as the palette fades keep it (palette_active[] and
// friends): one channel per DWORD.
typedef struct palette_rgb_s {
    __DWORD__   r;
    __DWORD__   g;
    __DWORD__   b;
} palette_rgb_t;

// A track's 3D object (trees, buildings -- -SCE.BPK, race_assets_load.c),
// one of track_3d_objects[NUM_OF_OBJECTS].
typedef struct track_object_s {
    int         PointsN;            // +000
    int         TrianglesN;         // +004
    int         CONST_X___8[75];    // +008 vertices, relative to (TRX_X, TRX_Y), x256
    int         CONST_Y_134[75];    // +134
    int         CONST_Z_260[75];    // +260 height
    __DWORD__   BoundX0;            // +38c x extent (x256): reversing the track negates and swaps
    __DWORD__   BoundX1;            // +390   each pair (race_reverse_track_mode.c)
    __DWORD__   BoundY0;            // +394 y extent
    __DWORD__   BoundY1;            // +398
    __DWORD__   IndicesP1[100];     // +39c triangles: their three vertices
    __DWORD__   IndicesP2[100];     // +52c
    __DWORD__   IndicesP3[100];     // +6bc
    __DWORD__   __84c[100];         // +84c (unused)
    __DWORD__   TRX_X;              // +9dc position on the track
    __DWORD__   TRX_Y;              // +9e0
    int         X_REL_VIEWPORT_CENTER;  // +9e4 relative to the view's centre, per frame
    int         Y_REL_VIEWPORT_CENTER;  // +9e8
    __DWORD__   PointsX[75];        // +9ec projected vertices, per frame
    __DWORD__   PointsY[75];        // +b18
    __DWORD__   Hidden;             // +c44 1: out of view this frame
    __DWORD__   DistanceSq;         // +c48 squared distance from the view's centre (drawing sort)
    __DWORD__   DrawOrder;          // +c4c
} track_object_t;

// A texture on one of a track object's triangles (-SCE.BPK).
typedef struct track_texture_s {
    __DWORD__   width;              // +00
    __DWORD__   height;             // +04
    __DWORD__   offset;             // +08 in the track's texture data
    int         XPos;               // +0c x256
    int         YPos;               // +10
    int         Depth;              // +14 projection divisor
    __DWORD__   XScreen;            // +18 projected, per frame
    __DWORD__   YScreen;            // +1c
    __DWORD__   __20;               // +20 (unused)
    __DWORD__   ObjectIdx;          // +24 the object and triangle it's on
    __DWORD__   TriangleIdx;        // +28
} track_texture_t;

typedef char track_object_t_size_check[(sizeof(track_object_t) == 0xc50) ? 1 : -1];
typedef char track_texture_t_size_check[(sizeof(track_texture_t) == 0x2c) ? 1 : -1];

// A mine on the track (race_mines_logic.c drops them, race_mines_auxiliary.c
// explodes them): mines_state[], counter 6 = how many are in use.
typedef struct mine_s {
    __DWORD__   x;                  // +00 world position (its centre)
    __DWORD__   y;                  // +04
    __DWORD__   Blast;              // +08 -1: lying there; 0..5: explosion frame (gone after 5)
    __DWORD__   BlastTick;          // +0c frame counter when the explosion last advanced
} mine_t;

typedef char mine_t_size_check[(sizeof(mine_t) == 0x10) ? 1 : -1];

// A network game in the lobby's list (netgames_browser_loop.c), as its announcement
// carries it: netgames_list[].
typedef struct netgame_entry_s {
	char		name[11];		// +00 the host's; name[0] 0xff: the game has started
	char		money[7];		// +0b starting money, as text
	__BYTE__	n_tracks;		// +12
	__BYTE__	tracks[9];		// +13
	__DWORD__	weapons;		// +1c
} netgame_entry_t;

typedef char netgame_entry_t_size_check[(sizeof(netgame_entry_t) == 0x20) ? 1 : -1];

extern netgame_entry_t netgames_list[4];

#define MINES_MAX   0x20
extern mine_t mines_state[MINES_MAX];

// Palettes as loaded/uploaded: a VGA DAC entry (6-bit channels) and a whole palette.
typedef struct rgb24_s {
	__BYTE__ 	r;
	__BYTE__ 	g;
	__BYTE__ 	b;
} rgb24_t;
typedef rgb24_t pal256_t[0x100];
typedef struct rgbf_s {
	float 		r;
	float 		g;
	float 		b;
} rgbf_t;

// A spectator on the track (-INF.BIN, race_track_info_load.c): spectators[].
typedef struct spectator_s {
	int			x;
	int			y;
	__DWORD__	type;
	__DWORD__	z_mov;
	__DWORD__	rot;
	__DWORD__	frame;
	__DWORD__	dead;
	__DWORD__	timestamp;
} spectator_t;

// The pause / race-over message box's flying blocks (race_pause_dialog_animation.c).
typedef struct dialog_particle_s {
	__DWORD__   x;          //  +00 screen position, classic pixels, 16.16
	__DWORD__   y;          //  +04
	__DWORD__   vx;         //  +08 speed per frame, 16.16
	__DWORD__   vy;         //  +0c
	__DWORD__   block_x;    //  +10 the message-box block it carries (dialog_msg_x/y)
	__DWORD__   block_y;    //  +14
	__DWORD__   __18;       //  +18 (unused)
	__DWORD__   __1c;       //  +1c (unused)
	__BYTE__    timer;      //  +20 launch/landing frame count (100: idle)
} dialog_particle_t;

typedef __BYTE__ img96x64_t[0x40][0x60];	// a shop/career animation frame (frame96_blit.c)
typedef __BYTE__ let16x16_t[16][16];
typedef let16x16_t font16x16_t[0x60];		// f-sma3*.bpk viewed as 16x16 glyphs
typedef char chatbox_t[0x16][0x96];			// chatbox.c: the chat lines

typedef char rgb24_t_size_check[(sizeof(rgb24_t) == 3) ? 1 : -1];
typedef char spectator_t_size_check[(sizeof(spectator_t) == 0x20) ? 1 : -1];
typedef char dialog_particle_t_size_check[(sizeof(dialog_particle_t) == 0x21) ? 1 : -1];

// bss.c (race)
extern palette_rgb_t palette_active[0x100];
// palette_upload_full.c: sets the display colours first..end-1 to pal's, scaled by palette_color_scale()
void palette_scaled_set(const palette_rgb_t * pal, int first, int end, __DWORD__ scale);
extern palette_rgb_t palette_original[0x100];
extern track_object_t track_3d_objects[100];
extern track_texture_t track_textures[100];
extern spectator_t spectators[20];
extern pal256_t track_palette;
extern pal256_t race_palette;
extern rgb24_t transition_palette[0x100];
extern rgbf_t transition_palette_float[0x100];
extern dialog_particle_t dialog_anim_particles[1100];	// 969 in use
extern chatbox_t chatbox;
extern car_spins_t * car_spin_sprites;		// 4 cars' sprite sets
extern int * trig_lookup_table;				// 1024*sin/cos, race_trig_lookup_init.c
extern int * cos_lookup_table;
// car_data.c
extern const cardata_t car_data_table[6];

#pragma pack(pop)


#endif // __DRALLY_STRUCTS_FREE_H
