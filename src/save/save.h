#ifndef SAVE_H
#define SAVE_H

#include "user/user.h"

#define SAVE_PATH "save.txt"

int save_user(const UserState *user);
int load_user(UserState *user);

#endif
