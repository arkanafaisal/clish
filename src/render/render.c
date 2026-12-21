#include "render.h"
#include "sprite.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char screen_buf[SCREEN_ROWS][SCREEN_COLS + 1];

void buf_clear(void) {
    for (int r = 0; r < SCREEN_ROWS; r++) {
        memset(screen_buf[r], ' ', SCREEN_COLS);
        screen_buf[r][SCREEN_COLS] = '\0';
    }
}

void buf_put_char(int x, int y, char c) {
    if (x < 0 || x >= SCREEN_COLS || y < 0 || y >= SCREEN_ROWS) {
        return;
    }
    screen_buf[y][x] = c;
}

void buf_put_text(int x, int y, const char *text, int max_len) {
    if (y < 0 || y >= SCREEN_ROWS || !text || max_len <= 0) {
        return;
    }
    for (int i = 0; i < max_len && text[i] != '\0'; i++) {
        int col = x + i;
        if (col >= 0 && col < SCREEN_COLS) {
            screen_buf[y][col] = text[i];
        }
    }
}

void buf_draw_hline(int x, int y, int w, char fill) {
    for (int i = 0; i < w; i++) {
        buf_put_char(x + i, y, fill);
    }
}

void buf_clear_rect(int x, int y, int w, int h) {
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            buf_put_char(x + c, y + r, ' ');
        }
    }
}

void buf_draw_box(int x, int y, int w, int h) {
    if (w < 2 || h < 2) {
        return;
    }
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            if (r == 0 || r == h - 1) {
                buf_put_char(x + c, y + r, (c == 0 || c == w - 1) ? '+' : '-');
            } else if (c == 0 || c == w - 1) {
                buf_put_char(x + c, y + r, '|');
            } else {
                buf_put_char(x + c, y + r, ' ');
            }
        }
    }
}

void catch_log_init(CatchLog *log) {
    log->head = NULL;
    log->count = 0;
    log->elapsed_sec = 0;
    log->last_count = 0;
}

void catch_log_free_node(CatchLogNode *node) {
    if (!node) {
        return;
    }
    catch_log_free_node(node->next);
    free(node);
}

void catch_log_clear(CatchLog *log) {
    catch_log_free_node(log->head);
    log->head = NULL;
    log->count = 0;
}

void catch_log_reset(CatchLog *log, int elapsed_sec, int last_count) {
    catch_log_clear(log);
    log->elapsed_sec = elapsed_sec;
    log->last_count = last_count;
}

void catch_log_insert(CatchLog *log, int catch_id, Rarity rarity, FishSize size) {
    CatchLogNode *node = (CatchLogNode *)malloc(sizeof(CatchLogNode));
    if (!node) {
        return;
    }
    node->catch_id = catch_id;
    node->rarity = rarity;
    node->size = size;
    node->next = NULL;

    if (!log->head || rarity > log->head->rarity ||
        (rarity == log->head->rarity && size > log->head->size)) {
        node->next = log->head;
        log->head = node;
    } else {
        CatchLogNode *curr = log->head;
        while (curr->next && (curr->next->rarity > rarity ||
               (curr->next->rarity == rarity && curr->next->size >= size))) {
            curr = curr->next;
        }
        node->next = curr->next;
        curr->next = node;
    }

    log->count++;
    if (log->count > MAX_CATCH_LOGS) {
        CatchLogNode *curr = log->head;
        while (curr->next && curr->next->next) {
            curr = curr->next;
        }
        free(curr->next);
        curr->next = NULL;
        log->count--;
    }
}

