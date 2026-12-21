#include "command.h"
#include "save.h"
#include "calculate.h"
#include <stdio.h>
#include <string.h>

int find_id(const char *type, const char *arg) {
    if (strcmp(type, "rod") == 0) {
        return rod_find_by_name(arg);
    }
    if (strcmp(type, "bait") == 0) {
        return bait_find_by_name(arg);
    }
    if (strcmp(type, "biome") == 0) {
        return biome_find_by_name(arg);
    }
    if (strcmp(type, "catch") == 0) {
        return catch_find_by_name(arg);
    }
    return -1;
}

int command_sell(UserState *user, const char *target, const char *size_name, char *status_msg, int status_size) {
    unsigned int total_earned = 0;
    int total_sold = 0;

    if (strcmp(target, "all") == 0 && !size_name) {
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
        snprintf(status_msg, (size_t)status_size, "Sold %d fish for %u coins.", total_sold, total_earned);
        return 1;
    }

    int catch_id = find_id("catch", target);
    if (catch_id < 0) {
        snprintf(status_msg, (size_t)status_size, "Fish not found: %s", target);
        return 1;
    }

    if (size_name) {
        int size_id = size_find_by_name(size_name);
        if (size_id < 0) {
            snprintf(status_msg, (size_t)status_size, "Size not found: %s", size_name);
            return 1;
        }

        int qty = user->inventory[catch_id][size_id];
        if (qty == 0) {
            snprintf(status_msg, (size_t)status_size, "You don't have any %s %s.", SIZE_NAME[size_id], CATCH_CATALOG[catch_id].name);
            return 1;
        }

        int each = (int)(CATCH_CATALOG[catch_id].base_value * SIZE_PRICE_MULT[size_id]);
        total_earned = (unsigned int)(qty * each);
        user->inventory[catch_id][size_id] = 0;
        user->coins += total_earned;
        snprintf(status_msg, (size_t)status_size, "Sold %dx %s %s for %u coins.", qty, SIZE_NAME[size_id], CATCH_CATALOG[catch_id].name, total_earned);
        return 1;
    }

    for (int s = 0; s < SIZE_COUNT; s++) {
        int qty = user->inventory[catch_id][s];
        if (qty > 0) {
            int each = (int)(CATCH_CATALOG[catch_id].base_value * SIZE_PRICE_MULT[s]);
            total_earned += (unsigned int)(qty * each);
            total_sold += qty;
            user->inventory[catch_id][s] = 0;
        }
    }

    if (total_sold == 0) {
        snprintf(status_msg, (size_t)status_size, "You don't have any %s.", CATCH_CATALOG[catch_id].name);
        return 1;
    }

    user->coins += total_earned;
    snprintf(status_msg, (size_t)status_size, "Sold %dx %s for %u coins.", total_sold, CATCH_CATALOG[catch_id].name, total_earned);
    return 1;
}

int command_buy_rod(UserState *user, const char *name, char *status_msg, int status_size) {
    char full_name[64];
    snprintf(full_name, sizeof(full_name), "%s rod", name);
    int rod_id = find_id("rod", full_name);
    if (rod_id < 0) {
        snprintf(status_msg, (size_t)status_size, "Rod not found: %s", name);
        return 1;
    }

    const RodDef *rod = rod_get((RodId)rod_id);
    if (user->owned_rods[rod_id]) {
        snprintf(status_msg, (size_t)status_size, "You already own %s.", rod->name);
        return 1;
    }

    if (user->coins < (unsigned int)rod->price) {
        snprintf(status_msg, (size_t)status_size, "Not enough coins for %s (need %d).", rod->name, rod->price);
        return 1;
    }

    user->coins -= (unsigned int)rod->price;
    user->owned_rods[rod_id] = 1;
    snprintf(status_msg, (size_t)status_size, "Bought %s.", rod->name);
    return 1;
}

