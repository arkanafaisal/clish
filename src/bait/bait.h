#ifndef BAIT_H
#define BAIT_H

#define SIZE_ROLL_SCALE 10000
#define SIZE_COUNT 7
#define BAIT_COUNT 6
#define MAX_BAIT_STOCK 999

typedef enum {
    SIZE_TINY = 0,
    SIZE_SMALL,
    SIZE_NORMAL,
    SIZE_LARGE,
    SIZE_HUGE,
    SIZE_GIANT,
    SIZE_TITAN
} FishSize;

typedef enum {
    BAIT_NONE = 0,
    BAIT_WORM,
    BAIT_SHRIMP,
    BAIT_SQUID,
    BAIT_OCTOPUS,
    BAIT_LEVIATHAN
} BaitId;

typedef struct {
    BaitId id;
    const char *name;
    int size_luck_mult;
    int price;
} BaitDef;

extern const BaitDef BAIT_CATALOG[BAIT_COUNT];
extern const int SIZE_BASE_WEIGHT[SIZE_COUNT];
extern const float SIZE_PRICE_MULT[SIZE_COUNT];
extern const char *SIZE_NAME[SIZE_COUNT];

const BaitDef *bait_get(BaitId id);
int bait_find_by_name(const char *name);
int size_find_by_name(const char *name);
void compute_size_weights(int size_luck_mult, int out_weights[SIZE_COUNT]);
FishSize roll_size(int size_luck_mult);

#endif