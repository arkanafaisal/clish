#ifndef COMMAND_H
#define COMMAND_H

#include "user/user.h"
#include "render/render.h"

int command_handle(UserState *user, ModalType *modal, int *biome_page, int *inv_page, unsigned int *last_time_ms, unsigned int now_ms, CatchLog *log, const char *input, char *status_msg, int status_size);

#endif
