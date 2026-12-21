#ifndef INVENTORY_H
#define INVENTORY_H

#include "user/user.h"

#define INV_PAGE_SIZE 20

int inv_count_entries(const UserState *user);
int inv_total_fish(const UserState *user);
int inv_total_pages(const UserState *user);
unsigned int inv_sell_all(UserState *user, int *sold_out);
unsigned int inv_sell_fish(UserState *user, int catch_id, int *sold_out);
unsigned int inv_sell_fish_size(UserState *user, int catch_id, int size_id, int *sold_out);

#endif
