#include "catch.h"
#include <stdlib.h>
#include <string.h>

const CatchDef CATCH_CATALOG[CATCH_COUNT] = {
    /* 0: River */
    { 0, BIOME_RIVER, "Carp",         RARITY_COMMON,      12 },
    { 1, BIOME_RIVER, "Crab",         RARITY_UNCOMMON,    26 },
    { 2, BIOME_RIVER, "Catfish",      RARITY_RARE,        55 },
    { 3, BIOME_RIVER, "Eel",          RARITY_EPIC,        115 },
    { 4, BIOME_RIVER, "Tench",        RARITY_LEGENDARY,   240 },
    { 5, BIOME_RIVER, "Koi",          RARITY_MYTHIC,      500 },

    /* 1: Lake */
    { 6, BIOME_LAKE, "Perch",         RARITY_COMMON,      18 },
    { 7, BIOME_LAKE, "Shrimp",        RARITY_UNCOMMON,    38 },
    { 8, BIOME_LAKE, "Trout",         RARITY_RARE,        78 },
    { 9, BIOME_LAKE, "Bass",          RARITY_EPIC,        160 },
    {10, BIOME_LAKE, "Pike",          RARITY_LEGENDARY,   330 },
    {11, BIOME_LAKE, "Walleye",       RARITY_MYTHIC,      680 },

    /* 2: Coral */
    {12, BIOME_CORAL, "Clownfish",    RARITY_COMMON,      26 },
    {13, BIOME_CORAL, "Starfish",     RARITY_UNCOMMON,    54 },
    {14, BIOME_CORAL, "Octopus",      RARITY_RARE,        110 },
    {15, BIOME_CORAL, "Turtle",       RARITY_EPIC,        225 },
    {16, BIOME_CORAL, "Lionfish",     RARITY_LEGENDARY,   460 },
    {17, BIOME_CORAL, "Pufferfish",   RARITY_MYTHIC,      940 },

    /* 3: Sea */
    {18, BIOME_SEA, "Tuna",           RARITY_COMMON,      38 },
    {19, BIOME_SEA, "Squid",          RARITY_UNCOMMON,    78 },
    {20, BIOME_SEA, "Lobster",        RARITY_RARE,        158 },
    {21, BIOME_SEA, "MantaRay",       RARITY_EPIC,        320 },
    {22, BIOME_SEA, "Barracuda",      RARITY_LEGENDARY,   650 },
    {23, BIOME_SEA, "Marlin",         RARITY_MYTHIC,      1320 },

    /* 4: Ocean */
    {24, BIOME_OCEAN, "Sardine",      RARITY_COMMON,      54 },
    {25, BIOME_OCEAN, "Dolphin",      RARITY_UNCOMMON,    110 },
    {26, BIOME_OCEAN, "Swordfish",    RARITY_RARE,        225 },
    {27, BIOME_OCEAN, "Orca",         RARITY_EPIC,        455 },
    {28, BIOME_OCEAN, "Whale",        RARITY_LEGENDARY,   920 },
    {29, BIOME_OCEAN, "Moonfish",     RARITY_MYTHIC,      1850 },

    /* 5: Deep Sea */
    {30, BIOME_DEEP_SEA, "Jellyfish",    RARITY_COMMON,      76 },
    {31, BIOME_DEEP_SEA, "Angler",       RARITY_UNCOMMON,    155 },
    {32, BIOME_DEEP_SEA, "Nautilus",     RARITY_RARE,        315 },
    {33, BIOME_DEEP_SEA, "Hammerhead",   RARITY_EPIC,        640 },
    {34, BIOME_DEEP_SEA, "Grouper",      RARITY_LEGENDARY,   1290 },
    {35, BIOME_DEEP_SEA, "Sunfish",      RARITY_MYTHIC,      2600 },

    /* 6: Frozen Sea */
    {36, BIOME_FROZEN_SEA, "Salmon",       RARITY_COMMON,      105 },
    {37, BIOME_FROZEN_SEA, "Narwhal",      RARITY_UNCOMMON,    215 },
    {38, BIOME_FROZEN_SEA, "Cod",          RARITY_RARE,        435 },
    {39, BIOME_FROZEN_SEA, "Halibut",      RARITY_EPIC,        880 },
    {40, BIOME_FROZEN_SEA, "Beluga",       RARITY_LEGENDARY,   1780 },
    {41, BIOME_FROZEN_SEA, "BlueCod",      RARITY_MYTHIC,      3580 },

    /* 7: Lava Sea */
    {42, BIOME_LAVA_SEA, "MagmaFish",    RARITY_COMMON,      145 },
    {43, BIOME_LAVA_SEA, "CinderEel",    RARITY_UNCOMMON,    295 },
    {44, BIOME_LAVA_SEA, "EmberCrab",    RARITY_RARE,        600 },
    {45, BIOME_LAVA_SEA, "ObsidianRay",  RARITY_EPIC,        1210 },
    {46, BIOME_LAVA_SEA, "FlareMarlin",  RARITY_LEGENDARY,   2450 },
    {47, BIOME_LAVA_SEA, "MagmaWhale",   RARITY_MYTHIC,      4900 },

    /* 8: Abyss Sea */
    {48, BIOME_ABYSS_SEA, "Lanternfish",  RARITY_COMMON,      200 },
    {49, BIOME_ABYSS_SEA, "Viperfish",    RARITY_UNCOMMON,    410 },
    {50, BIOME_ABYSS_SEA, "Gulper",       RARITY_RARE,        830 },
    {51, BIOME_ABYSS_SEA, "Fangtooth",    RARITY_EPIC,        1680 },
    {52, BIOME_ABYSS_SEA, "GoblinShark",  RARITY_LEGENDARY,   3400 },
    {53, BIOME_ABYSS_SEA, "Leviathan",    RARITY_MYTHIC,      6850 }
};

