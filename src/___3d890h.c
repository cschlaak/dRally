#include "drally.h"

	extern __BYTE__ menu_bpa_entry_buf[];
	extern __POINTER__ ___1a112ch__VESA101_ACTIVESCREEN_PTR;

void ___3d154h(const char * pal_name);
void ___12cb8h__VESA101_PRESENTSCREEN(void);
void ___3d1f0h(void);
void old_bpa_read(const char *, __POINTER__, const char *);
void bpk_decode2(__POINTER__, __POINTER__);
void __DISPLAY_SET_PALETTE_COLOR(__DWORD__ b, __DWORD__ g, __DWORD__ r, __DWORD__ n);
void __WAIT_5(void);

// Title Screen
void ___3d890h(void){

	__DWORD__ 	n;

	n = -1;
	while(++n < 0x100) __DISPLAY_SET_PALETTE_COLOR(0, 0, 0, n);

	___3d154h("startscr.pal");
	old_bpa_read("MENU.BPA", menu_bpa_entry_buf, "startscr.bpk");
	bpk_decode2(___1a112ch__VESA101_ACTIVESCREEN_PTR, menu_bpa_entry_buf);
	___12cb8h__VESA101_PRESENTSCREEN();
	___3d1f0h();
	__WAIT_5();
}
