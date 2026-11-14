#ifndef __DRENCRYPTION_H
#define __DRENCRYPTION_H

#include <stdio.h>
#include "types.h"
#include "drally_structs_fixed.h"

void dREncryption_decodeCMF(__POINTER__ mem, size_t size);
void dREncryption_decodeSavedGame(saved_game_t * sg);
void dREncryption_encodeSavedGame(saved_game_t * sg);

#endif // __DRENCRYPTION_H