int command_buy_bait(UserState *user, const char *name, int qty, char *status_msg, int status_size) {
    int bait_id = find_id("bait", name);
    if (bait_id <= BAIT_NONE) {
        snprintf(status_msg, (size_t)status_size, "Bait not found: %s", name);
        return 1;
    }

    int remaining = MAX_BAIT_STOCK - user->bait_stock[bait_id];
    if (remaining <= 0) {
        snprintf(status_msg, (size_t)status_size, "%s is at max capacity (%d).", BAIT_CATALOG[bait_id].name, MAX_BAIT_STOCK);
        return 1;
    }

    int capped = 0;
    if (qty > remaining) {
        qty = remaining;
        capped = 1;
    }

    const BaitDef *bait = bait_get((BaitId)bait_id);
    unsigned int max_can_buy = user->coins / (unsigned int)bait->price;
    if ((unsigned int)qty > max_can_buy) {
        snprintf(status_msg, (size_t)status_size, "Not enough coins for %dx %s.", qty, bait->name);
        return 1;
    }

    unsigned int cost = (unsigned int)bait->price * (unsigned int)qty;
    user->coins -= cost;
    user->bait_stock[bait_id] += qty;

    if (capped) {
        snprintf(status_msg, (size_t)status_size, "Bought %dx %s for %u coins (max capacity %d, stock: %d).", qty, bait->name, cost, MAX_BAIT_STOCK, user->bait_stock[bait_id]);
    } else {
        snprintf(status_msg, (size_t)status_size, "Bought %dx %s for %u coins (stock: %d).", qty, bait->name, cost, user->bait_stock[bait_id]);
    }
    return 1;
}

int command_equip(UserState *user, const char *type, const char *name, char *status_msg, int status_size) {
    int id = -1;
    if (strcmp(type, "rod") == 0) {
        char full_name[64];
        snprintf(full_name, sizeof(full_name), "%s rod", name);
        id = find_id("rod", full_name);
    } else if (strcmp(type, "biome") == 0) {
        id = find_id("biome", name);
        if (id < 0) {
            char full_name[64];
            snprintf(full_name, sizeof(full_name), "%s sea", name);
            id = find_id("biome", full_name);
        }
    } else {
        id = find_id(type, name);
    }

    if (id < 0) {
        snprintf(status_msg, (size_t)status_size, "%s not found: %s", type, name);
        return 1;
    }

    if (strcmp(type, "rod") == 0) {
        const RodDef *rod = rod_get((RodId)id);
        if (!user->owned_rods[id]) {
            snprintf(status_msg, (size_t)status_size, "You don't own %s.", rod->name);
            return 1;
        }
        user->equipped_rod = (RodId)id;
        snprintf(status_msg, (size_t)status_size, "Equipped %s.", rod->name);
        return 1;
    }

    if (strcmp(type, "bait") == 0) {
        const BaitDef *bait = bait_get((BaitId)id);
        if (id != BAIT_NONE && user->bait_stock[id] <= 0) {
            snprintf(status_msg, (size_t)status_size, "No stock for %s.", bait->name);
            return 1;
        }
        user->equipped_bait = (BaitId)id;
        snprintf(status_msg, (size_t)status_size, "Equipped %s.", bait->name);
        return 1;
    }

    if (strcmp(type, "biome") == 0) {
        const BiomeDef *biome = biome_get((BiomeId)id);
        if (!is_biome_unlocked((BiomeId)id, user->total_catches)) {
            snprintf(status_msg, (size_t)status_size, "%s is locked (need %d catches).", biome->name, biome->unlock_catches);
            return 1;
        }
        user->current_biome = (BiomeId)id;
        snprintf(status_msg, (size_t)status_size, "Moved to %s.", biome->name);
        return 1;
    }

    snprintf(status_msg, (size_t)status_size, "Unknown command.");
    return 1;
}

