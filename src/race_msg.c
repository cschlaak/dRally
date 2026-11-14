#include "drally.h"
#include "drenums.h"


static const char * MSG_GAME_PAUSED[9] = {
	[0] = "                                ",
	[1] = "                                ",
	[2] = "                                ",
	[3] = "     G A M E   P A U S E D !    ",
	[4] = "                                ",
	[5] = "                                ",
	[6] = "                                ",
	[7] = "                                ",
	[8] = "    PRESS ENTER TO CONTINUE     "
};

static const char * MSG_RACE_OVER[9] = {
	[0] = "                                ",
	[1] = "                                ",
	[2] = "                                ",
	[3] = "      R A C E    O V E R !      ",
	[4] = "                                ",
	[5] = "                                ",
	[6] = "                                ",
	[7] = "                                ",
	[8] = "    PRESS ENTER TO CONTINUE     "
};

static const char * MSG_ABOUT_TO_ABORT[9] = {
	[0] = "                                ",
	[1] = "                                ",
	[2] = " S O M E O N E   I S   A B O U T",
	[3] = "   T O   A B O R T   R A C E !  ",
	[4] = "                                ",
	[5] = "                                ",
	[6] = "                                ",
	[7] = "  WAITING FOR SIGNAL FROM HOST  ",
	[8] = "                                "
};

static const char * MSG_ABORT_RACE[9] = {
	[0] = "                                ",
	[1] = "                                ",
	[2] = "                                ",
	[3] = "      A B O R T   R A C E !     ",
	[4] = "                                ",
	[5] = "             Y / N              ",
	[6] = "                                ",
	[7] = "                                ",
	[8] = "                                "
};

static const char * MSG_ABORT_DEMO[9] = {
	[0] = "                                ",
	[1] = "                                ",
	[2] = "                                ",
	[3] = "      A B O R T   D E M O !     ",
	[4] = "                                ",
	[5] = "             Y / N              ",
	[6] = "                                ",
	[7] = "                                ",
	[8] = "                                "
};

static const char * MSG_CONNECTION_LOST[9] = {
	[0] = "                                ",
	[1] = "                                ",
	[2] = "     M U L T I P L A Y E R      ",
	[3] = "      C O N N E C T I O N       ",
	[4] = "           L O S T !            ",
	[5] = "                                ",
	[6] = "                                ",
	[7] = "                                ",
	[8] = "      PRESS ENTER TO ABORT      "
};

static const char * MSG_WELCOME[9] = {
	[0] = "     WELCOME TO DEATH RALLY!    ",
	[1] = "                                ",
	[2] = " PRESS                          ",
	[3] = "    F1-INFO SCREEN              ",
	[4] = "     P-PAUSE                    ",
	[5] = "   TAB-TOGGLE STATUS BAR        ",
	[6] = "   ESC-ABORT RACE               ",
	[7] = "                                ",
	[8] = "    PRESS ENTER TO CONTINUE     "
};

// GAME PAUSED BACKGROUND
static void race_message_overflow_handler(void){

	memcpy(CPY_GEN_MES_BPK, GEN_MES_BPK, RS2(0x3c90));
}

// Draws one line of 6x6 (classic) text into the native (RS_X(204) x RS_Y(76))
// message box copy, with the native font -- positions are the original's
// classic ones, scaled.
static void race_msg_line_draw(__DWORD__ col_offset, __DWORD__ row_index, const char * text){

	race_text6x6_draw(CPY_GEN_MES_BPK+RS_X(0xcc)*RS_Y(8*row_index+6)+RS_X(6*(col_offset+1)), RS_X(0xcc), text);
}

static void printmsg(const char * msg[]){

	int 	n;

	n = -1;
	while(++n < 9) race_msg_line_draw(0, n, msg[n]);
}

void race_msg(int msg_no){

	race_message_overflow_handler();	// GAME PAUSED BACKGROUND

    switch(msg_no){
    case E_GAME_PAUSED:
        printmsg(MSG_GAME_PAUSED);
        break;
    case E_RACE_OVER:
        printmsg(MSG_RACE_OVER);
        break;
    case E_ABOUT_TO_ABORT:
        printmsg(MSG_ABOUT_TO_ABORT);
        break;
    case E_ABORT_RACE:
        printmsg(MSG_ABORT_RACE);
        break;
    case E_CONNECTION_LOST:
        printmsg(MSG_CONNECTION_LOST);
        break;
    case E_WELCOME:
        printmsg(MSG_WELCOME);
        break;
    default:
        break;
    }
}
