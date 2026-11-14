#include "drally.h"
#include "drally_structs_free.h"
#include "drmath.h"



// 0.0175 ~ Pi/180
void race_trig_lookup_init(void){

	int 	n;

	cos_lookup_table = (int *)allocateMemory(3601*sizeof(int));
	trig_lookup_table = (int *)allocateMemory(3601*sizeof(int));

	n = -1;
	while(++n < 0xe10){
		
		cos_lookup_table[n] = (int)(1024.0*dRMath_cos(0.0175*(double)n));
		trig_lookup_table[n] = (int)(1024.0*dRMath_sin(0.0175*(double)n));
	}
}
