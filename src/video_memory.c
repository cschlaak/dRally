#include "drally.h"

#define BANK_SIZE 0x10000

__BYTE__ VGA3_ACTIVESCREEN[0x8000];
__BYTE__ * VGA13_ACTIVESCREEN;
__BYTE__ VGA13_ACTIVESCREEN_2[320*240];
__BYTE__ VESA101_ACTIVESCREEN[640*480];

// Race-only native-resolution counterpart to VGA13_ACTIVESCREEN/_2 -- see
// the RACE_VGA13 comment in drally_display.h for why this is a separate
// buffer rather than just widening the shared one.
__BYTE__ * RACE_VGA13_ACTIVESCREEN;
__BYTE__ RACE_VGA13_ACTIVESCREEN_2[RS_X(320)*RS_Y(240)];


__POINTER__ A000 = VESA101_ACTIVESCREEN;
__POINTER__ B800 = VGA3_ACTIVESCREEN;

static void VESA101_SETBANK(int bank_n){

    A000 = VESA101_ACTIVESCREEN + bank_n*BANK_SIZE;
}


void VESA101_PRESENTSCREEN(void){

    VESA101_SETBANK(0);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR, BANK_SIZE);
    VESA101_SETBANK(1);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR+BANK_SIZE, BANK_SIZE);
    VESA101_SETBANK(2);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR+2*BANK_SIZE, BANK_SIZE);
    VESA101_SETBANK(3);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR+3*BANK_SIZE, BANK_SIZE);
    VESA101_SETBANK(4);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR+4*BANK_SIZE, 0xb000);
}

void VESA101_PRESENTBOTTOMSCREEN(void){

    VESA101_SETBANK(3);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR+3*BANK_SIZE, BANK_SIZE);
    VESA101_SETBANK(4);
    memcpy(A000, VESA101_ACTIVESCREEN_PTR+4*BANK_SIZE, 0xb000);
}

void VESA101_PRESENTRECTANGLE(__DWORD__ offset, __POINTER__ src, __DWORD__ w, __DWORD__ h){

    __DWORD__   row_index, col_index, bank_n;

    bank_n = offset>>0x10;
    VESA101_SETBANK(bank_n);

    row_index = -1;
    while(++row_index < h){

        if(((offset%BANK_SIZE)+w) > BANK_SIZE){

            col_index = -1;
            while(++col_index < w){

                if(((offset+col_index)>>0x10) != bank_n) VESA101_SETBANK(++bank_n);
                A000[((offset+col_index)%BANK_SIZE)] = src[col_index];
            }
        }
        else {
                
            if((offset>>0x10) != bank_n) VESA101_SETBANK(++bank_n);
            memcpy(A000+offset%BANK_SIZE, src, w);
        }

        offset += MENU_W;
        src += MENU_W;
    }
}

__DWORD__ VESA101_CHECKBANKS(void){

    VESA101_SETBANK(1);
    A000[0] = 0;
    VESA101_SETBANK(0);
    A000[0] = 1;
    VESA101_SETBANK(1);

    if(A000[0] == 1) return 1;

    VESA101_SETBANK(0);
    A000[0] = 0;

    return 0;
}
