#ifndef USER_H
#define USER_H

#include "rod.h"
#include "bait.h"
#include "biome.h"
#include "catch.h"

typedef struct {
    RodId equipped_rod;
    BaitId equipped_bait;
    BiomeId current_biome;
    int owned_rods[ROD_COUNT];
    int bait_stock[BAIT_COUNT];
    unsigned int coins;
    int total_catches;
    int inventory[CATCH_COUNT][SIZE_COUNT];
} UserState;

void user_init(UserState *user);

#endif