int command_handle(UserState *user, ModalType *modal, int *biome_page, int *inv_page, unsigned int *last_time_ms, unsigned int now_ms, CatchLog *log, const char *input, char *status_msg, int status_size) {
    status_msg[0] = '\0';

    char cmd[32] = {0};
    char type[32] = {0};
    char name[64] = {0};
    int qty = 0;

    int parsed = sscanf(input, "%31s %31s %63s %d", cmd, type, name, &qty);
    if (parsed <= 0) {
        return 1;
    }

    if ((strcmp(cmd, "q") == 0 || strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0) && parsed == 1) {
        return 0;
    }

    if ((strcmp(cmd, "fish") == 0 || strcmp(cmd, "catch") == 0) && parsed == 1) {
        int caught = calculate_catches(user, last_time_ms, now_ms, log);
        if (caught == 0) {
            const RodDef *rod = rod_get(user->equipped_rod);
            unsigned int elapsed_ms = (now_ms > *last_time_ms) ? (now_ms - *last_time_ms) : 0;
            int wait_sec = ((int)rod->delay_ms - (int)elapsed_ms + 999) / 1000;
            if (wait_sec < 1) {
                wait_sec = 1;
            }
            snprintf(status_msg, (size_t)status_size, "Wait %ds before catching again.", wait_sec);
        } else {
            snprintf(status_msg, (size_t)status_size, "Caught %d fish!", caught);
        }
        return 1;
    }

    if (strcmp(cmd, "help") == 0 && parsed == 1) {
        *modal = MODAL_HELP;
        return 1;
    }

    if (strcmp(cmd, "store") == 0) {
        if (parsed == 2 && strcmp(type, "rod") == 0) {
            *modal = MODAL_STORE_ROD;
            return 1;
        }
        if (parsed == 2 && strcmp(type, "bait") == 0) {
            *modal = MODAL_STORE_BAIT;
            return 1;
        }
        if (parsed == 2 && strcmp(type, "biome") == 0) {
            *modal = MODAL_STORE_BIOME;
            *biome_page = (int)user->current_biome;
            return 1;
        }
        snprintf(status_msg, (size_t)status_size, "Usage: store rod | store bait | store biome");
        return 1;
    }

    if ((strcmp(cmd, "inventory") == 0 || strcmp(cmd, "inv") == 0) && parsed == 1) {
        *modal = MODAL_INVENTORY;
        *inv_page = 0;
        return 1;
    }

    if (strcmp(cmd, "next") == 0 && parsed == 1) {
        if (*modal == MODAL_STORE_BIOME) {
            *biome_page = (*biome_page + 1) % BIOME_COUNT;
            return 1;
        }
        if (*modal == MODAL_INVENTORY) {
            int total_entries = inv_count_entries(user);
            int total_pages = (total_entries > 0) ? ((total_entries + 19) / 20) : 1;
            *inv_page = (*inv_page + 1) % total_pages;
            return 1;
        }
        snprintf(status_msg, (size_t)status_size, "Open a store or inventory first.");
        return 1;
    }

    if (strcmp(cmd, "prev") == 0 && parsed == 1) {
        if (*modal == MODAL_STORE_BIOME) {
            *biome_page = (*biome_page + BIOME_COUNT - 1) % BIOME_COUNT;
            return 1;
        }
        if (*modal == MODAL_INVENTORY) {
            int total_entries = inv_count_entries(user);
            int total_pages = (total_entries > 0) ? ((total_entries + 19) / 20) : 1;
            *inv_page = (*inv_page + total_pages - 1) % total_pages;
            return 1;
        }
        snprintf(status_msg, (size_t)status_size, "Open a store or inventory first.");
        return 1;
    }

    if (strcmp(cmd, "close") == 0 && parsed == 1) {
        *modal = MODAL_NONE;
        return 1;
    }

    if (strcmp(cmd, "save") == 0 && parsed == 1) {
        if (save_user(user)) {
            snprintf(status_msg, (size_t)status_size, "Game saved.");
        } else {
            snprintf(status_msg, (size_t)status_size, "Failed to save.");
        }
        return 1;
    }

    if (strcmp(cmd, "sell") == 0) {
        if (parsed == 2) {
            return command_sell(user, type, NULL, status_msg, status_size);
        }
        if (parsed == 3 && strcmp(type, "all") != 0) {
            return command_sell(user, type, name, status_msg, status_size);
        }
        snprintf(status_msg, (size_t)status_size, "Usage: sell all | sell <fish> | sell <fish> <size>");
        return 1;
    }

    if (strcmp(cmd, "buy") == 0) {
        if (parsed == 3 && strcmp(type, "rod") == 0) {
            return command_buy_rod(user, name, status_msg, status_size);
        }
        if (parsed == 4 && strcmp(type, "bait") == 0 && qty > 0) {
            return command_buy_bait(user, name, qty, status_msg, status_size);
        }
        snprintf(status_msg, (size_t)status_size, "Usage: buy rod <name> | buy bait <name> <qty>");
        return 1;
    }

    if (strcmp(cmd, "equip") == 0 || strcmp(cmd, "use") == 0) {
        if (parsed == 3) {
            return command_equip(user, type, name, status_msg, status_size);
        }
        snprintf(status_msg, (size_t)status_size, "Usage: equip rod <name> | equip bait <name> | equip biome <name>");
        return 1;
    }

    snprintf(status_msg, (size_t)status_size, "Unknown command.");
    return 1;
}
