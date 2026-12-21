#include "calculate.h"
#include <stdio.h>

int calculate_count_catches(const UserState *state, unsigned int *last_time_ms, unsigned int now_ms) {
    if (now_ms <= *last_time_ms) {
        return 0;
    }

    const RodDef *rod = rod_get(state->equipped_rod);
    int delay_ms = rod->delay_ms;
    unsigned int elapsed_ms = now_ms - *last_time_ms;

    if (elapsed_ms < (unsigned int)delay_ms) {
        return 0;
    }

    int catch_count = (int)(elapsed_ms / (unsigned int)delay_ms);
    *last_time_ms += (unsigned int)(catch_count * delay_ms);
    return catch_count;
}

int calculate_catches(UserState *state, unsigned int *last_time_ms, unsigned int now_ms, CatchLog *log) {
    int catch_count = calculate_count_catches(state, last_time_ms, now_ms);
    if (catch_count == 0) {
        return 0;
    }

    const RodDef *rod = rod_get(state->equipped_rod);
    const BaitDef *bait = bait_get(state->equipped_bait);

    for (int i = 0; i < catch_count; i++) {
        const BaitDef *active_bait = bait;
        if (state->equipped_bait != BAIT_NONE) {
            if (state->bait_stock[state->equipped_bait] > 0) {
                state->bait_stock[state->equipped_bait]--;
            } else {
                active_bait = bait_get(BAIT_NONE);
            }
        }

        Rarity r = roll_rarity(rod->luck_mult);
        FishSize s = roll_size(active_bait->size_luck_mult);
        const CatchDef *fish = catch_get_by_biome_rarity(state->current_biome, r);

        state->inventory[fish->id][s]++;
        state->total_catches++;

        if (log) {
            char entry[32];
            snprintf(entry, sizeof(entry), "%s %s", SIZE_NAME[s], fish->name);
            catch_log_push(log, entry);
        }
    }

    return catch_count;
}
