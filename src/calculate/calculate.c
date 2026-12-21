#include "calculate.h"

#define MAX_ELAPSED_MS 300000

/* Computes how many catches occurred since last_time_ms and updates it to now_ms. */
int calculate_count_catches(const UserState *state, unsigned int *last_time_ms, unsigned int now_ms) {
    if (now_ms <= *last_time_ms) {
        return 0;
    }

    const RodDef *rod = rod_get(state->equipped_rod);
    int delay_ms = rod->delay_ms;
    unsigned int elapsed_ms = now_ms - *last_time_ms;
    if (elapsed_ms > MAX_ELAPSED_MS) {
        elapsed_ms = MAX_ELAPSED_MS;
    }

    if (elapsed_ms < (unsigned int)delay_ms) {
        return 0;
    }

    int catch_count = (int)(elapsed_ms / (unsigned int)delay_ms);
    *last_time_ms = now_ms;
    return catch_count;
}

/* Rolls catches for elapsed time, stores them in inventory, and logs top results. */
int calculate_catches(UserState *state, unsigned int *last_time_ms, unsigned int now_ms, CatchLog *log) {
    unsigned int elapsed_ms = (now_ms > *last_time_ms) ? (now_ms - *last_time_ms) : 0;
    if (elapsed_ms > MAX_ELAPSED_MS) {
        elapsed_ms = MAX_ELAPSED_MS;
    }

    int catch_count = calculate_count_catches(state, last_time_ms, now_ms);
    if (catch_count == 0) {
        return 0;
    }

    if (log) {
        catch_log_reset(log, (int)(elapsed_ms / 1000), catch_count);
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
            catch_log_insert(log, fish->id, r, s);
        }
    }

    return catch_count;
}
