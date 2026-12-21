#include "save.h"
#include <stdio.h>
#include <string.h>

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
            fscanf(fp, "%u", &user->coins);
        } else if (strcmp(line, "rod owned") == 0) {
            for (int i = 0; i < ROD_COUNT; i++) {
                fscanf(fp, (i == ROD_COUNT - 1) ? "%d" : "%d,", &user->owned_rods[i]);
            }
        } else if (strcmp(line, "rod equipped") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1) {
                user->equipped_rod = (RodId)val;
            }
        } else if (strcmp(line, "bait stock") == 0) {
            for (int i = 0; i < BAIT_COUNT; i++) {
                fscanf(fp, (i == BAIT_COUNT - 1) ? "%d" : "%d,", &user->bait_stock[i]);
            }
        } else if (strcmp(line, "bait equipped") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1) {
                user->equipped_bait = (BaitId)val;
            }
        } else if (strcmp(line, "biome current") == 0) {
            int val = 0;
            if (fscanf(fp, "%d", &val) == 1) {
                user->current_biome = (BiomeId)val;
            }
        } else if (strcmp(line, "total catches") == 0) {
            fscanf(fp, "%d", &user->total_catches);
        } else if (strcmp(line, "inventory") == 0) {
            for (int c = 0; c < CATCH_COUNT; c++) {
                for (int s = 0; s < SIZE_COUNT; s++) {
                    fscanf(fp, (s == SIZE_COUNT - 1) ? "%d" : "%d,", &user->inventory[c][s]);
                }
            }
        }
    }

    fclose(fp);
    return 1;
}