void draw_base_layout(const UserState *user, const CatchLog *log, const char *status_msg) {
    char line[96];
    const RodDef *rod = rod_get(user->equipped_rod);
    const BaitDef *bait = bait_get(user->equipped_bait);
    const BiomeDef *biome = biome_get(user->current_biome);

    buf_draw_box(0, 0, 27, 15);
    buf_draw_box(26, 0, 62, 15);
    buf_put_char(26, 0, '+');
    buf_put_char(26, 14, '+');

    buf_put_text(2, 1, "EQUIPMENT", 23);
    buf_draw_hline(1, 2, 25, '-');

    for (int r = 0; r < ROD_SPRITE_ROWS; r++) {
        buf_put_text(3, 3 + r, ROD_SPRITE[user->equipped_rod][r], 5);
    }
    buf_put_text(10, 3, rod->name, 15);
    snprintf(line, sizeof(line), "Luck : x%d", rod->luck_mult);
    buf_put_text(10, 4, line, 15);
    snprintf(line, sizeof(line), "Delay: %.1fs", rod->delay_ms / 1000.0f);
    buf_put_text(10, 5, line, 15);

    for (int r = 0; r < BAIT_SPRITE_ROWS; r++) {
        buf_put_text(4, 11 + r, BAIT_SPRITE[user->equipped_bait][r], 3);
    }
    buf_put_text(10, 11, bait->name, 15);
    snprintf(line, sizeof(line), "Stock: %d", user->bait_stock[user->equipped_bait]);
    buf_put_text(10, 12, line, 15);
    snprintf(line, sizeof(line), "Size : x%d", bait->size_luck_mult);
    buf_put_text(10, 13, line, 15);

    int inv_total = 0;
    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            inv_total += user->inventory[c][s];
        }
    }

    buf_put_text(28, 1, "INVENTORY", 20);
    snprintf(line, sizeof(line), "Coins: %u | Fish: %d", user->coins, inv_total);
    int coin_len = (int)strlen(line);
    if (coin_len > 38) {
        coin_len = 38;
    }
    buf_put_text(86 - coin_len, 1, line, 38);
    buf_draw_hline(27, 2, 60, '-');

    int inv_shown = 0;
    for (int r = RARITY_MYTHIC; r >= RARITY_COMMON && inv_shown < 22; r--) {
        for (int s = SIZE_TITAN; s >= SIZE_TINY && inv_shown < 22; s--) {
            for (int b = BIOME_ABYSS_SEA; b >= BIOME_RIVER && inv_shown < 22; b--) {
                int c = b * CATCH_PER_BIOME + r;
                int qty = user->inventory[c][s];
                if (qty > 0) {
                    int col_x = (inv_shown < 11) ? 28 : 58;
                    int row_y = 3 + (inv_shown % 11);
                    snprintf(line, sizeof(line), "%-11s (%-6s) x%d",
                             CATCH_CATALOG[c].name, SIZE_NAME[s], qty);
                    buf_put_text(col_x, row_y, line, 28);
                    inv_shown++;
                }
            }
        }
    }

    if (inv_shown == 0) {
        buf_put_text(28, 3, "(empty)", 28);
    }

    buf_draw_box(0, 14, 60, 14);
    buf_draw_box(59, 14, 29, 14);
    buf_put_char(0, 14, '+');
    buf_put_char(26, 14, '+');
    buf_put_char(59, 14, '+');
    buf_put_char(87, 14, '+');

    snprintf(line, sizeof(line), "BIOME: %s", biome->name);
    buf_put_text(2, 15, line, 30);
    snprintf(line, sizeof(line), "Total Caught: %d", user->total_catches);
    int tc_len = (int)strlen(line);
    if (tc_len > 24) {
        tc_len = 24;
    }
    buf_put_text(58 - tc_len, 15, line, 24);
    buf_draw_hline(1, 16, 58, '-');

    for (int r = 0; r < BIOME_SPRITE_ROWS; r++) {
        buf_put_text(1, 17 + r, BIOME_SPRITE[user->current_biome][r], 58);
    }

    const char *rarity_names[RARITY_COUNT] = {
        "Common", "Uncommon", "Rare", "Epic", "Legendary", "Mythic"
    };
    buf_clear_rect(1, 17, 25, 7);
    int start_idx = (int)user->current_biome * CATCH_PER_BIOME;
    for (int i = 0; i < CATCH_PER_BIOME; i++) {
        const CatchDef *fish = &CATCH_CATALOG[start_idx + i];
        snprintf(line, sizeof(line), "%-9s : %s", rarity_names[fish->rarity], fish->name);
        buf_put_text(2, 17 + i, line, 23);
    }

    snprintf(line, sizeof(line), "LOGS - %ds (+%d)", log->elapsed_sec, log->last_count);
    buf_put_text(61, 15, line, 25);
    buf_draw_hline(60, 16, 27, '-');
    CatchLogNode *node = log->head;
    int log_row = 0;
    while (node && log_row < MAX_CATCH_LOGS) {
        snprintf(line, sizeof(line), "%s %s", SIZE_NAME[node->size], CATCH_CATALOG[node->catch_id].name);
        buf_put_text(61, 17 + log_row, line, 25);
        node = node->next;
        log_row++;
    }

    buf_draw_box(0, 27, 88, 3);
    buf_put_char(0, 27, '+');
    buf_put_char(59, 27, '+');
    buf_put_char(87, 27, '+');

    buf_put_text(2, 28, "Commands: help | fish | sell | use/equip | buy | store | close | save | quit/exit", 84);
}

