#include "rod.h"
#include <string.h>

const RodDef ROD_CATALOG[ROD_COUNT] = {
    { ROD_BAMBOO,     "bamboo rod",     0,      1,  8000 },
    { ROD_FIBERGLASS, "fiberglass rod", 12500,  2,  6800 },
    { ROD_CARBON,     "carbon rod",     23000,  4,  5600 },
    { ROD_STEEL,      "steel rod",      50000,  6,  4400 },
    { ROD_ICE,        "ice rod",        100000, 10, 3200 },
    { ROD_LAVA,       "lava rod",       240000, 14, 2200 },
    { ROD_ABYSSAL,    "abyssal rod",    510000, 24, 1300 }
};

/* Returns the rod definition for the given ID, defaulting to bamboo. */
const RodDef *rod_get(RodId id) {
    if (id < 0 || id >= ROD_COUNT) {
        return &ROD_CATALOG[ROD_BAMBOO];
    }
    return &ROD_CATALOG[id];
}

/* Finds a rod index by exact name, or -1 if not found. */
int rod_find_by_name(const char *name) {
    for (int i = 0; i < ROD_COUNT; i++) {
        if (strcmp(ROD_CATALOG[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}