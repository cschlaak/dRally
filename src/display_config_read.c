#include "drally.h"
#include "watcom106.h"

#define DISPLAY_INI_FILE_NAME			"DISPLAY.INI"
#define DISPLAY_INI_KEY_SCALING			"SCALING"
#define DISPLAY_INI_KEY_SCALING_RACE	"SCALING_RACE"
#define DISPLAY_INI_KEY_SCALING_MENU	"SCALING_MENU"
#define DISPLAY_INI_KEY_INTEGER_SCALE	"INTEGER_SCALE"
#define DISPLAY_INI_KEY_FULLSCREEN		"FULLSCREEN"

// SDL_SCALEMODE_PIXELART came with SDL 3.4; an older SDL3 gets nearest-neighbour
#if SDL_VERSION_ATLEAST(3, 4, 0)
#define DISPLAY_SCALEMODE_PIXELART		SDL_SCALEMODE_PIXELART
#else
#define DISPLAY_SCALEMODE_PIXELART		SDL_SCALEMODE_NEAREST
#endif


/*
	Reads the optional DISPLAY.INI (next to the executable, like
	NETWORK.INI): how the game's picture is scaled to the window.

		SCALING_RACE=<mode>    the race view; default pixelart
		SCALING_MENU=<mode>    every other screen: menus, shop, cinematics;
		                       default linear
		SCALING=<mode>         both (a later SCALING_RACE/_MENU line overrides it)

	  <mode>: pixelart       sharp pixels, only their edges blended where the
		                       window isn't a whole multiple of the picture
		        nearest        sharp pixels, some a screen pixel wider than others
		        linear         smooth (blurred)

		INTEGER_SCALE=0        default: the picture fills the window (keeping its
		                       aspect ratio, black bars on the other sides)
		INTEGER_SCALE=1        only whole multiples of the picture's size, black
		                       borders around it (a picture bigger than the window
		                       -- the race view -- is still shrunk to fit)
		FULLSCREEN=0           default: in a window
		FULLSCREEN=1           fullscreen (Alt+Enter switches, and saves this line)

	Blank lines and lines starting with '#' or ';' are ignored. A missing file
	or key keeps the default.
*/
// A SCALING value: PIXELART/NEAREST/LINEAR (upper case), or the mode unchanged.
static void scale_mode_parse(const char * key, const char * value, SDL_ScaleMode * mode){

	if(strcmp(value, "PIXELART") == 0) *mode = DISPLAY_SCALEMODE_PIXELART;
	else if(strcmp(value, "NEAREST") == 0) *mode = SDL_SCALEMODE_NEAREST;
	else if(strcmp(value, "LINEAR") == 0) *mode = SDL_SCALEMODE_LINEAR;
	else printf("[%s] Invalid value \"%s\" for %s= (PIXELART, NEAREST or LINEAR), ignored.\n", DISPLAY_INI_FILE_NAME, value, key);
}

void display_config_read(SDL_ScaleMode * scale_race, SDL_ScaleMode * scale_menu, __BYTE__ * integer_scale, __BYTE__ * fullscreen){

	FILE *	fd;
	char 	line[0x100];
	char 	key[0x100];
	char 	value[0x100];
	char *	eq;

	*scale_race = DISPLAY_SCALEMODE_PIXELART;
	*scale_menu = SDL_SCALEMODE_LINEAR;
	*integer_scale = 0;
	*fullscreen = 0;

	if(!(fd = strupr_fopen(DISPLAY_INI_FILE_NAME, "rb"))) return;

	while(fgets(line, sizeof(line), fd)){

		str_trim_inplace(line);
		if((line[0] == 0)||(line[0] == '#')||(line[0] == ';')) continue;

		if((eq = strchr(line, '=')) == (char *)0) continue;

		*eq = 0;
		strcpy(key, line);
		strcpy(value, eq+1);
		str_trim_inplace(key);
		str_trim_inplace(value);
		strupr_watcom106(key);
		strupr_watcom106(value);

		if(strcmp(key, DISPLAY_INI_KEY_SCALING) == 0){

			SDL_ScaleMode 	both = SDL_SCALEMODE_INVALID;

			scale_mode_parse(key, value, &both);
			if(both != SDL_SCALEMODE_INVALID) *scale_race = *scale_menu = both;
		}

		if(strcmp(key, DISPLAY_INI_KEY_SCALING_RACE) == 0) scale_mode_parse(key, value, scale_race);
		if(strcmp(key, DISPLAY_INI_KEY_SCALING_MENU) == 0) scale_mode_parse(key, value, scale_menu);

		if(strcmp(key, DISPLAY_INI_KEY_INTEGER_SCALE) == 0){

			if((strcmp(value, "0") == 0)||(strcmp(value, "1") == 0)) *integer_scale = (value[0] == '1');
			else printf("[%s] Invalid value \"%s\" for %s=, using 0 instead.\n", DISPLAY_INI_FILE_NAME, value, DISPLAY_INI_KEY_INTEGER_SCALE);
		}

		if(strcmp(key, DISPLAY_INI_KEY_FULLSCREEN) == 0){

			if((strcmp(value, "0") == 0)||(strcmp(value, "1") == 0)) *fullscreen = (value[0] == '1');
			else printf("[%s] Invalid value \"%s\" for %s=, using 0 instead.\n", DISPLAY_INI_FILE_NAME, value, DISPLAY_INI_KEY_FULLSCREEN);
		}
	}

	fclose(fd);
}

// Writes FULLSCREEN=0/1 into DISPLAY.INI (Alt+Enter): replaces that line, or
// adds it -- every other line stays as it is; no file yet: one with just it.
void display_config_fullscreen_save(__BYTE__ fullscreen){

	FILE *	fd;
	char 	text[0x2000];
	char 	line[0x100];
	char 	key[0x100];
	char *	eq;
	int 	len, found;

	text[0] = 0;
	len = 0;
	found = 0;

	if((fd = strupr_fopen(DISPLAY_INI_FILE_NAME, "rb")) != (FILE *)0){

		while(fgets(line, sizeof(line), fd)){

			strcpy(key, line);
			if((eq = strchr(key, '=')) != (char *)0){

				*eq = 0;
				str_trim_inplace(key);
				strupr_watcom106(key);

				if(strcmp(key, DISPLAY_INI_KEY_FULLSCREEN) == 0){

					if(found) continue;		// one line is enough
					found = 1;
					snprintf(line, sizeof(line), "%s=%d\n", DISPLAY_INI_KEY_FULLSCREEN, fullscreen ? 1 : 0);
				}
			}

			if(len+(int)strlen(line)+1 >= (int)sizeof(text)) break;		// (a 8 KB DISPLAY.INI?)
			strcpy(text+len, line);
			len += (int)strlen(line);
		}

		fclose(fd);
	}

	if(!found){

		if((len > 0)&&(text[len-1] != '\n')) text[len++] = '\n';
		snprintf(text+len, sizeof(text)-len, "%s=%d\n", DISPLAY_INI_KEY_FULLSCREEN, fullscreen ? 1 : 0);
	}

	if((fd = strupr_fopen(DISPLAY_INI_FILE_NAME, "wb")) == (FILE *)0){

		printf("[%s] Can't write the file.\n", DISPLAY_INI_FILE_NAME);
		return;
	}

	fputs(text, fd);
	fclose(fd);
}
