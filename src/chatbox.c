#include "drally.h"
#include "drally_structs_free.h"

static __BYTE__ chatbox_line_colors[0x16];



void dRChatbox_clear(void){

    int     n;

    n = -1;
	while(++n < 0x16){

		strcpy(chatbox[n], "");
		chatbox_line_colors[n] = 0;
	}
}

void dRChatbox_push(const char * line, int col){

	int     n;

    n = -1;
	while(++n < 0x15){

		strcpy(chatbox[n], chatbox[n+1]);
		chatbox_line_colors[n] = chatbox_line_colors[n+1];
	}

	strcpy(chatbox[0x15], line);
	chatbox_line_colors[0x15] = col;
}

int dRChatbox_getFont(int line){

	return chatbox_line_colors[line];
}

char * dRChatbox_getLine(int line){

	return chatbox[line];
}