void draw_modal_store_rod(const UserState *user) {
    int w = 85;
    int h = 18;
    int x = (SCREEN_COLS - w) / 2;
    int y = (27 - h) / 2;
    char line[32];
    const char *short_names[ROD_COUNT] = {
        "bamboo", "fiberglass", "carbon", "steel", "ice", "lava", "abyssal"
    };

    buf_clear_rect(x - 1, y - 1, w + 2, h + 2);
    buf_draw_box(x, y, w, h);
    buf_put_text(x + 35, y, " STORE: RODS ", w - 37);
    snprintf(line, sizeof(line), "Coins: %u", user->coins);
    buf_put_text(x + 2, y + 1, line, w - 4);
    buf_draw_hline(x + 1, y + 2, w - 2, '-');
    buf_draw_hline(x + 1, y + 15, w - 2, '-');

    for (int i = 0; i < ROD_COUNT; i++) {
        const RodDef *rod = &ROD_CATALOG[i];
        int cx = x + 1 + i * 12;
        if (i > 0) {
            buf_put_char(cx - 1, y + 2, '+');
            buf_put_char(cx - 1, y + 15, '+');
            for (int r = 3; r <= 14; r++) {
                buf_put_char(cx - 1, y + r, '|');
            }
        }

        int nlen = (int)strlen(short_names[i]);
        buf_put_text(cx + (11 - nlen) / 2, y + 3, short_names[i], 11);

        for (int r = 0; r < ROD_SPRITE_ROWS; r++) {
            buf_put_text(cx + 3, y + 4 + r, ROD_SPRITE[i][r], 5);
        }

        snprintf(line, sizeof(line), "%d", rod->price);
        int plen = (int)strlen(line);
        buf_put_text(cx + (11 - plen) / 2, y + 11, line, 11);

        snprintf(line, sizeof(line), "Luck: x%d", rod->luck_mult);
        buf_put_text(cx + 1, y + 12, line, 10);

        snprintf(line, sizeof(line), "CD: %.1fs", rod->delay_ms / 1000.0f);
        buf_put_text(cx + 1, y + 13, line, 10);

        if (user->equipped_rod == rod->id) {
            buf_put_text(cx + 1, y + 14, "[EQUIPPED]", 10);
        } else if (user->owned_rods[i]) {
            buf_put_text(cx + 2, y + 14, "[OWNED]", 9);
        }
    }

    buf_put_text(x + 2, y + 16, "buy rod <name>  |  equip rod <name>  |  store bait  |  close", w - 4);
}

void draw_modal_store_bait(const UserState *user) {
    int w = 76;
    int h = 13;
    int x = (SCREEN_COLS - w) / 2;
    int y = (27 - h) / 2;
    char line[32];

    buf_clear_rect(x - 1, y - 1, w + 2, h + 2);
    buf_draw_box(x, y, w, h);
    buf_put_text(x + 30, y, " STORE: BAITS ", w - 32);
    snprintf(line, sizeof(line), "Coins: %u", user->coins);
    buf_put_text(x + 2, y + 1, line, w - 4);
    buf_draw_hline(x + 1, y + 2, w - 2, '-');
    buf_draw_hline(x + 1, y + 10, w - 2, '-');

    for (int idx = 0; idx < BAIT_COUNT - 1; idx++) {
        int i = idx + 1;
        const BaitDef *bait = &BAIT_CATALOG[i];
        int cx = x + 1 + idx * 15;
        if (idx > 0) {
            buf_put_char(cx - 1, y + 2, '+');
            buf_put_char(cx - 1, y + 10, '+');
            for (int r = 3; r <= 9; r++) {
                buf_put_char(cx - 1, y + r, '|');
            }
        }

        int nlen = (int)strlen(bait->name);
        buf_put_text(cx + (14 - nlen) / 2, y + 3, bait->name, 14);

        for (int r = 0; r < BAIT_SPRITE_ROWS; r++) {
            buf_put_text(cx + 5, y + 4 + r, BAIT_SPRITE[i][r], 3);
        }

        snprintf(line, sizeof(line), "Price: %d", bait->price);
        buf_put_text(cx + 2, y + 7, line, 12);

        snprintf(line, sizeof(line), "Size: x%d", bait->size_luck_mult);
        buf_put_text(cx + 2, y + 8, line, 12);

        snprintf(line, sizeof(line), "Stock: %d", user->bait_stock[i]);
        buf_put_text(cx + 2, y + 9, line, 12);
    }

    buf_put_text(x + 2, y + 11, "buy bait <name> <qty>  |  equip bait <name>  |  store rod  |  close", w - 4);
}

