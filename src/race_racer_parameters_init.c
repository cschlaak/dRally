#include "drally.h"
#include "drally_structs_free.h"

// car_param_t / car_setup_t / car_params[] / car_setup[]: drally_structs_free.h

enum e_difficulty { SPEED_MAKES_ME_DIZZY, I_LIVE_TO_RIDE, PETROL_IN_MY_VEINS, MY_DIFFICULTY };
enum e_car { VAGABOND, DERVISH, SENTINEL, SHRIEKER, WRAITH, DELIVERATOR, DELIVERATOR_ADVERSARY };

	static const float car_engine_float_table[4][6][5] = {
		[SPEED_MAKES_ME_DIZZY] = {	
			[   VAGABOND] = { 2.55f, 2.60f, 1.00f, 1.00f, 1.00f },
			[    DERVISH] = { 2.70f, 2.75f, 2.80f, 1.00f, 1.00f },
			[   SENTINEL] = { 2.90f, 3.00f, 3.10f, 1.00f, 1.00f },
			[   SHRIEKER] = { 3.25f, 3.40f, 3.55f, 3.70f, 1.00f },
			[     WRAITH] = { 3.70f, 3.80f, 3.90f, 4.00f, 1.00f },
			[DELIVERATOR] = { 4.05f, 4.10f, 4.20f, 4.25f, 4.30f } 
		},
		[I_LIVE_TO_RIDE] = {
			[   VAGABOND] = { 2.65f, 2.70f, 1.00f, 1.00f, 1.00f },
			[    DERVISH] = { 2.75f, 2.80f, 2.85f, 1.00f, 1.00f },
			[   SENTINEL] = { 2.95f, 3.05f, 3.15f, 1.00f, 1.00f },
			[   SHRIEKER] = { 3.40f, 3.50f, 3.60f, 3.70f, 1.00f },
			[     WRAITH] = { 3.70f, 3.80f, 3.90f, 4.00f, 1.00f },
			[DELIVERATOR] = { 4.10f, 4.20f, 4.30f, 4.35f, 4.40f }
		},
		[PETROL_IN_MY_VEINS] = {
			[   VAGABOND] = { 2.80f, 2.85f, 1.00f, 1.00f, 1.00f },
			[    DERVISH] = { 2.95f, 3.00f, 3.05f, 1.00f, 1.00f },
			[   SENTINEL] = { 3.15f, 3.25f, 3.35f, 1.00f, 1.00f },
			[   SHRIEKER] = { 3.55f, 3.65f, 3.75f, 3.80f, 1.00f },
			[     WRAITH] = { 3.80f, 3.90f, 4.00f, 4.10f, 1.00f },
			[DELIVERATOR] = { 4.20f, 4.30f, 4.40f, 4.50f, 4.60f }
		},
		[MY_DIFFICULTY] = {
			[   VAGABOND] = { 2.50f, 2.55f, 1.00f, 1.00f, 1.00f },
			[    DERVISH] = { 2.65f, 2.70f, 2.75f, 1.00f, 1.00f },
			[   SENTINEL] = { 2.80f, 2.85f, 2.90f, 1.00f, 1.00f },
			[   SHRIEKER] = { 3.10f, 3.20f, 3.30f, 3.40f, 1.00f },
			[     WRAITH] = { 3.50f, 3.55f, 3.60f, 3.70f, 1.00f },
			[DELIVERATOR] = { 3.80f, 3.90f, 4.00f, 4.10f, 4.20f }
		}
	};

	static const float car_slide_float_table[4][6][5] = {
		[SPEED_MAKES_ME_DIZZY] = {
			[   VAGABOND] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[    DERVISH] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[   SENTINEL] = { 0.80f, 0.60f, 0.40f, 0.20f, 1.00f },
			[   SHRIEKER] = { 0.80f, 0.60f, 0.40f, 0.20f, 1.00f },
			[     WRAITH] = { 0.80f, 0.60f, 0.40f, 0.20f, 0.00f },
			[DELIVERATOR] = { 0.80f, 0.60f, 0.40f, 0.20f, 0.00f }
		},
		[I_LIVE_TO_RIDE] = {
			[   VAGABOND] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[    DERVISH] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[   SENTINEL] = { 0.80f, 0.60f, 0.40f, 0.20f, 1.00f },
			[   SHRIEKER] = { 0.80f, 0.60f, 0.40f, 0.20f, 1.00f },
			[     WRAITH] = { 0.80f, 0.60f, 0.40f, 0.20f, 0.00f },
			[DELIVERATOR] = { 0.80f, 0.60f, 0.40f, 0.20f, 0.00f }
		},
		[PETROL_IN_MY_VEINS] = {
			[   VAGABOND] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[    DERVISH] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[   SENTINEL] = { 0.80f, 0.60f, 0.40f, 0.20f, 1.00f },
			[   SHRIEKER] = { 0.80f, 0.60f, 0.40f, 0.20f, 1.00f },
			[     WRAITH] = { 0.80f, 0.60f, 0.40f, 0.20f, 0.00f },
			[DELIVERATOR] = { 0.80f, 0.60f, 0.40f, 0.20f, 0.00f }
		},
		[MY_DIFFICULTY] = {
			[   VAGABOND] = { 0.50f, 0.30f, 0.10f, 1.00f, 1.00f },
			[    DERVISH] = { 0.55f, 0.30f, 0.10f, 1.00f, 1.00f },
			[   SENTINEL] = { 0.60f, 0.50f, 0.35f, 0.20f, 1.00f },
			[   SHRIEKER] = { 0.65f, 0.55f, 0.40f, 0.20f, 1.00f },
			[     WRAITH] = { 0.75f, 0.60f, 0.40f, 0.20f, 0.00f },
			[DELIVERATOR] = { 0.75f, 0.60f, 0.40f, 0.20f, 0.00f }
		}
	};

	static const float car_turn_rate_float_table[4][6] = {
		[SPEED_MAKES_ME_DIZZY] = {
			[   VAGABOND] = 1.80f,
			[    DERVISH] = 1.70f,
			[   SENTINEL] = 1.60f,
			[   SHRIEKER] = 1.55f,
			[     WRAITH] = 1.45f,
			[DELIVERATOR] = 1.40f
		},
		[I_LIVE_TO_RIDE] = {
			[   VAGABOND] = 1.80f,
			[    DERVISH] = 1.70f,
			[   SENTINEL] = 1.60f,
			[   SHRIEKER] = 1.55f,
			[     WRAITH] = 1.45f,
			[DELIVERATOR] = 1.40f
		},
		[PETROL_IN_MY_VEINS] = {
			[   VAGABOND] = 1.60f,
			[    DERVISH] = 1.50f,
			[   SENTINEL] = 1.40f,
			[   SHRIEKER] = 1.30f,
			[     WRAITH] = 1.25f,
			[DELIVERATOR] = 1.20f
		},
		[MY_DIFFICULTY] = {
			[   VAGABOND] = 1.75f,
			[    DERVISH] = 1.65f,
			[   SENTINEL] = 1.55f,
			[   SHRIEKER] = 1.50f,
			[     WRAITH] = 1.40f,
			[DELIVERATOR] = 1.35f
		}
	};

	static const int car_armor_base_int_table[4][6] = {
		[SPEED_MAKES_ME_DIZZY] = {
			[   VAGABOND] = 120,
			[    DERVISH] = 130,
			[   SENTINEL] = 140,
			[   SHRIEKER] = 230,
			[     WRAITH] = 300,
			[DELIVERATOR] = 350
		},
		[I_LIVE_TO_RIDE] = {
			[   VAGABOND] = 130,
			[    DERVISH] = 135,
			[   SENTINEL] = 140,
			[   SHRIEKER] = 230,
			[     WRAITH] = 300,
			[DELIVERATOR] = 350
		},
		[PETROL_IN_MY_VEINS] = {
			[   VAGABOND] = 150,
			[    DERVISH] = 155,
			[   SENTINEL] = 160,
			[   SHRIEKER] = 230,
			[     WRAITH] = 300,
			[DELIVERATOR] = 350
		},
		[MY_DIFFICULTY] = {
			[   VAGABOND] = 150,
			[    DERVISH] = 190,
			[   SENTINEL] = 240,
			[   SHRIEKER] = 290,
			[     WRAITH] = 360,
			[DELIVERATOR] = 400
		}
	};

	static const int armor_bonus_int_table[4][5] = {
		[SPEED_MAKES_ME_DIZZY] = {
			360,
			370,
			430,
			460,
			510
		},
		[I_LIVE_TO_RIDE] = {
			440,
			450,
			460,
			470,
			520
		},
		[PETROL_IN_MY_VEINS] = {
			510,
			520,
			530,
			580,
			600
		},
		[MY_DIFFICULTY] = {
			240,
			280,
			330,
			380,
			440
		}
	};

	static const float car_turn_bias_table[6] = {
		8.3f,	// VAGABOND
		9.7f,	// DERVISH
		9.0f,	// SENTINEL
		10.5f,	// SHRIEKER
		8.5f,	// WRAITH
		9.2f	// DELIVERATOR
	};


