#include "drally.h"
#include "sfx.h"
#include "drally_structs_free.h"


// POSITION, LAP COUNTER
void race_lap_position_update(void){

    int             i, j, n, LapPrevious, LapBest, LapRecord;
	__DWORD__ 	    next_segment, cell;
    int             progress, leader_progress, my_progress;
	__BYTE__ 	    pos;
    car_setup_t *   car_setup_list;
    car_param_t *   car_param_list;
    car_state_t *  car_state_list;


    car_setup_list = car_setup;
    car_param_list = car_params;
    car_state_list = racers;

    n = -1;
    while(++n < NUM_OF_CARS){

        // a wheel (1 or 2) on the next TRX_VAI segment advances the car
        cell = TRX_VAI[TRX_WIDTH_QTR*((int)car_state_list[n].Wheel1Y>>0x2)+((int)car_state_list[n].Wheel1X>>0x2)];
        next_segment = car_state_list[n].LapSegment+1;

        if(cell == next_segment){

            car_state_list[n].LapSegment++;
        }
        else {

            cell = TRX_VAI[TRX_WIDTH_QTR*((int)car_state_list[n].Wheel2Y>>0x2)+((int)car_state_list[n].Wheel2X>>0x2)];
            if(cell == next_segment) car_state_list[n].LapSegment++;
        }

        // the car centre on the last segment without having passed all the
        // others restarts the count
        cell = TRX_VAI[TRX_WIDTH_QTR*((int)car_state_list[n].YLocation>>0x2)+((int)car_state_list[n].XLocation>>0x2)];

        if(cell == track_lap_cells){
            
            if((int)track_lap_cells > (int)car_state_list[n].LapSegment) car_state_list[n].LapSegment = 0;
        }
    }

    j = -1;
    while(++j < NUM_OF_CARS){

        i = -1;
        while(++i < NUM_OF_CARS){

            if(car_state_list[i].Finished == 0){

                if(i != j){

                    if((int)car_state_list[j].LapSegment > (int)car_state_list[i].LapSegment){

                        if(car_state_list[j].Lap >= car_state_list[i].Lap){

                            if(car_state_list[j].Position > car_state_list[i].Position){

                                pos = car_state_list[j].Position;
                                car_state_list[j].Position = car_state_list[i].Position;
                                car_state_list[i].Position = pos;
                            }
                        }
                    }
                }
            }
        }
    }

    n = -1;
    while(++n < NUM_OF_CARS){

        if(car_state_list[n].LapSegment == track_lap_cells){

            if(race_final_lap_flag != 0){
            
                car_state_list[n].Finished = 1;
                car_param_list[n].MaxSpeed = 0.0f;
            }
            else {
                    
                car_state_list[n].Lap++;

                if(n == MY_CAR_IDX){
            
                    if(car_state_list[n].Lap == NUM_OF_LAPS){
                    
                        dRally_Sound_pushEffect(2, SFX_FINAL_LAP, 0, 0x10000, 0x50000, 0x8000);
                        lap_notification_timer = 210;
                    }

                    LapPrevious = 6000*LAP_PREVIOUS_MIN+100*LAP_PREVIOUS_SEC+LAP_PREVIOUS_100;
                    LapBest = 6000*LAP_BEST_MIN+100*LAP_BEST_SEC+LAP_BEST_100;
                    LapRecord = 6000*LAP_RECORD_MIN+100*LAP_RECORD_SEC+LAP_RECORD_100;

                    if((LapPrevious < LapBest)||(LapBest == 0)){
            
                        LAP_BEST_MIN = LAP_PREVIOUS_MIN;
                        LAP_BEST_SEC = LAP_PREVIOUS_SEC;
                        LAP_BEST_100 = LAP_PREVIOUS_100;
                    }

                    if((LapPrevious < LapRecord)||(LapRecord == 0)){

                        if((track_name[2] != 0x30)&&(lap_notification_timer == 0)) dRally_Sound_pushEffect(2, SFX_LAP_RECORD, 0, 0x10000, 0x50000, 0x8000);

                        LAP_RECORD_MIN = LAP_PREVIOUS_MIN;
                        LAP_RECORD_SEC = LAP_PREVIOUS_SEC;
                        LAP_RECORD_100 = LAP_PREVIOUS_100;
                    }
                    else {

                        lap_notification_timer = 0;
                    }

                    lap_record_ticks = lap_prev_ticks;
                    lap_display_timer = 210;
                    LAP_PREVIOUS_100 = 0;
                    LAP_PREVIOUS_SEC = 0;
                    LAP_PREVIOUS_MIN = 0;
                    lap_prev_ticks = 0;
                }
            }

            car_state_list[n].LapSegment = 0;
            if(car_state_list[n].Lap > NUM_OF_LAPS){

                car_state_list[n].Finished = 1;
                car_state_list[n].Lap = NUM_OF_LAPS;

                if(n == MY_CAR_IDX){
                
                    car_state_list[n].Drug = 0;
                    lap_display_timer = 9999;
                }

                car_param_list[n].MaxSpeed = 0.0f;
                race_final_lap_flag = 1;

                if(!strcmp(car_setup_list[n].Name, "DUKE NUKEM")&&(car_state_list[n].Position == 1)) dRally_Sound_pushEffect(2, SFX_HAIL_TO_THE_KING, 0, 0x10000, 0x50000, 0x8000);
            }
        }
    }

#if defined(DR_MULTIPLAYER)
    if(MULTIPLAYER_ACTIVE == 0){
#endif // DR_MULTIPLAYER

        if(car_param_list[0].Car != 6){

            // "you've been lapped": an opponent is more than one lap ahead
            leader_progress = 0;
            n = -1;
            while(++n < NUM_OF_CARS){

                progress = car_state_list[n].LapSegment+track_lap_cells*car_state_list[n].Lap;
                if((progress > leader_progress)&&(n != MY_CAR_IDX)) leader_progress = progress;
            }

            my_progress = car_state_list[MY_CAR_IDX].LapSegment+track_lap_cells*(car_state_list[MY_CAR_IDX].Lap+1);

            if((leader_progress > my_progress)&&(player_crashed_flag == 0)){

                player_crashed_flag = 1;
                dRally_Sound_pushEffect(2, SFX_YOUVE_BEEN_LAPPED, 0, 0x10000, 0x50000, 0x8000);
            }

            if((leader_progress < my_progress)&&(player_crashed_flag == 1)) player_crashed_flag = 0;
        }
#if defined(DR_MULTIPLAYER)
    }
#endif // DR_MULTIPLAYER
}
