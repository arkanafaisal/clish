#ifndef RENDER_H
#define RENDER_H

#include "user.h"

#define SCREEN_COLS 88
#define SCREEN_ROWS 31
#define MAX_CATCH_LOGS 10

typedef enum {
    MODAL_NONE = 0,
    MODAL_STORE_ROD,
    MODAL_STORE_BAIT,
    MODAL_STORE_BIOME,
    MODAL_INVENTORY,
    MODAL_HELP
} ModalType;

typedef struct CatchLogNode {
    int catch_id;
    Rarity rarity;
    FishSize size;
    struct CatchLogNode *next;
} CatchLogNode;

typedef struct {
    CatchLogNode *head;
    int count;
    int elapsed_sec;
    int last_count;
} CatchLog;

void catch_log_init(CatchLog *log);
void catch_log_clear(CatchLog *log);
void catch_log_reset(CatchLog *log, int elapsed_sec, int last_count);
void catch_log_insert(CatchLog *log, int catch_id, Rarity rarity, FishSize size);
int inv_count_entries(const UserState *user);
void render_frame(const UserState *user, const CatchLog *log, ModalType modal, int biome_page, int inv_page, const char *status_msg);

#endif
