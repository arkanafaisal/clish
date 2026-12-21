#include "bait.h"
#include <stdlib.h>
#include <string.h>

const BaitDef BAIT_CATALOG[BAIT_COUNT] = {
    { BAIT_NONE,      "none",      1,  0   },
    { BAIT_WORM,      "worm",      2,  15  },
    { BAIT_SHRIMP,    "shrimp",    4,  45  },
    { BAIT_SQUID,     "squid",     8,  130 },
    { BAIT_OCTOPUS,   "octopus",   15, 360 },
    { BAIT_LEVIATHAN, "leviathan", 30, 950 }
};

const int SIZE_BASE_WEIGHT[SIZE_COUNT] = {
    4000, // tiny
    3000, // small
    2200, // normal
     600, // large
     150, // huge
      40, // giant
      10  // titan
};

const float SIZE_PRICE_MULT[SIZE_COUNT] = {
    0.40f, // tiny
    0.75f, // small
    1.00f, // normal
    1.50f, // large
    2.50f, // huge
    4.50f, // giant
    8.00f  // titan
};

const char *SIZE_NAME[SIZE_COUNT] = {
    "tiny", "small", "normal", "large", "huge", "giant", "titan"
};

/* Returns the bait definition for the given ID, defaulting to none. */
const BaitDef *bait_get(BaitId id) {
    if (id < 0 || id >= BAIT_COUNT) {
        return &BAIT_CATALOG[BAIT_NONE];
    }
    return &BAIT_CATALOG[id];
}

/* Finds a bait index by exact name, or -1 if not found. */
int bait_find_by_name(const char *name) {
    for (int i = 0; i < BAIT_COUNT; i++) {
        if (strcmp(BAIT_CATALOG[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Finds a fish size index by exact name, or -1 if not found. */
int size_find_by_name(const char *name) {
    for (int i = 0; i < SIZE_COUNT; i++) {
        if (strcmp(SIZE_NAME[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Computes scaled size roll weights from titan down to tiny. */
void compute_size_weights(int size_luck_mult, int out_weights[SIZE_COUNT]) {
    if (size_luck_mult < 1) {
        size_luck_mult = 1;
    }

    int remaining = SIZE_ROLL_SCALE;
    for (int i = 0; i < SIZE_COUNT; i++) {
        out_weights[i] = 0;
    }

    for (int s = SIZE_TITAN; s >= SIZE_TINY; s--) {
        if (remaining <= 0) {
            break;
        }
        int scaled = SIZE_BASE_WEIGHT[s] * size_luck_mult;
        int taken = (scaled < remaining) ? scaled : remaining;
        out_weights[s] = taken;
        remaining -= taken;
    }
}

/* Rolls a random fish size using the given bait luck multiplier. */
FishSize roll_size(int size_luck_mult) {
    int weights[SIZE_COUNT];
    compute_size_weights(size_luck_mult, weights);

    int roll = rand() % SIZE_ROLL_SCALE;
    int cumulative = 0;

    for (int s = SIZE_TITAN; s >= SIZE_TINY; s--) {
        cumulative += weights[s];
        if (roll < cumulative) {
            return (FishSize)s;
        }
    }

    return SIZE_TINY;
}