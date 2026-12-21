#include "biome.h"
#include <string.h>

const BiomeDef BIOME_CATALOG[BIOME_COUNT] = {
    { BIOME_RIVER,      "river",      0    },
    { BIOME_LAKE,       "lake",       50   },
    { BIOME_CORAL,      "coral",      150  },
    { BIOME_SEA,        "sea",        350  },
    { BIOME_OCEAN,      "ocean",      700  },
    { BIOME_DEEP_SEA,   "deep sea",   1300 },
    { BIOME_FROZEN_SEA, "frozen sea", 2300 },
    { BIOME_LAVA_SEA,   "lava sea",   4000 },
    { BIOME_ABYSS_SEA,  "abyss sea",  7000 }
};

/* Returns the biome definition for the given ID, defaulting to river. */
const BiomeDef *biome_get(BiomeId biome_id) {
    if (biome_id < 0 || biome_id >= BIOME_COUNT) {
        return &BIOME_CATALOG[BIOME_RIVER];
    }
    return &BIOME_CATALOG[biome_id];
}

/* Finds a biome index by exact name, or -1 if not found. */
int biome_find_by_name(const char *name) {
    for (int i = 0; i < BIOME_COUNT; i++) {
        if (strcmp(BIOME_CATALOG[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Checks whether total catches meet a biome unlock threshold. */
int is_biome_unlocked(BiomeId biome_id, int total_catches) {
    if (biome_id < 0 || biome_id >= BIOME_COUNT) {
        return 0;
    }
    return total_catches >= BIOME_CATALOG[biome_id].unlock_catches;
}