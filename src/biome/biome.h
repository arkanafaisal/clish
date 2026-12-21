#ifndef BIOME_H
#define BIOME_H

#define BIOME_COUNT 9

typedef enum {
    BIOME_RIVER = 0,
    BIOME_LAKE,
    BIOME_CORAL,
    BIOME_SEA,
    BIOME_OCEAN,
    BIOME_DEEP_SEA,
    BIOME_FROZEN_SEA,
    BIOME_LAVA_SEA,
    BIOME_ABYSS_SEA
} BiomeId;


typedef struct {
    BiomeId id;
    const char *name;
    int unlock_catches;
} BiomeDef;

extern const BiomeDef BIOME_CATALOG[BIOME_COUNT];

const BiomeDef *biome_get(BiomeId biome_id);
int biome_find_by_name(const char *name);
int is_biome_unlocked(BiomeId biome_id, int total_catches);
BiomeId get_highest_unlocked_biome(int total_catches);

#endif