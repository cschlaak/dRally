#include "drally.h"
#include "sound_internal.h"

s3m_position_t S3M_Position = {0, 0};
s3m_position_t S3M_NewPosition = {0, 0};
int S3M_UpdatePosition = 0;

__DWORD__ sound_s3m_get_position(void){    // getPosition

	__DWORD__ 	rslt;

	if(S3M_Position.Order){

		rslt = S3M_Position.Order-1;
		rslt <<= 8;
		rslt += S3M_Position.Row;

		return rslt&0xffff;
	}

	return 0xffffffff;
}

__BYTE__ sound_s3m_set_position(__DWORD__ position){    // setPosition

    if((S3M_UpdatePosition = !(position == 0xffffffff))){

	    S3M_NewPosition.Order = position>>8;
        S3M_NewPosition.Row = position;
    }

	return 1;
}
