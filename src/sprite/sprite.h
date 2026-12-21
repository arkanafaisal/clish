#ifndef SPRITE_H
#define SPRITE_H

#include "rod/rod.h"
#include "bait/bait.h"
#include "biome/biome.h"

#define ROD_SPRITE_ROWS 7
#define BAIT_SPRITE_ROWS 3
#define BIOME_SPRITE_ROWS 10

extern const char *ROD_SPRITE[ROD_COUNT][ROD_SPRITE_ROWS];
extern const char *BAIT_SPRITE[BAIT_COUNT][BAIT_SPRITE_ROWS];
extern const char *BIOME_SPRITE[BIOME_COUNT][BIOME_SPRITE_ROWS];

#endif

