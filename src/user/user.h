#ifndef USER_H
#define USER_H

#include "rod/rod.h"
#include "bait/bait.h"
#include "biome/biome.h"
#include "catch/catch.h"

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
int user_buy_rod(UserState *user, int rod_id);
int user_buy_bait(UserState *user, int bait_id, int *qty_io, unsigned int *cost_out, int *capped_out);
int user_equip_rod(UserState *user, int rod_id);
int user_equip_bait(UserState *user, int bait_id);
int user_equip_biome(UserState *user, int biome_id);

#endif
