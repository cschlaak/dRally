#include "drally.h"


// FADE IN
void palette_fade_in(void){

	int 	i;

	i = 0;
	while(i < 0x64){

		timing_wait_one_frame();
		setIntensitypalette_active(i);
		i += 0x4;
	}
}

// FADE OUT
void palette_fade_out(void){

	int 	i;

	i = 0x64;
	while(i >= 0){

		timing_wait_one_frame();
		setIntensitypalette_active(i);
		i -= 0x4;
	}
}

void palette_and_music_fade_out(void){
	
	int 	i;

	player_palette_apply();

	i = 100;
	while(i >= 0){

		timing_wait_one_frame();
		dRally_Sound_setMasterVolume(655*i);
		setIntensitypalette_active(i);
		i -= 4;
	}  
}
