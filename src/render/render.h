#ifndef RENDER_H
#define RENDER_H

#include "user/user.h"
#include "log/log.h"

#define SCREEN_COLS 88
#define SCREEN_ROWS 31

typedef enum {
    MODAL_NONE = 0,
    MODAL_STORE_ROD,
    MODAL_STORE_BAIT,
    MODAL_STORE_BIOME,
    MODAL_INVENTORY,
    MODAL_HELP
} ModalType;

void render_frame(const UserState *user, const CatchLog *log, ModalType modal, int biome_page, int inv_page, const char *status_msg);

#endif
