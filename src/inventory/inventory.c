#include "inventory.h"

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

int inv_total_fish(const UserState *user) {
    int total = 0;
    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            total += user->inventory[c][s];
        }
    }
    return total;
}

int inv_total_pages(const UserState *user) {
    int entries = inv_count_entries(user);
    if (entries <= 0) {
        return 1;
    }
    return (entries + INV_PAGE_SIZE - 1) / INV_PAGE_SIZE;
}

