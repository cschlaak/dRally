#include "drally.h"


// Quicksort of mp_player_ids[left..right] (signed), keeping the 0xb-byte
// name entries in bpk_15x150_buf in step.
void multiplayer_player_list_sort(__DWORD__ left_index, __DWORD__ right_index){

	int 		lo, i, j, k;
	__DWORD__ 	pivot, tmp;
	__BYTE__ 	tmpb;


	lo = left_index;

	while(1){

		i = lo;
		j = right_index;
		pivot = mp_player_ids[(lo+(int)right_index)/2];

		while(1){

			while((int)pivot > (int)mp_player_ids[i]) i++;
			while((int)pivot < (int)mp_player_ids[j]) j--;

			if(i <= j){

				tmp = mp_player_ids[i];
				mp_player_ids[i] = mp_player_ids[j];
				mp_player_ids[j] = tmp;

				k = -1;
				while(++k < 0xb){

					tmpb = bpk_15x150_buf[0xb*i+k];
					bpk_15x150_buf[0xb*i+k] = bpk_15x150_buf[0xb*j+k];
					bpk_15x150_buf[0xb*j+k] = tmpb;
				}

				j--;
				i++;
			}

			if(i >= j) break;
		}

		if(j > lo) multiplayer_player_list_sort(lo, j);

		if(i >= (int)right_index) break;
		lo = i;
	}
}
