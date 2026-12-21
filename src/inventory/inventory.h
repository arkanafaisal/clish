#ifndef INVENTORY_H
#define INVENTORY_H

#include "user.h"

#define INV_PAGE_SIZE 20

int inv_count_entries(const UserState *user);
int inv_total_fish(const UserState *user);
int inv_total_pages(const UserState *user);

#endif

