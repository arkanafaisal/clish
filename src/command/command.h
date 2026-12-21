#ifndef COMMAND_H
#define COMMAND_H

#include "user.h"
#include "render.h"

int command_handle(UserState *user, ModalType *modal, const char *input);

#endif
