#ifndef LOG_H
#define LOG_H

#include "bait/bait.h"
#include "catch/catch.h"

#define MAX_CATCH_LOGS 10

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
void catch_log_free_node(CatchLogNode *node);
void catch_log_clear(CatchLog *log);
void catch_log_reset(CatchLog *log, int elapsed_sec, int last_count);
void catch_log_insert(CatchLog *log, int catch_id, Rarity rarity, FishSize size);

#endif

