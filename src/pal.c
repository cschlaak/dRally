#include "drally.h"
#include "drally_structs_free.h"





void palette_menu_load(void){

	palette_load_by_name("menu.pal");
	memcpy(palette_original, palette_active, sizeof(palette_original));
}

void palette_load_by_name(const char * pal_name){

	int 		n;
	pal256_t	pal;

	bpa_read_entry("MENU.BPA", (__POINTER__)&pal, sizeof(pal), pal_name);

	n = -1;
	while(++n < 0x100){

		palette_active[n].r = (pal[n].r<<0x10)/0x64;
		palette_active[n].g = (pal[n].g<<0x10)/0x64;
		palette_active[n].b = (pal[n].b<<0x10)/0x64;
	}
}

// COLORS palette_active [0x40, ..., 0x60)
void palette_gradient_range_set(__DWORD__ f1, __DWORD__ f2, __DWORD__ f3){

	int 	n;

	n = -1;
	while(++n < 0x10){

		palette_active[n+0x40].r = ((f1*(16+9*n)/160)<<0x10)/0x64;
		palette_active[n+0x40].g = ((f2*(16+9*n)/160)<<0x10)/0x64;
		palette_active[n+0x40].b = ((f3*(16+9*n)/160)<<0x10)/0x64;

		palette_active[n+0x50].r = (((n*(63-f1)+16*f1)/16)<<0x10)/0x64;
		palette_active[n+0x50].g = (((n*(63-f2)+16*f2)/16)<<0x10)/0x64;
		palette_active[n+0x50].b = (((n*(63-f3)+16*f3)/16)<<0x10)/0x64;
	}
}

static __DWORD__ max_0x3f(__DWORD__ value){ return (value < 0x3f) ? value : 0x3f; }

void palette_gradient_accent_set(__DWORD__ f1, __DWORD__ f2, __DWORD__ f3){

	int 	n;

	n = -1;
	while(++n < 7){
	
		palette_active[n+0xb0].r = (max_0x3f(f1*(6*n+7)/42)<<0x10)/0x64;
		palette_active[n+0xb0].g = (max_0x3f(f2*(6*n+7)/42)<<0x10)/0x64;
		palette_active[n+0xb0].b = (max_0x3f(f3*(6*n+7)/42)<<0x10)/0x64;
	}
}






void setIntensitypalette_active(__DWORD__ i){

	__DWORD__ 	r, g, b, n;

	n = -1;
	while(++n < 0x100){

		r = ((i*palette_active[n].r+0x8000)>>0x10)&0xff;
		g = ((i*palette_active[n].g+0x8000)>>0x10)&0xff;
		b = ((i*palette_active[n].b+0x8000)>>0x10)&0xff;
		__DISPLAY_SET_PALETTE_COLOR(b, g, r, n);
	}
}
