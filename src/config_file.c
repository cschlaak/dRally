#include "drally.h"
#include "watcom106.h"
#include "drally_keyboard.h"
#include "drally_structs_free.h"
#include "drally_structs_fixed.h"
#include "drmemory.h"

#define CUSTOM_COM_PORT     4

enum e_difficulty {
    SPEED_MAKES_ME_DIZZY,
    I_LIVE_TO_RIDE,
    PETROL_IN_MY_VEINS
};

static void CONFIG_DEFAULT(void);

#define CONFIG_FILE_NAME "dr.cfg"


static __BYTE__ ROL_BYTE(__BYTE__ b, int shift_bits){

    return (b<<shift_bits)|(b>>(8-shift_bits));
}

static __BYTE__ ROR_BYTE(__BYTE__ b, int shift_bits){

    return (b>>shift_bits)|(b<<(8-shift_bits));
}

static void CONFIG_DECODE(config_t * p){

	__UNSIGNED__    n, size;
    __BYTE__        key;

    size = sizeof(p->raw);
    key = p->key;
	n = -1;
	while(++n < size){

		p->raw[n] = key+ROL_BYTE(p->raw[n], n%5);
		key += 0xf4;
	}
}

static void CONFIG_ENCODE(config_t * p){

    __UNSIGNED__    n, size;
    __BYTE__        key;

    size = sizeof(p->raw);
    key = p->key = rand_watcom106();
    n = -1;
    while(++n < size){

        p->raw[n] = ROR_BYTE(p->raw[n]-key, n%5);
        key += 0xf4;
    }
}

