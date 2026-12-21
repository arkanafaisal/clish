#include "rod.h"
#include <string.h>

const RodDef ROD_CATALOG[ROD_COUNT] = {
    { ROD_BAMBOO,     "Bamboo Rod",     0,      1,  8000 },
    { ROD_FIBERGLASS, "Fiberglass Rod", 12500,  2,  6800 },
    { ROD_CARBON,     "Carbon Rod",     23000,  4,  5600 },
    { ROD_STEEL,      "Steel Rod",      50000,  6,  4400 },
    { ROD_ICE,        "Ice Rod",        100000, 10, 3200 },
    { ROD_LAVA,       "Lava Rod",       240000, 14, 2200 },
    { ROD_ABYSSAL,    "Abyssal Rod",    510000, 24, 1300 }
};

const RodDef *rod_get(RodId id) {
    if (id < 0 || id >= ROD_COUNT) {
        return &ROD_CATALOG[ROD_BAMBOO];
    }
    return &ROD_CATALOG[id];
}

int rod_find_by_name(const char *name) {
    for (int i = 0; i < ROD_COUNT; i++) {
        if (strcmp(ROD_CATALOG[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}