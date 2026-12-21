#include "inventory.h"

/* Counts distinct fish-size slots currently held in inventory. */
int inv_count_entries(const UserState *user) {
    int count = 0;
    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            if (user->inventory[c][s] > 0) {
                count++;
            }
        }
    }
    return count;
}

/* Returns the total number of fish currently stored in inventory. */
int inv_total_fish(const UserState *user) {
    int total = 0;
    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            total += user->inventory[c][s];
        }
    }
    return total;
}

/* Calculates total pagination pages for the inventory modal (minimum 1). */
int inv_total_pages(const UserState *user) {
    int entries = inv_count_entries(user);
    if (entries <= 0) {
        return 1;
    }
    return (entries + INV_PAGE_SIZE - 1) / INV_PAGE_SIZE;
}

/* Sells all fish in inventory, adds coins, and outputs sold count. */
unsigned int inv_sell_all(UserState *user, int *sold_out) {
    unsigned int total_earned = 0;
    int total_sold = 0;

    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            int qty = user->inventory[c][s];
            if (qty > 0) {
                int each = (int)(CATCH_CATALOG[c].base_value * SIZE_PRICE_MULT[s]);
                total_earned += (unsigned int)(qty * each);
                total_sold += qty;
                user->inventory[c][s] = 0;
            }
        }
    }

    user->coins += total_earned;
    *sold_out = total_sold;
    return total_earned;
}

/* Sells all sizes of one fish type, adds coins, and outputs sold count. */
unsigned int inv_sell_fish(UserState *user, int catch_id, int *sold_out) {
    unsigned int total_earned = 0;
    int total_sold = 0;

    for (int s = 0; s < SIZE_COUNT; s++) {
        int qty = user->inventory[catch_id][s];
        if (qty > 0) {
            int each = (int)(CATCH_CATALOG[catch_id].base_value * SIZE_PRICE_MULT[s]);
            total_earned += (unsigned int)(qty * each);
            total_sold += qty;
            user->inventory[catch_id][s] = 0;
        }
    }

    user->coins += total_earned;
    *sold_out = total_sold;
    return total_earned;
}

/* Sells one exact fish and size slot, adds coins, and outputs sold count. */
unsigned int inv_sell_fish_size(UserState *user, int catch_id, int size_id, int *sold_out) {
    int qty = user->inventory[catch_id][size_id];
    if (qty <= 0) {
        *sold_out = 0;
        return 0;
    }

    int each = (int)(CATCH_CATALOG[catch_id].base_value * SIZE_PRICE_MULT[size_id]);
    unsigned int earned = (unsigned int)(qty * each);
    user->inventory[catch_id][size_id] = 0;
    user->coins += earned;
    *sold_out = qty;
    return earned;
}
