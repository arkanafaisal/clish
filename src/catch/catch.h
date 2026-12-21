#ifndef CATCH_H
#define CATCH_H

#include "biome/biome.h"

#define RARITY_ROLL_SCALE 10000
#define RARITY_COUNT 6

#define CATCH_PER_BIOME 6
#define CATCH_COUNT (BIOME_COUNT * CATCH_PER_BIOME)

typedef enum {
    RARITY_COMMON = 0,
    RARITY_UNCOMMON,
    RARITY_RARE,
    RARITY_EPIC,
    RARITY_LEGENDARY,
    RARITY_MYTHIC
} Rarity;

typedef struct {
    int id;
    BiomeId biome_id;
    const char *name;
    Rarity rarity;
    int base_value;
} CatchDef;

extern const CatchDef CATCH_CATALOG[CATCH_COUNT];
extern const int RARITY_BASE_WEIGHT[RARITY_COUNT];
extern const char *RARITY_NAME[RARITY_COUNT];

void compute_rarity_weights(int luck_mult, int out_weights[RARITY_COUNT]);
Rarity roll_rarity(int luck_mult);
const CatchDef *catch_get_by_biome_rarity(BiomeId biome_id, Rarity rarity);
int catch_find_by_name(const char *name);

#endif