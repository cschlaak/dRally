#include "drally.h"
#include "drally_structs_free.h"
#include "watcom106.h"
#include "drally_fonts.h"



void netgames_list_draw_panel(__DWORD__ panel_x, __DWORD__ panel_y, __DWORD__ selected_slot){

    char        text[0x50];
    char        num_str[0x14];
    int         x, y, n;


    ui_dialog_frame_draw(panel_x, panel_y, 0x1c2, 0x10d, 1);
    font_print_at_xy(FONT_SMA3C, "Looking for netgames, press enter to join...", panel_x+0x14, panel_y+0xd);

    n = -1;
    while(++n < 4){

        itoa_watcom106(n+1, text, 0xa);
        strcat(text, ". ");

        x = (MENU_XY(panel_x+40, panel_y+0x34*n+41))-font_text_width_measure(text);
        y = x/MENU_W;
        x = x%MENU_W;
        font_print_at_xy((selected_slot != n)?FONT_SMA3B:FONT_SMA3A, text, x, y);

        if((strlen(netgames_list[n].name) > 0)&&((__BYTE__)netgames_list[n].name[0] != 0xff)){
                
            strcpy(text, netgames_list[n].name);
            strcat(text, "'s game");
            strcat(text, (netgames_list[n].weapons == 0)?" without ":" with ");
            strcat(text, "weapons");
            font_print_at_xy((selected_slot != n)?FONT_SMA3B:FONT_SMA3A, text, (panel_x+0x20)%MENU_W, (panel_y+0x34*n+0x29)+(panel_x+0x20)/MENU_W);
            strcpy(text, "Selected tracks: ");
            itoa_watcom106(netgames_list[n].n_tracks, num_str, 0xa);
            strcat(text, num_str);
            font_print_at_xy(FONT_SMA3B, text, (panel_x+0x20)%MENU_W, (panel_y+0x34*n+0x39)+(panel_x+0x20)/MENU_W);
            strcpy(text, "Starting money: $");
            strcat(text, netgames_list[n].money);
            font_print_at_xy(FONT_SMA3B, text, (panel_x+0x20)%MENU_W, (panel_y+0x34*n+0x49)+(panel_x+0x20)/MENU_W);
        }

        if((__BYTE__)netgames_list[n].name[0] == 0xff){

            font_print_at_xy(FONT_SMA3B, "--", (panel_x+0x20)%MENU_W, (panel_y+0x34*n+0x29)+(panel_x+0x20)/MENU_W);
            font_print_at_xy(FONT_SMA3B, "The netgame is already in use!", (panel_x+0x20)%MENU_W, (panel_y+0x34*n+0x39)+(panel_x+0x20)/MENU_W);
            font_print_at_xy(FONT_SMA3B, "--", (panel_x+0x20)%MENU_W, (panel_y+0x34*n+0x49)+(panel_x+0x20)/MENU_W);
        }
    }

    VESA101_PRESENTSCREEN();
}
