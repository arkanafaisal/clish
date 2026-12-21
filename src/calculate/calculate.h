#ifndef CALCULATE_H
#define CALCULATE_H

#include "user.h"

int calculate_count_catches(const UserState *state, unsigned int *last_time_ms, unsigned int now_ms);
int calculate_catches(UserState *state, unsigned int *last_time_ms, unsigned int now_ms);

#endif
