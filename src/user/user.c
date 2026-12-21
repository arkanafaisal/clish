#include "user.h"

void user_init(UserState *user) {
    user->equipped_rod = ROD_BAMBOO;
    user->equipped_bait = BAIT_NONE;
    user->current_biome = BIOME_RIVER;

    for (int i = 0; i < ROD_COUNT; i++) {
        user->owned_rods[i] = 0;
    }
    user->owned_rods[ROD_BAMBOO] = 1;

    for (int i = 0; i < BAIT_COUNT; i++) {
        user->bait_stock[i] = 0;
    }

    user->coins = 0;
    user->total_catches = 0;

    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            user->inventory[c][s] = 0;
        }
    }
}

