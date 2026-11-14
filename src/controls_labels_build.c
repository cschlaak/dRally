#include "drally.h"
#include "drally_structs_free.h"

	
void controls_labels_build(void){

	int 	n;


	n = -1;
	while(++n < 0x100) strcpy(key_label_table+0xf*n, "UNAVAILABLE ");

	strcpy(key_label_table+0x00f, "esc         ");
	strcpy(key_label_table+0x01e, "1           ");
	strcpy(key_label_table+0x02d, "2           ");
	strcpy(key_label_table+0x03c, "3           ");
	strcpy(key_label_table+0x04b, "4           ");
	strcpy(key_label_table+0x05a, "5           ");
	strcpy(key_label_table+0x069, "6           ");
	strcpy(key_label_table+0x078, "7           ");
	strcpy(key_label_table+0x087, "8           ");
	strcpy(key_label_table+0x096, "9           ");
	strcpy(key_label_table+0x0a5, "0           ");
	strcpy(key_label_table+0x0b4, "minus       ");
	strcpy(key_label_table+0x0c3, "equal       ");
	strcpy(key_label_table+0x0d2, "backspace   ");
	strcpy(key_label_table+0x0e1, "tab         ");
	strcpy(key_label_table+0x0f0, "q           ");
	strcpy(key_label_table+0x0ff, "w           ");
	strcpy(key_label_table+0x10e, "e           ");
	strcpy(key_label_table+0x11d, "r           ");
	strcpy(key_label_table+0x12c, "t           ");
	strcpy(key_label_table+0x13b, "y           ");
	strcpy(key_label_table+0x14a, "u           ");
	strcpy(key_label_table+0x159, "i           ");
	strcpy(key_label_table+0x168, "o           ");
	strcpy(key_label_table+0x177, "p           ");
	strcpy(key_label_table+0x186, "left bracket");
	strcpy(key_label_table+0x195, "right bracket");
	strcpy(key_label_table+0x1a4, "enter       ");
	strcpy(key_label_table+0x1b3, "left control");
	strcpy(key_label_table+0x1c2, "a           ");
	strcpy(key_label_table+0x1d1, "s           ");
	strcpy(key_label_table+0x1e0, "d           ");
	strcpy(key_label_table+0x1ef, "f           ");
	strcpy(key_label_table+0x1fe, "g           ");
	strcpy(key_label_table+0x20d, "h           ");
	strcpy(key_label_table+0x21c, "j           ");
	strcpy(key_label_table+0x22b, "k           ");
	strcpy(key_label_table+0x23a, "l           ");
	strcpy(key_label_table+0x249, "semicolon   ");
	strcpy(key_label_table+0x258, "tick        ");
	strcpy(key_label_table+0x267, "apostrophe  ");
	strcpy(key_label_table+0x276, "left shift  ");
	strcpy(key_label_table+0x285, "backslash   ");
	strcpy(key_label_table+0x294, "z           ");
	strcpy(key_label_table+0x2a3, "x           ");
	strcpy(key_label_table+0x2b2, "c           ");
	strcpy(key_label_table+0x2c1, "v           ");
	strcpy(key_label_table+0x2d0, "b           ");
	strcpy(key_label_table+0x2df, "n           ");
	strcpy(key_label_table+0x2ee, "m           ");
	strcpy(key_label_table+0x2fd, "comma       ");
	strcpy(key_label_table+0x30c, "period      ");
	strcpy(key_label_table+0x31b, "slash       ");
	strcpy(key_label_table+0x32a, "right shift ");
	strcpy(key_label_table+0x339, "keypad-star ");
	strcpy(key_label_table+0x348, "left alt    ");
	strcpy(key_label_table+0x357, "space       ");
	strcpy(key_label_table+0x366, "capslock    ");
	strcpy(key_label_table+0x375, "f1          ");
	strcpy(key_label_table+0x384, "f2          ");
	strcpy(key_label_table+0x393, "f3          ");
	strcpy(key_label_table+0x3a2, "f4          ");
	strcpy(key_label_table+0x3b1, "f5          ");
	strcpy(key_label_table+0x3c0, "f6          ");
	strcpy(key_label_table+0x3cf, "f7          ");
	strcpy(key_label_table+0x3de, "f8          ");
	strcpy(key_label_table+0x3ed, "f9          ");
	strcpy(key_label_table+0x3fc, "f10         ");
	strcpy(key_label_table+0x40b, "numlock     ");
	strcpy(key_label_table+0x41a, "scrolllock  ");
	strcpy(key_label_table+0x429, "keypad-7    ");
	strcpy(key_label_table+0x438, "keypad-8    ");
	strcpy(key_label_table+0x447, "keypad-9    ");
	strcpy(key_label_table+0x456, "keypad-minus");
	strcpy(key_label_table+0x465, "keypad-4    ");
	strcpy(key_label_table+0x474, "keypad-5    ");
	strcpy(key_label_table+0x483, "keypad-6    ");
	strcpy(key_label_table+0x492, "keypad-plus ");
	strcpy(key_label_table+0x4a1, "keypad-1    ");
	strcpy(key_label_table+0x4b0, "keypad-2    ");
	strcpy(key_label_table+0x4bf, "keypad-3    ");
	strcpy(key_label_table+0x4ce, "keypad-0    ");
	strcpy(key_label_table+0x4dd, "keypad-del  ");
	strcpy(key_label_table+0x4ec, "sysreq      ");
	strcpy(key_label_table+0x519, "f11         ");
	strcpy(key_label_table+0x528, "f12         ");
	strcpy(key_label_table+0x924, "keypad-enter");
	strcpy(key_label_table+0x933, "right control");
	strcpy(key_label_table+0xa9b, "keypad-slash");
	strcpy(key_label_table+0xab9, "prtsc       ");	// ???
	strcpy(key_label_table+0xab9, "printscr    ");	// ???
	strcpy(key_label_table+0xac8, "right alt   ");
	strcpy(key_label_table+0xba9, "home        ");
	strcpy(key_label_table+0xbb8, "up arrow    ");
	strcpy(key_label_table+0xbc7, "page up     ");
	strcpy(key_label_table+0xbe5, "left arrow  ");
	strcpy(key_label_table+0xc03, "right arrow ");
	strcpy(key_label_table+0xc21, "end         ");
	strcpy(key_label_table+0xc30, "down arrow  ");
	strcpy(key_label_table+0xc3f, "page down   ");
	strcpy(key_label_table+0xc4e, "ins         ");
	strcpy(key_label_table+0xc5d, "del         ");

	strcpy(menu_row_labels[6][0], "Accelerate    ");
	strcpy(menu_row_labels[6][1], "Brake        ");
	strcpy(menu_row_labels[6][2], "Steer Left    \xfa\xfa");
	strcpy(menu_row_labels[6][3], "Steer Right   \xfa\xfa\xfa\xfa\xfa\xfa");
	strcpy(menu_row_labels[6][4], "Turbo Boost  \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
	strcpy(menu_row_labels[6][5], "Machine Gun  \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
	strcpy(menu_row_labels[6][6], "Drop Mine    \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
	strcpy(menu_row_labels[6][7], "Horn        \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");

	strcat(menu_row_labels[6][0], key_label_table+0xf*kb_control.accelerate);
	strcat(menu_row_labels[6][1], key_label_table+0xf*kb_control.brake);
	strcat(menu_row_labels[6][2], key_label_table+0xf*kb_control.steer_left);
	strcat(menu_row_labels[6][3], key_label_table+0xf*kb_control.steer_right);
	strcat(menu_row_labels[6][4], key_label_table+0xf*kb_control.turbo_boost);
	strcat(menu_row_labels[6][5], key_label_table+0xf*kb_control.machine_gun);
	strcat(menu_row_labels[6][6], key_label_table+0xf*kb_control.drop_mine);
	strcat(menu_row_labels[6][7], key_label_table+0xf*kb_control.horn);

	
}
