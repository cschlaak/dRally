#include "drally.h"
#include "drally_structs_fixed.h"


// Sorts race_finish_order's 4-entry slice car_slice_index (easy/medium/hard
// race: 0/1/2), entries start_index..end_index, by the racers' car, lowest
// first. The original's quicksort, kept step for step (middle pivot, the
// loop ends at i == j without visiting that entry) so equal cars keep the
// order they always had.
void racers_sort_by_car_in_slice(__DWORD__ start_index, __DWORD__ end_index, __DWORD__ car_slice_index){

	__BYTE__ *	order;
	racer_t * 	racer_list;
	int 		left, right, i, j, pivot_car;
	__BYTE__ 	tmp;

	racer_list = racers_table;
	order = race_finish_order+4*car_slice_index;
	left = (int)start_index;
	right = (int)end_index;

	while(1){

		i = left;
		j = right;
		pivot_car = (int)racer_list[order[(left+right)/2]].car;

		do {

			while((int)racer_list[order[i]].car < pivot_car) i++;
			while((int)racer_list[order[j]].car > pivot_car) j--;

			if(i <= j){

				tmp = order[i];
				order[i] = order[j];
				order[j] = tmp;
				i++;
				j--;
			}
		} while(i < j);

		if(j > left) racers_sort_by_car_in_slice(left, j, car_slice_index);
		if(i >= right) return;
		left = i;	// the right part, without recursing
	}
}
