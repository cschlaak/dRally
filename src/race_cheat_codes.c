#include "drally.h"
#include "drally_keyboard.h"
#include "drally_structs_free.h"

static __BYTE__ cheat_code_buffer[0xf];



// INRACE CHEATS
void race_cheat_codes(void){

	__BYTE__ 		scan;
	int 			n;
	car_state_t *	car_state_list;


	car_state_list = racers;

	if((scan = input_poll_key()) != 0){

		n = -1;
		while(++n < 0xe) cheat_code_buffer[n] = cheat_code_buffer[n+1];

		cheat_code_buffer[0xe] = scan;

		if((cheat_code_buffer[0xb] == DR_SCAN_D)
		&&(cheat_code_buffer[0xc] == DR_SCAN_R)
		&&(cheat_code_buffer[0xd] == DR_SCAN_U)
		&&(cheat_code_buffer[0xe] == DR_SCAN_G)){
		
			car_state_list[MY_CAR_IDX].Drug = 0xf423f;	// 999999
		}

		if((cheat_code_buffer[0xa] == DR_SCAN_D)
		&&(cheat_code_buffer[0xb] == DR_SCAN_R)
		&&(cheat_code_buffer[0xc] == DR_SCAN_I)
		&&(cheat_code_buffer[0xd] == DR_SCAN_N)
		&&(cheat_code_buffer[0xe] == DR_SCAN_K)){
			
			car_params[MY_CAR_IDX].RocketFuel = 1;
		}

		if((cheat_code_buffer[0xb] == DR_SCAN_D)
		&&(cheat_code_buffer[0xc] == DR_SCAN_R)
		&&(cheat_code_buffer[0xd] == DR_SCAN_U)
		&&(cheat_code_buffer[0xe] == DR_SCAN_B)){
		
			cheat_full_health = 1;
		}


		if((cheat_code_buffer[0xa] == DR_SCAN_D)
		&&(cheat_code_buffer[0xb] == DR_SCAN_R)
		&&(cheat_code_buffer[0xc] == DR_SCAN_E)
		&&(cheat_code_buffer[0xd] == DR_SCAN_A)
		&&(cheat_code_buffer[0xe] == DR_SCAN_D)){
		
			cheat_full_rocket_fuel = 1;
		}

		if((cheat_code_buffer[0xb] == DR_SCAN_D)
		&&(cheat_code_buffer[0xc] == DR_SCAN_R)
		&&(cheat_code_buffer[0xd] == DR_SCAN_A)
		&&(cheat_code_buffer[0xe] == DR_SCAN_G)){
	
			cheat_full_turbo = 1;
		}
	}

	if(cheat_full_health != 0) car_params[MY_CAR_IDX].Health = 0x19000;
	if(cheat_full_rocket_fuel != 0) car_params[MY_CAR_IDX].Ammo = 0x19000;
	if(cheat_full_turbo != 0) car_params[MY_CAR_IDX].Turbo = 0x19000;
}
