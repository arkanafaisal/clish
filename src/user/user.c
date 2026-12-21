#include "user.h"

/* Resets user state to default starting values with bamboo rod owned. */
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

/* Buys a rod; returns 1 on success, 0 if owned, -1 if insufficient coins. */
int user_buy_rod(UserState *user, int rod_id) {
    const RodDef *rod = rod_get((RodId)rod_id);
    if (user->owned_rods[rod_id]) {
        return 0;
    }
    if (user->coins < (unsigned int)rod->price) {
        return -1;
    }
    user->coins -= (unsigned int)rod->price;
    user->owned_rods[rod_id] = 1;
    return 1;
}

/* Buys bait capped to max stock; returns 1 on success, 0 if full, -1 if short on coins. */
int user_buy_bait(UserState *user, int bait_id, int *qty_io, unsigned int *cost_out, int *capped_out) {
    int remaining = MAX_BAIT_STOCK - user->bait_stock[bait_id];
    if (remaining <= 0) {
        return 0;
    }

    int qty = *qty_io;
    int capped = 0;
    if (qty > remaining) {
        qty = remaining;
        capped = 1;
    }

    const BaitDef *bait = bait_get((BaitId)bait_id);
    unsigned int max_can_buy = user->coins / (unsigned int)bait->price;
    if ((unsigned int)qty > max_can_buy) {
        *qty_io = qty;
        return -1;
    }

    unsigned int cost = (unsigned int)bait->price * (unsigned int)qty;
    user->coins -= cost;
    user->bait_stock[bait_id] += qty;
    *qty_io = qty;
    *cost_out = cost;
    *capped_out = capped;
    return 1;
}

/* Equips an owned rod; returns 1 on success, 0 if not owned. */
int user_equip_rod(UserState *user, int rod_id) {
    if (!user->owned_rods[rod_id]) {
        return 0;
    }
    user->equipped_rod = (RodId)rod_id;
    return 1;
}

/* Equips bait with stock (or none); returns 1 on success, 0 if out of stock. */
int user_equip_bait(UserState *user, int bait_id) {
    if (bait_id != BAIT_NONE && user->bait_stock[bait_id] <= 0) {
        return 0;
    }
    user->equipped_bait = (BaitId)bait_id;
    return 1;
}

/* Switches to an unlocked biome; returns 1 on success, 0 if locked. */
int user_equip_biome(UserState *user, int biome_id) {
    if (!is_biome_unlocked((BiomeId)biome_id, user->total_catches)) {
        return 0;
    }
    user->current_biome = (BiomeId)biome_id;
    return 1;
}