void draw_modal_store_biome(const UserState *user, int biome_page) {
    if (biome_page < 0 || biome_page >= BIOME_COUNT) {
        biome_page = 0;
    }

    int w = 62;
    int h = 16;
    int x = (SCREEN_COLS - w) / 2;
    int y = (27 - h) / 2;
    char line[64];
    const BiomeDef *biome = biome_get((BiomeId)biome_page);

    buf_clear_rect(x - 1, y - 1, w + 2, h + 2);
    buf_draw_box(x, y, w, h);

    snprintf(line, sizeof(line), " STORE: BIOMES (%d/%d) ", biome_page + 1, BIOME_COUNT);
    buf_put_text(x + (w - (int)strlen(line)) / 2, y, line, w - 2);

    buf_put_text(x + 2, y + 1, biome->name, 20);
    if ((int)user->current_biome == biome_page) {
        snprintf(line, sizeof(line), "[ACTIVE]");
    } else if (is_biome_unlocked((BiomeId)biome_page, user->total_catches)) {
        snprintf(line, sizeof(line), "[UNLOCKED]");
    } else {
        snprintf(line, sizeof(line), "[LOCKED %d/%d]", user->total_catches, biome->unlock_catches);
    }
    int slen = (int)strlen(line);
    buf_put_text(x + w - 2 - slen, y + 1, line, 24);

    buf_draw_hline(x + 1, y + 2, w - 2, '-');

    for (int r = 0; r < BIOME_SPRITE_ROWS; r++) {
        buf_put_text(x + 2, y + 3 + r, BIOME_SPRITE[biome_page][r], 58);
    }

    const char *rarity_names[RARITY_COUNT] = {
        "Common", "Uncommon", "Rare", "Epic", "Legendary", "Mythic"
    };
    buf_clear_rect(x + 1, y + 3, 25, 7);
    int start_idx = biome_page * CATCH_PER_BIOME;
    for (int i = 0; i < CATCH_PER_BIOME; i++) {
        const CatchDef *fish = &CATCH_CATALOG[start_idx + i];
        snprintf(line, sizeof(line), "%-9s : %s", rarity_names[fish->rarity], fish->name);
        buf_put_text(x + 2, y + 3 + i, line, 23);
    }

    buf_draw_hline(x + 1, y + 13, w - 2, '-');
    buf_put_text(x + 2, y + 14, "prev | next | use biome <name> | close", w - 4);
}

int inv_count_entries(const UserState *user) {
    int count = 0;
    for (int c = 0; c < CATCH_COUNT; c++) {
        for (int s = 0; s < SIZE_COUNT; s++) {
            if (user->inventory[c][s] > 0) {
                count++;
            }
        }
    }
    return count;
}

