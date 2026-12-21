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
    MODAL_HELP
} ModalType;

typedef struct {
    char entries[MAX_CATCH_LOGS][32];
    int count;
} CatchLog;

void catch_log_init(CatchLog *log);
void catch_log_push(CatchLog *log, const char *entry);
void render_frame(const UserState *user, const CatchLog *log, ModalType modal, const char *status_msg);

#endif

