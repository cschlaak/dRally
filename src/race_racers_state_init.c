#include "drally.h"
#include "drally_structs_free.h"




void race_racers_state_init(void){

	int 	i, n;
	car_state_t * 	car_state_list;
	car_param_t * 	car_param_list;
	car_setup_t * 	car_setup_list;

	car_state_list = racers;
	car_param_list = car_params;
	car_setup_list = car_setup;

	n = -1;
	while(++n < 4){

		car_state_list[n].PrevX = car_state_list[n].XLocation;
		car_state_list[n].PrevY = car_state_list[n].YLocation;
		car_state_list[n].Direction = (float)(3.75*(double)(int)car_state_list[n].ImgIndex);
		car_state_list[n].PrevDirection = car_state_list[n].Direction;
		car_state_list[n].ImgOffset = sizeof(img40x40)*car_state_list[n].ImgIndex+sizeof(car_spins_t)*n;
		car_state_list[n].Lap = 1;
		car_state_list[n].Position = n+1;
		car_state_list[n].DustSpawnTick = 0;

		if((n > 0)||(car_param_list[0].Car != 6)){

			palette_gradient_build(10*n+15, (float)(int)car_param_list[n].ColorR, (float)(int)car_param_list[n].ColorG, (float)(int)car_param_list[n].ColorB);
		}

		car_state_list[n].EnginePitchBase = 0;
		car_state_list[n].LapSegment = 0;
		car_state_list[n].Speed = 0.0f;
		car_state_list[n].Finished = 0;
		car_state_list[n].WallContact = 0;
		car_state_list[n].CarHitX = 0;
		car_state_list[n].EnginePitchRange = 0x1388*car_setup_list[n].EngineLevel+0x3a98;
		car_state_list[n].CarHitY = 0;
		car_state_list[n].TurnRate = car_param_list[n].TurnRate;

		i = -1;
		while(++i < 0x10){

			car_state_list[n].Ctrls[i] = 0;
			car_state_list[n].ActionFlags[i] = 0;
		}

		car_state_list[n].Slide = 0.0f;
		car_state_list[n].SteerBuild = 0.0f;
		car_state_list[n].PushVX = 0.0f;
		car_state_list[n].PushVY = 0.0f;
		car_state_list[n].Spin = 0.0f;
		car_state_list[n].AiBrakeTimer = 0;
		car_state_list[n].AiBoostTimer = 0;
		car_state_list[n].WallHitCount = 0;
		car_state_list[n].CarHitCount = 0;
		car_state_list[n].UnstickDX = 0.0f;
		car_state_list[n].UnstickDY = 0.0f;
		car_state_list[n].UnstickRadius = 0;
		car_state_list[n].UnstickTries = 0;
		car_state_list[n].MineCooldown = 0;
		car_state_list[n].MineTimer = 0;
		car_state_list[n].ShotFrame0 = 0;
		car_state_list[n].ShotFrame1 = 0;
		car_state_list[n].ShotFrame2 = 0;
		car_state_list[n].ActionFlags_i = 0;
		car_state_list[n].ActionFlags_r = 0;

		i = -1;
		while(++i < 0xf){

			car_state_list[n].DustLeftTimer[i] = 0;
			car_state_list[n].DustRightTimer[i] = 0;
		}

		car_state_list[n].MuzzleFlash = 0;
		car_state_list[n].BurnFrame = 0;
		car_state_list[n].AnimTick = 0;
		car_state_list[n].Drug = 0;
		car_state_list[n].BloodTrailTicks = 0;
		car_state_list[n].HornPlaying = 0;
		car_state_list[n].AiHorn = 0;
		ctrl_buf_idx = 0xf;
	}

	current_car_idx = 4;
}
