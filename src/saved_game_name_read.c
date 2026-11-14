#include "drally.h"
#include "drencryption.h"
#include "drally_structs_fixed.h"
#include "drmemory.h"


void saved_game_name_read(char * name_buf, const char * filename){

	const int save_name_len = 0xf;
	FILE * 		file_handle;
	saved_game_t * 	saved_game;


	saved_game = (saved_game_t *)allocateMemory(sizeof(saved_game_t));
	memset(saved_game, 0, sizeof(saved_game_t));
	file_handle = strupr_fopen(filename, "rb");
	fread(saved_game, sizeof(saved_game_t), 1, file_handle);
	fclose(file_handle);
	
	dREncryption_decodeSavedGame(saved_game);

	for (int char_index = 0; char_index < save_name_len; char_index++) {
		name_buf[char_index] = saved_game->name[char_index];
	}

	dRMemory_free((__POINTER__)saved_game);
}
