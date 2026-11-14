#include "drally.h"
#include "drally_race.h"

static __DWORD__ race_setting_music = 1;
static __DWORD__ race_setting_narrow = 1;
static __DWORD__ race_setting_sfx = 1;
static __DWORD__ race_setting_shadows = 1;
static __DWORD__ race_setting_textures = 1;


static void __setSettings(int setting_type, int is_enabled){

    switch(setting_type){
    case RACE_NOTWIDE:      race_setting_narrow = is_enabled;  break;
    case RACE_MSX:          race_setting_music = is_enabled;  break;
    case RACE_SFX:          race_setting_sfx = is_enabled;  break;
    case RACE_TEXTURES:     race_setting_textures = is_enabled;  break;
    case RACE_SHADOWS:      race_setting_shadows = is_enabled;  break;
    default:                                             break;
    }
}

int dRally_Race_getSettings(int setting_type){

    switch(setting_type){
    case RACE_NOTWIDE:      return race_setting_narrow;
    case RACE_MSX:          return race_setting_music;
    case RACE_SFX:          return race_setting_sfx;
    case RACE_TEXTURES:     return race_setting_textures;
    case RACE_SHADOWS:      return race_setting_shadows;
    default:                return 0;
    }
}

void dRally_Race_setSettings(int setting_type)     { __setSettings(setting_type, 1); }
void dRally_Race_toggleSettings(int setting_type)  { __setSettings(setting_type, !dRally_Race_getSettings(setting_type)); }
