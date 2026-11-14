#include "drally.h"
#include "gamepad.h"



// Alt+Enter: fullscreen on/off (not passed on to the game as Enter)
static __BYTE__ fullscreen_toggle_key(const SDL_KeyboardEvent * key){

    return ((key->scancode == SDL_SCANCODE_RETURN)||(key->scancode == SDL_SCANCODE_KP_ENTER))&&(key->mod&SDL_KMOD_ALT);
}

void IO_Loop(void){

    SDL_Event e;

    while(SDL_PollEvent(&e)){

        if(e.type == SDL_EVENT_KEY_DOWN){

            if(fullscreen_toggle_key(&e.key)){

                if(!e.key.repeat) dRally_Display_toggleFullscreen();
            }
            else dRally_Keyboard_make(e.key.scancode, e.key.mod);
        }
        else if(e.type == SDL_EVENT_KEY_UP){

            dRally_Keyboard_break(e.key.scancode);
        }
        else if((e.type >= SDL_EVENT_GAMEPAD_AXIS_MOTION)&&(e.type <= SDL_EVENT_GAMEPAD_REMOVED)){

            gamepad_event(&e);
        }
        else if((e.type == SDL_EVENT_AUDIO_DEVICE_ADDED)||(e.type == SDL_EVENT_AUDIO_DEVICE_REMOVED)||(e.type == SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED)){

            // SDL may have moved the sound to another device: say which
            dRally_Sound_deviceReport();
        }
        else if(e.type == SDL_EVENT_QUIT){

            // window closed: quit as on CTRL+ALT+DEL -- ctrlaltdel_handler is
            // the cleanup for where the game is (menus, race: it saves the
            // config, leaves the network game, frees everything)
            ctrlaltdel_handler();
        }
    }

    gamepad_poll();
}