static int strisprint(const char* s, size_t len){

    for (size_t i = 0; i < len; i++)
    {
        if (!isprint((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

static int CONFIG_IS_ENCODED(config_t* p){

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 18; j++)
        {
            record_t* rec = &p->track_records[i][j];
            if (!strisprint(rec->name, strlen(rec->name)))
                return 1;
        }
    }

    for (int i = 0; i < 10; i++)
    {
        hof_entry_t* hof = &p->hall_of_fame[i];
        if (!strisprint(hof->name, strlen(hof->name)))
            return 1;
    }
    return 0;
}

static const __BYTE__ CONFIG_INIT[7] = { 0,0,0,0,0,0,0 };
static int CONFIG_ENCODED = 0;

void CONFIG_READ(void){

    FILE *	    fd;
	__DWORD__ 	    file_size;
    config_t *  cfg;

    file_size = GET_FILE_SIZE(CONFIG_FILE_NAME);

    if(file_size == 0){
    
        fd = strupr_fopen(CONFIG_FILE_NAME, "wb");
        file_size = (__DWORD__)fwrite(CONFIG_INIT, 1, sizeof(CONFIG_INIT), fd);
        fclose(fd);
    }

    fd = strupr_fopen(CONFIG_FILE_NAME, "rb");

    if(file_size == sizeof(CONFIG_INIT)){

        fread(&CONFIG_SOUND_TYPE, sizeof(__BYTE__), 1, fd);
        fread(&CONFIG_SOUND_IRQ, sizeof(__BYTE__), 1, fd);
        fread(&CONFIG_SOUND_DMA, sizeof(__BYTE__), 1, fd);
        fread(&CONFIG_SOUND_ADDR, sizeof(__DWORD__), 1, fd);
        CONFIG_SOUND_ADDR = SDL_Swap32LE(CONFIG_SOUND_ADDR);
        fclose(fd);
        CONFIG_DEFAULT();
    }
    else {

        cfg = (config_t *)dRMemory_alloc(sizeof(config_t));
        fread(cfg, 1, sizeof(config_t), fd);
        fclose(fd);

        CONFIG_SOUND_TYPE = cfg->soundtype;
        CONFIG_SOUND_IRQ = cfg->soundirq;
        CONFIG_SOUND_DMA = cfg->sounddma;
        CONFIG_SOUND_ADDR = SDL_Swap32LE(cfg->soundaddr);

        CONFIG_ENCODED = CONFIG_IS_ENCODED(cfg);
        if (CONFIG_ENCODED) {
            CONFIG_DECODE(cfg);
        }
        
        msx_volume = SDL_Swap32LE(cfg->msx_volume);
        sfx_volume = SDL_Swap32LE(cfg->sfx_volume);
        difficulty = SDL_Swap32LE(cfg->difficulty);
        memcpy(race_records, cfg->track_records, sizeof(cfg->track_records));
        for (int i = 0; i < 6; i++)
        {
            for (int j = 0; j < 18; j++)
            {
                record_t* rec = &race_records[i][j];
                rec->min = SDL_Swap32LE(rec->min);
                rec->sec = SDL_Swap32LE(rec->sec);
                rec->sec100 = SDL_Swap32LE(rec->sec100);
            }
        }
        memcpy(hall_of_fame, cfg->hall_of_fame, sizeof(cfg->hall_of_fame));
        for (int i = 0; i < 10; i++)
        {
            hof_entry_t* hof = &hall_of_fame[i];
            hof->races = SDL_Swap32LE(hof->races);
            hof->difficulty = SDL_Swap32LE(hof->difficulty);
        }
        kb_control.accelerate = SDL_Swap32LE(cfg->kb_accelerate);
        kb_control.brake = SDL_Swap32LE(cfg->kb_brake);
        kb_control.steer_left = SDL_Swap32LE(cfg->kb_steer_left);
        kb_control.steer_right = SDL_Swap32LE(cfg->kb_steer_right);
        kb_control.turbo_boost = SDL_Swap32LE(cfg->kb_turbo_boost);
        kb_control.machine_gun = SDL_Swap32LE(cfg->kb_machine_gun);
        kb_control.drop_mine = SDL_Swap32LE(cfg->kb_drop_mine);
        kb_control.horn = SDL_Swap32LE(cfg->kb_horn);
        config_start_count = SDL_Swap32LE(cfg->counter);

        dRMemory_free((__POINTER__)cfg);
    }
}

void CONFIG_WRITE(void){

    FILE *      fd;
    config_t *  cfg;

    cfg = (config_t *)dRMemory_alloc(sizeof(config_t));

    fd = strupr_fopen(CONFIG_FILE_NAME, "rb");
    fread(&cfg->soundtype, sizeof(__BYTE__), 1, fd);
    fread(&cfg->soundirq, sizeof(__BYTE__), 1, fd);
    fread(&cfg->sounddma, sizeof(__BYTE__), 1, fd);
    fread(&cfg->soundaddr, sizeof(__DWORD__), 1, fd);
    fclose(fd);

    cfg->msx_volume = SDL_Swap32LE(msx_volume);
    cfg->sfx_volume = SDL_Swap32LE(sfx_volume);
    cfg->com_port_option = 0;		// (no serial/modem play any more: the original defaults, COM1)
    cfg->difficulty = SDL_Swap32LE(difficulty);
    cfg->gamepad = 0;		// (no gamepad: the DOS game-port joystick was never ported)
    memset(cfg->modem_dial_number, 0, sizeof(cfg->modem_dial_number));
    memset(cfg->modem_init_string, 0, sizeof(cfg->modem_init_string));
    strcpy(cfg->modem_init_string, "atz");
    cfg->modem_dialing = SDL_Swap32LE(1);		// tone
    cfg->com_port_standard = 0;
    cfg->com_port_addr = SDL_Swap32LE(0x3f8);
    cfg->com_port_irq = SDL_Swap32LE(4);
    memcpy(cfg->track_records, race_records, sizeof(cfg->track_records));
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 18; j++)
        {
            record_t* rec = &cfg->track_records[i][j];
            rec->min = SDL_Swap32LE(rec->min);
            rec->sec = SDL_Swap32LE(rec->sec);
            rec->sec100 = SDL_Swap32LE(rec->sec100);
        }
    }
    memcpy(cfg->hall_of_fame, hall_of_fame, sizeof(cfg->hall_of_fame));
    for (int i = 0; i < 10; i++)
    {
        hof_entry_t* hof = &cfg->hall_of_fame[i];
        hof->races = SDL_Swap32LE(hof->races);
        hof->difficulty = SDL_Swap32LE(hof->difficulty);
    }
    cfg->kb_accelerate = SDL_Swap32LE(kb_control.accelerate);
    cfg->kb_brake = SDL_Swap32LE(kb_control.brake);
    cfg->kb_steer_left = SDL_Swap32LE(kb_control.steer_left);
    cfg->kb_steer_right = SDL_Swap32LE(kb_control.steer_right);
    cfg->kb_turbo_boost = SDL_Swap32LE(kb_control.turbo_boost);
    cfg->kb_machine_gun = SDL_Swap32LE(kb_control.machine_gun);
    cfg->kb_drop_mine = SDL_Swap32LE(kb_control.drop_mine);
    cfg->kb_horn = SDL_Swap32LE(kb_control.horn);
    cfg->gp_accelerate = SDL_Swap32LE(5);	// the original defaults: axis 1/2 = left/right, 4 = down, buttons 5..8
    cfg->gp_brake = SDL_Swap32LE(4);
    cfg->gp_steer_left = SDL_Swap32LE(1);
    cfg->gp_steer_right = SDL_Swap32LE(2);
    cfg->gp_turbo_boost = SDL_Swap32LE(6);
    cfg->gp_machine_gun = SDL_Swap32LE(7);
    cfg->gp_drop_mine = SDL_Swap32LE(8);
    cfg->counter = SDL_Swap32LE(config_start_count);

    if (CONFIG_ENCODED) {
        CONFIG_ENCODE(cfg);
    }

    fd = strupr_fopen(CONFIG_FILE_NAME, "wb");
    fwrite(cfg, sizeof(config_t), 1, fd);
    fclose(fd);

    dRMemory_free((__POINTER__)cfg);
}

static const __BYTE__ default_records[18][6][2] = {
/*
** TRACK         ** VAGABO  DERVIS  SENTIN  SHRIEK  WRAITH  DELIVE **
** **************** ******  ******  ******  ******  ******  ****** **
** SUBURBIA      */ 15,55,  14,49,  14,13,  13,89,  13,22,  11,36, /*
** DOWNTOWN      */ 18,16,  17, 8,  16,23,  15,52,  14,51,  13,36, /*
** UTOPIA        */ 27,89,  25,85,  24,58,  24, 2,  22,15,  20,38, /*
** ROCK ZONE     */ 12,83,  12,21,  11,95,  11,88,  11, 2,  10,42, /*
** SNAKE ALLEY   */ 26,79,  26,42,  37,55,  24,82,  21,80,  19,91, /*
** OASIS         */ 13,42,  12,81,  12, 1,  11,66,  10,96,   9,66, /*
** VELODROME     */ 15,90,  14,89,  14, 0,  13,12,  12, 5,  10,86, /*
** HOLOCAUST     */ 27,80,  26,96,  24,50,  22,78,  21,30,  19,58, /*
** BOGOTA        */ 17,57,  16,72,  15,62,  14,15,  13,85,  13, 1, /*
** WEST END      */ 15,42,  14,63,  14, 1,  13,76,  13,14,  11,48, /*
** NEWARK        */ 18, 0,  16,98,  16,11,  15,62,  14,52,  13,31, /*
** COMPLEX       */ 27,49,  25,63,  24,22,  23,76,  21,91,  20,25, /*
** HELL MOUNTAIN */ 12,68,  12,11,  11,98,  11,71,  11,14,  10,31, /*
** DESERT RUN    */ 26,82,  26,37,  25,61,  24,96,  21,91,  19,69, /*
** PALM SIDE     */ 13,36,  12,62,  12,24,  11,71,  11, 8,   9,81, /*
** EIDOLON       */ 16, 8,  14,67,  14,24,  13, 1,  11,85,  10,78, /*
** TOXIC DUMP    */ 27,98,  26,82,  24,62,  22,57,  21,33,  19,47, /*
** BORNEO        */ 17,42,  16,86,  15,45,  13,98,  13,79,  12,94  /*
** **************** ******  ******  ******  ******  ******  ****** **
*/
};

static const char hof_default_names[10][12] = {

    "SAM SPEED ", "JANE HONDA", "DUKE NUKEM", "NASTY NICK", "MOTOR MARY",
    "MAD MAC   ", "MATT MILER", "CLINT WEST", "LEE VICE  ", "DARK RYDER"
};

static void CONFIG_DEFAULT(void){

    __DWORD__       track, car, n;

    sfx_volume = 0xc000;
    msx_volume = 0x8000;
    difficulty = I_LIVE_TO_RIDE;
    config_start_count = 0;

    car = -1;
    while(++car < 6){

        track = -1;
        while(++track < 0x12){

            strcpy(race_records[car][track].name, "Remedy");
            race_records[car][track].min = 0;
            race_records[car][track].sec = default_records[track][car][0];
            race_records[car][track].sec100 = default_records[track][car][1];
        }
    }

    kb_control.turbo_boost = DR_SCAN_LSHIFT;
    kb_control.horn = DR_SCAN_SPACE;
    kb_control.steer_left = DR_SCAN_LEFT;
    kb_control.steer_right = DR_SCAN_RIGHT;
    kb_control.brake = DR_SCAN_Z;
    kb_control.drop_mine = DR_SCAN_LALT;
    kb_control.accelerate = DR_SCAN_A;
    kb_control.machine_gun = DR_SCAN_LCTRL;

    n = -1;
    while(++n < 10){

        strcpy(hall_of_fame[n].name, hof_default_names[n]);
        hall_of_fame[n].races = n*0x10+0x32;
        hall_of_fame[n].difficulty = I_LIVE_TO_RIDE;
    }

    CONFIG_WRITE();
}
