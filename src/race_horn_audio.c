#include "drally.h"
#include "drmath.h"
#include "drally_structs_free.h"




#define CTRL_HORN_BITS		0x42	// horn: brake (0x02) + 0x40, see race_input_capture.c
#define HORN_CHANNEL_BASE	0xb		// sound effect channel of car n's horn: HORN_CHANNEL_BASE+n

// HORNS
void race_horn_audio(void){

	int 			n, k, honking, sample, dx, dy, distance, volume;
	__DWORD__ 		freq;
	car_state_t * 	car_state_list;


	car_state_list = racers;

	if((int)getCounter(1) <= 0xbe) return;	// not before the start lights are done

	current_car_idx = 0;

	n = -1;
	while(++n < (int)NUM_OF_CARS){

		current_car_idx = n;

		// Any horn press among this frame's inputs? Its bits are cleared, so
		// the horn doesn't also act as a brake.
		honking = 0;

		k = -1;
		while(++k < (int)getCounter(5)){

			if((car_state_list[n].Ctrls[k]&CTRL_HORN_BITS) == CTRL_HORN_BITS){

				car_state_list[n].Ctrls[k] &= 0xbd;
				honking = 1;
			}
		}

		sample = 0x21+((int)car_params[n].Car > 1);	// two horn sounds, by car model

		if(!honking||(car_state_list[n].Finished != 0)){

			if(car_state_list[n].HornPlaying == 1){

				car_state_list[n].HornPlaying = 0;
				dRally_Sound_freeEffectChannel(HORN_CHANNEL_BASE+n);
			}
		}
		else if(car_state_list[n].HornPlaying == 0){

			car_state_list[n].HornPlaying = 1;
			freq = 0x21000+(n<<0xc);	// each car's horn slightly higher pitched

			if(n != (int)MY_CAR_IDX){

				// other cars: quieter with distance, silent from ~430 px
				dx = (int)((double)car_state_list[n].XLocation-(double)car_state_list[MY_CAR_IDX].XLocation);
				dy = (int)((double)car_state_list[n].YLocation-(double)car_state_list[MY_CAR_IDX].YLocation);
				distance = (int)dRMath_sqrt((double)(int)(dx*dx+dy*dy));
				volume = 0x9500-0x58*distance;

				if(volume > 0) dRally_Sound_pushEffect(HORN_CHANNEL_BASE+n, sample, 0, volume, freq, 0x8000);
			}
			else {

				dRally_Sound_pushEffect(HORN_CHANNEL_BASE+n, sample, 0, 0x10000, freq, 0x8000);
			}
		}
	}

	current_car_idx = n;
}