void draw_modal_inventory(const UserState *user, int inv_page) {
    int per_page = 20;
    int total_entries = inv_count_entries(user);
    int total_pages = (total_entries > 0) ? ((total_entries + per_page - 1) / per_page) : 1;
    if (inv_page < 0 || inv_page >= total_pages) {
        inv_page = 0;
    }

    int w = 64;
    int h = 15;
    int x = (SCREEN_COLS - w) / 2;
    int y = (27 - h) / 2;
    char line[64];

    buf_clear_rect(x - 1, y - 1, w + 2, h + 2);
    buf_draw_box(x, y, w, h);

    snprintf(line, sizeof(line), " INVENTORY (%d/%d) ", inv_page + 1, total_pages);
    buf_put_text(x + (w - (int)strlen(line)) / 2, y, line, w - 2);

    snprintf(line, sizeof(line), "Coins: %u | Entries: %d", user->coins, total_entries);
    buf_put_text(x + 2, y + 1, line, w - 4);
    buf_draw_hline(x + 1, y + 2, w - 2, '-');

    int skip = inv_page * per_page;
    int seen = 0;
    int shown = 0;
    for (int r = RARITY_MYTHIC; r >= RARITY_COMMON && shown < per_page; r--) {
        for (int s = SIZE_TITAN; s >= SIZE_TINY && shown < per_page; s--) {
            for (int b = BIOME_ABYSS_SEA; b >= BIOME_RIVER && shown < per_page; b--) {
                int c = b * CATCH_PER_BIOME + r;
                int qty = user->inventory[c][s];
                if (qty > 0) {
                    if (seen >= skip) {
                        int col_x = (shown < 10) ? (x + 2) : (x + 33);
                        int row_y = y + 3 + (shown % 10);
                        snprintf(line, sizeof(line), "%-11s (%-6s) x%d",
                                 CATCH_CATALOG[c].name, SIZE_NAME[s], qty);
                        buf_put_text(col_x, row_y, line, 29);
                        shown++;
                    }
                    seen++;
                }
            }
        }
    }

    if (total_entries == 0) {
        buf_put_text(x + 2, y + 3, "(empty)", w - 4);
    }

    buf_draw_hline(x + 1, y + 13, w - 2, '-');
    buf_put_text(x + 2, y + 14, "prev | next | sell <fish> [size] | close", w - 4);
}

void draw_modal_help(void) {
    int w = 62;
    int h = 16;
    int x = (SCREEN_COLS - w) / 2;
    int y = (27 - h) / 2;

    buf_clear_rect(x - 1, y - 1, w + 2, h + 2);
    buf_draw_box(x, y, w, h);
    buf_put_text(x + 25, y, " COMMANDS ", w - 27);
    buf_put_text(x + 2, y + 1, "fish / catch          Tangkap ikan", w - 4);
    buf_put_text(x + 2, y + 2, "buy rod <name>        Beli rod", w - 4);
    buf_put_text(x + 2, y + 3, "buy bait <name> <n>   Beli n umpan", w - 4);
    buf_put_text(x + 2, y + 4, "use/equip rod <name>  Pakai rod", w - 4);
    buf_put_text(x + 2, y + 5, "use/equip bait <name> Pakai umpan", w - 4);
    buf_put_text(x + 2, y + 6, "use/equip biome <nm>  Pindah biome", w - 4);
    buf_put_text(x + 2, y + 7, "sell all              Jual semua ikan", w - 4);
    buf_put_text(x + 2, y + 8, "sell <fish> [size]    Jual ikan tertentu", w - 4);
    buf_put_text(x + 2, y + 9, "store rod|bait|biome  Buka toko", w - 4);
    buf_put_text(x + 2, y + 10, "prev / next           Ganti halaman store", w - 4);
    buf_put_text(x + 2, y + 11, "help                  Buka panduan", w - 4);
    buf_put_text(x + 2, y + 12, "save                  Simpan progress", w - 4);
    buf_put_text(x + 2, y + 13, "close                 Tutup toko / help", w - 4);
    buf_put_text(x + 2, y + 14, "q / quit / exit       Keluar program", w - 4);
}

void render_frame(const UserState *user, const CatchLog *log, ModalType modal, int biome_page, int inv_page, const char *status_msg) {
    buf_clear();
    draw_base_layout(user, log, status_msg);

    switch (modal) {
        case MODAL_STORE_ROD:
            draw_modal_store_rod(user);
            break;
        case MODAL_STORE_BAIT:
            draw_modal_store_bait(user);
            break;
        case MODAL_STORE_BIOME:
            draw_modal_store_biome(user, biome_page);
            break;
        case MODAL_INVENTORY:
            draw_modal_inventory(user, inv_page);
            break;
        case MODAL_HELP:
            draw_modal_help();
            break;
        default:
            break;
    }

    for (int r = 0; r < SCREEN_ROWS - 1; r++) {
        printf("%s\n", screen_buf[r]);
    }
    if (status_msg && status_msg[0] != '\0') {
        printf("%s\n", status_msg);
    }
    printf("> ");
    fflush(stdout);
}