void race_racer_parameters_init(void){

	int 	n;
	__DWORD__ car_idx;

	n = -1;
	while(++n < 6) armor_damage_scale[n] = (float)(0.15*(double)n+0.2);

	track_is_reversed = car_setup[0].ReversedTrack;
	armor_damage_scale[6] = armor_damage_scale[5];

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		car_params[n].Car = car_setup[n].Car;

		/*
			car_engine_float_table/car_slide_float_table/car_turn_rate_float_table/
			car_armor_base_int_table/car_turn_bias_table (below) are all sized for
			car types 0-5 (VAGABOND..DELIVERATOR) only -- DELIVERATOR_ADVERSARY
			(6, the boss's own car, only ever assigned to slot 0 by
			race_prepare_to_race_show()) has no row of its own and would read
			one element past each table. That's harmless in practice: when
			car_params[0].Car == DELIVERATOR_ADVERSARY, every field these
			lookups feed gets unconditionally recomputed a few lines below
			(the "if(car_params[0].Car == DELIVERATOR_ADVERSARY)" block),
			so the looked-up value here is always discarded -- but reading
			past the table is still real out-of-bounds undefined behavior, so
			clamp the index used for the lookups themselves rather than rely
			on that.
		*/
		car_idx = (car_params[n].Car < 6) ? car_params[n].Car : DELIVERATOR;

		car_params[n].MaxSpeed = car_engine_float_table[car_setup[n].Difficulty][car_idx][car_setup[n].EngineLevel];
		car_params[n].MaxSpeedBase = car_params[n].MaxSpeed;
		car_params[n].SlideFactor = car_slide_float_table[car_setup[n].Difficulty][car_idx][car_setup[n].TiresLevel];

		car_params[n].TurnRate = (float)(3.75/((double)car_turn_rate_float_table[car_setup[n].Difficulty][car_idx]-0.05*(double)car_setup[n].EngineLevel));
		car_params[n].Armor = car_armor_base_int_table[car_setup[n].Difficulty][car_idx]+armor_bonus_int_table[car_setup[n].Difficulty][car_setup[n].ArmorLevel];

		if(MY_CAR_IDX == n) car_params[n].Armor += 0x64;

		if(strcmp((char *)car_setup[n].Name, "DUKE NUKEM") == 0) car_params[n].Armor = (int)(2.2*(double)car_params[n].Armor);

		if((int)car_params[n].Armor > 0x384) car_params[n].Armor = 0x384;
		car_params[n].Health = 0x400*(0x64-car_setup[n].Damage);
		car_params[n].RocketFuel = car_setup[n].RocketFuel;
		car_params[n].Spikes = car_setup[n].Spikes;
		car_params[n].Mines = car_setup[n].Mines;		// LOAD BOUGHT MINES AGAIN
		car_params[n].Weapons = car_setup[n].Weapons;
		car_params[n].Ammo = car_params[n].Turbo = 512*200;
		car_params[n].MoneyPickups = 0;
		car_params[n].RocketFuelActive = 0;
		car_params[n].TurnBias = car_turn_bias_table[car_idx];
		car_params[n].GunCycle = 0;

		if(car_params[n].Car == VAGABOND){
				
			car_params[n].NumGuns = 1;
			car_params[n].GunAngle[0] = 22;
			car_params[n].GunDistance[0] = 8;
			car_params[n].GunType[0] = 0;
		}

		if(car_params[n].Car == DERVISH){

			car_params[n].NumGuns = 1;
			car_params[n].GunAngle[0] = -18;
			car_params[n].GunDistance[0] = 17;
			car_params[n].GunType[0] = 1;
		}

		if(car_params[n].Car == SENTINEL){

			car_params[n].NumGuns = 1;
			car_params[n].GunAngle[0] = -40;
			car_params[n].GunDistance[0] = 7;
			car_params[n].GunType[0] = 2;
		}

		if(car_params[n].Car == SHRIEKER){

			car_params[n].NumGuns = 2;
			car_params[n].GunAngle[0] = 16;
			car_params[n].GunAngle[1] = -17;
			car_params[n].GunDistance[0] = car_params[n].GunDistance[1] = 20;
			car_params[n].GunType[0] = car_params[n].GunType[1] = 3;
		}

		if(car_params[n].Car == WRAITH){

			car_params[n].NumGuns = 2;
			car_params[n].GunAngle[0] = 16;
			car_params[n].GunAngle[1] = -17;
			car_params[n].GunDistance[0] = car_params[n].GunDistance[1] = 19;
			car_params[n].GunType[0] = car_params[n].GunType[1] = 4;
		}

		if(car_params[n].Car == DELIVERATOR){

			car_params[n].NumGuns = 2;
			car_params[n].GunAngle[0] = 16;
			car_params[n].GunAngle[1] = -17;
			car_params[n].GunDistance[0] = car_params[n].GunDistance[1] = 20;
			car_params[n].GunType[0] = car_params[n].GunType[1] = 5;
		}
	}

	if(car_params[0].Car == DELIVERATOR_ADVERSARY){
#if defined(DR_MULTIPLAYER)
		if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER
			if(car_params[MY_CAR_IDX].Weapons == 0){

				if(car_setup[0].Difficulty == SPEED_MAKES_ME_DIZZY)	car_params[0].MaxSpeed = 4.3f;
				if(car_setup[0].Difficulty == I_LIVE_TO_RIDE)			car_params[0].MaxSpeed = 4.4f;
				if(car_setup[0].Difficulty == PETROL_IN_MY_VEINS)		car_params[0].MaxSpeed = 4.5f;
			}
			else {

				if(car_setup[0].Difficulty == SPEED_MAKES_ME_DIZZY)	car_params[0].MaxSpeed = 4.5f;
				if(car_setup[0].Difficulty == I_LIVE_TO_RIDE)			car_params[0].MaxSpeed = 4.6f;
				if(car_setup[0].Difficulty == PETROL_IN_MY_VEINS)		car_params[0].MaxSpeed = 4.7f;
			}

			car_params[0].TurnRate = (float)(3.75/((double)car_turn_rate_float_table[car_setup[1].Difficulty][1]-0.05*(double)car_setup[1].EngineLevel));
			car_params[0].MaxSpeedBase = car_params[0].MaxSpeed;
			car_params[0].SlideFactor = 0;
			car_params[0].Armor = car_armor_base_int_table[car_setup[1].Difficulty][5]+armor_bonus_int_table[car_setup[1].Difficulty][4];
			car_params[0].Health = 0x400*(0x64-car_setup[0].Damage);

			if((int)car_params[0].Armor > 0x384) car_params[0].Armor = 0x384;

			car_params[0].TurnBias = car_turn_bias_table[3];
			car_params[0].Ammo = car_params[0].Turbo = 512*200;
			car_params[0].NumGuns = 2;
			car_params[0].GunAngle[0] = 30;
			car_params[0].GunAngle[1] = -30;
			car_params[0].GunDistance[0] = car_params[0].GunDistance[1] = 19;
			car_params[0].GunType[0] = car_params[0].GunType[1] = 4;
			car_params[0].RocketFuel = car_setup[0].RocketFuel;
			car_params[0].Spikes = car_setup[0].Spikes;
			car_params[0].Mines = car_setup[0].Mines;
			car_params[0].Weapons = car_setup[0].Weapons;
			
			car_params[0].MoneyPickups = 0;
#if defined(DR_MULTIPLAYER)
		}
#endif // DR_MULTIPLAYER
	}

	car_params[0].ColorR = car_setup[0].ColorR;
	car_params[0].ColorG = car_setup[0].ColorG;
	car_params[0].ColorB = car_setup[0].ColorB;

	car_params[1].ColorR = car_setup[1].ColorR;
	car_params[1].ColorG = car_setup[1].ColorG;
	car_params[1].ColorB = car_setup[1].ColorB;

	car_params[2].ColorR = car_setup[2].ColorR;
	car_params[2].ColorG = car_setup[2].ColorG;
	car_params[2].ColorB = car_setup[2].ColorB;

	car_params[3].ColorR = car_setup[3].ColorR;
	car_params[3].ColorG = car_setup[3].ColorG;
	car_params[3].ColorB = car_setup[3].ColorB;

	strcpy((char *)car_params[0].Name, (char *)car_setup[0].Name);
	strcpy((char *)car_params[1].Name, (char *)car_setup[1].Name);
	strcpy((char *)car_params[2].Name, (char *)car_setup[2].Name);
	strcpy((char *)car_params[3].Name, (char *)car_setup[3].Name);   
}
