#include "drally_structs_fixed.h"
#include "watcom106.h"
#include "drencryption.h"


static __BYTE__ rolb(__BYTE__ b, int rotate_amount){ return (b<<rotate_amount)|(b>>(8-rotate_amount)); }
static __BYTE__ rorb(__BYTE__ b, int rotate_amount){ return (b>>rotate_amount)|(b<<(8-rotate_amount)); }

void dREncryption_encodeSavedGame(saved_game_t * sg){

	int byte_offset;

	sg->key = rand_watcom106()%0xff;

	byte_offset = 0;
	while(++byte_offset < sizeof(saved_game_t)) *((__BYTE__ *)sg+byte_offset) = rorb(*((__BYTE__ *)sg+byte_offset)+0x11*byte_offset-sg->key, byte_offset%6);
}

void dREncryption_decodeSavedGame(saved_game_t * sg){

	int byte_offset;

	byte_offset = 0;
	while(++byte_offset < sizeof(saved_game_t)) *((__BYTE__ *)sg+byte_offset) = rolb(*((__BYTE__ *)sg+byte_offset), byte_offset%6)-0x11*byte_offset+sg->key;
}

void dREncryption_decodeCMF(__POINTER__ data, size_t size){

	size_t	byte_index;

	if(data&&size){

		byte_index = -1;
		while(++byte_index < size) *((__BYTE__ *)data+byte_index) = (__BYTE__)(rolb(*((__BYTE__ *)data+byte_index), byte_index%7)+0xef*byte_index+0x93);
	}
}
