#include "save.h"
#include <stdio.h>
#include <string.h>

/* Writes the current user state to the save file; returns 1 on success. */
int save_user(const UserState *user) {
    FILE *fp = fopen(SAVE_PATH, "w");
    if (!fp) {
        return 0;
    }

    fprintf(fp, "COINS\n%u\n\n", user->coins);

    fprintf(fp, "rod owned\n");
    for (int i = 0; i < ROD_COUNT; i++) {
        fprintf(fp, "%d%s", user->owned_rods[i], (i == ROD_COUNT - 1) ? "\n\n" : ", ");
    }

    fprintf(fp, "rod equipped\n%d\n\n", (int)user->equipped_rod);

    fprintf(fp, "bait stock\n");
    for (int i = 0; i < BAIT_COUNT; i++) {
        fprintf(fp, "%d%s", user->bait_stock[i], (i == BAIT_COUNT - 1) ? "\n\n" : ", ");
    }

    fprintf(fp, "bait equipped\n%d\n\n", (int)user->equipped_bait);

    fprintf(fp, "biome current\n%d\n\n", (int)user->current_biome);

    fprintf(fp, "total catches\n%d\n\n", user->total_catches);

    fprintf(fp, "inventory\n");
    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            fprintf(fp, "%d%s", user->inventory[c][s], (s == SIZE_COUNT - 1) ? "\n" : ", ");
        }
    }

    fclose(fp);
    return 1;
}

/* Loads user state from the save file, resetting only corrupt sections to default. */
int load_user(UserState *user) {
    FILE *fp = fopen(SAVE_PATH, "r");
    if (!fp) {
        user_init(user);
        save_user(user);
        return 0;
    }

    user_init(user);

    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "COINS") == 0) {
            char buf[32];
            unsigned int val = 0;
            if (fscanf(fp, "%31s", buf) == 1 && buf[0] != '-' && sscanf(buf, "%u", &val) == 1) {
                user->coins = val;
            } else {
                user->coins = 0;
            }
        } else if (strcmp(line, "rod owned") == 0) {
            int bad = 0;
            for (int i = 0; i < ROD_COUNT; i++) {
                if (fscanf(fp, (i == ROD_COUNT - 1) ? "%d" : "%d,", &user->owned_rods[i]) != 1 ||
                    (user->owned_rods[i] != 0 && user->owned_rods[i] != 1)) {
                    bad = 1;
                }
            }
            if (bad) {
                for (int i = 0; i < ROD_COUNT; i++) {
                    user->owned_rods[i] = 0;
                }
                user->owned_rods[ROD_BAMBOO] = 1;
            }
        } else if (strcmp(line, "rod equipped") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1 && val >= 0 && val < ROD_COUNT) {
                user->equipped_rod = (RodId)val;
            } else {
                user->equipped_rod = ROD_BAMBOO;
            }
        } else if (strcmp(line, "bait stock") == 0) {
            int bad = 0;
            for (int i = 0; i < BAIT_COUNT; i++) {
                if (fscanf(fp, (i == BAIT_COUNT - 1) ? "%d" : "%d,", &user->bait_stock[i]) != 1 ||
                    user->bait_stock[i] < 0 || user->bait_stock[i] > MAX_BAIT_STOCK) {
                    bad = 1;
                }
            }
            if (bad) {
                for (int i = 0; i < BAIT_COUNT; i++) {
                    user->bait_stock[i] = 0;
                }
            }
        } else if (strcmp(line, "bait equipped") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1 && val >= 0 && val < BAIT_COUNT) {
                user->equipped_bait = (BaitId)val;
            } else {
                user->equipped_bait = BAIT_NONE;
            }
        } else if (strcmp(line, "biome current") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1 && val >= 0 && val < BIOME_COUNT) {
                user->current_biome = (BiomeId)val;
            } else {
                user->current_biome = BIOME_RIVER;
            }
        } else if (strcmp(line, "total catches") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1 && val >= 0) {
                user->total_catches = val;
            } else {
                user->total_catches = 0;
            }
        } else if (strcmp(line, "inventory") == 0) {
            int bad = 0;
            for (int c = 0; c < CATCH_COUNT; c++) {
                for (int s = 0; s < SIZE_COUNT; s++) {
                    if (fscanf(fp, (s == SIZE_COUNT - 1) ? "%d" : "%d,", &user->inventory[c][s]) != 1 ||
                        user->inventory[c][s] < 0) {
                        bad = 1;
                    }
                }
            }
            if (bad) {
                for (int c = 0; c < CATCH_COUNT; c++) {
                    for (int s = 0; s < SIZE_COUNT; s++) {
                        user->inventory[c][s] = 0;
                    }
                }
            }
        }
    }

    fclose(fp);
    return 1;
}