const int RARITY_BASE_WEIGHT[RARITY_COUNT] = {
    8775, // common
     800, // uncommon
     300, // rare
     100, // epic
      20, // legendary
       5  // mythic
};

void compute_rarity_weights(int luck_mult, int out_weights[RARITY_COUNT]) {
    if (luck_mult < 1) {
        luck_mult = 1;
    }

    int remaining = RARITY_ROLL_SCALE;
    for (int i = 0; i < RARITY_COUNT; i++) {
        out_weights[i] = 0;
    }

    for (int r = RARITY_MYTHIC; r >= RARITY_COMMON; r--) {
        if (remaining <= 0) {
            break;
        }
        int scaled = RARITY_BASE_WEIGHT[r] * luck_mult;
        int taken = (scaled < remaining) ? scaled : remaining;
        out_weights[r] = taken;
        remaining -= taken;
    }
}

Rarity roll_rarity(int luck_mult) {
    int weights[RARITY_COUNT];
    compute_rarity_weights(luck_mult, weights);

    int roll = rand() % RARITY_ROLL_SCALE;
    int cumulative = 0;

    for (int r = RARITY_MYTHIC; r >= RARITY_COMMON; r--) {
        cumulative += weights[r];
        if (roll < cumulative) {
            return (Rarity)r;
        }
    }

    return RARITY_COMMON;
}

const CatchDef *catch_get_by_biome_rarity(BiomeId biome_id, Rarity rarity) {
    if (biome_id < BIOME_RIVER || biome_id >= BIOME_COUNT) {
        biome_id = BIOME_RIVER;
    }

    int start = (int)biome_id * CATCH_PER_BIOME;
    for (int i = 0; i < CATCH_PER_BIOME; i++) {
        const CatchDef *item = &CATCH_CATALOG[start + i];
        if (item->rarity == rarity) {
            return item;
        }
    }
    return &CATCH_CATALOG[start];
}

int catch_find_by_name(const char *name) {
    for (int i = 0; i < CATCH_COUNT; i++) {
        if (strcmp(CATCH_CATALOG[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}