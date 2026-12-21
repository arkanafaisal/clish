#ifndef ROD_H
#define ROD_H

#define ROD_COUNT 7

typedef enum {
    ROD_BAMBOO = 0,
    ROD_FIBERGLASS,
    ROD_CARBON,
    ROD_STEEL,
    ROD_ICE,
    ROD_LAVA,
    ROD_ABYSSAL
} RodId;

typedef struct {
    RodId id;
    const char *name;
    int price;
    int luck_mult;
    int delay_ms;
} RodDef;

extern const RodDef ROD_CATALOG[ROD_COUNT];

const RodDef *rod_get(RodId id);
int rod_find_by_name(const char *name);

#endif