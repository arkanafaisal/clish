#include "log.h"
#include <stdlib.h>

/* init empty log list */
void catch_log_init(CatchLog *log) {
    log->head = NULL;
    log->count = 0;
    log->elapsed_sec = 0;
    log->last_count = 0;
}

/* recursive free log nodes */
void catch_log_free_node(CatchLogNode *node) {
    if (!node) {
        return;
    }
    catch_log_free_node(node->next);
    free(node);
}

/* clear all log nodes */
void catch_log_clear(CatchLog *log) {
    catch_log_free_node(log->head);
    log->head = NULL;
    log->count = 0;
}

/* clear logs, set elapsed & count */
void catch_log_reset(CatchLog *log, int elapsed_sec, int last_count) {
    catch_log_clear(log);
    log->elapsed_sec = elapsed_sec;
    log->last_count = last_count;
}

/* sorted insert catch, cap 10 */
void catch_log_insert(CatchLog *log, int catch_id, Rarity rarity, FishSize size) {
    CatchLogNode *node = (CatchLogNode *)malloc(sizeof(CatchLogNode));
    if (!node) {
        return;
    }
    node->catch_id = catch_id;
    node->rarity = rarity;
    node->size = size;
    node->next = NULL;

    if (!log->head || rarity > log->head->rarity ||
        (rarity == log->head->rarity && size > log->head->size)) {
        node->next = log->head;
        log->head = node;
    } else {
        CatchLogNode *curr = log->head;
        while (curr->next && (curr->next->rarity > rarity ||
               (curr->next->rarity == rarity && curr->next->size >= size))) {
            curr = curr->next;
        }
        node->next = curr->next;
        curr->next = node;
    }

    log->count++;
    if (log->count > MAX_CATCH_LOGS) {
        CatchLogNode *curr = log->head;
        while (curr->next && curr->next->next) {
            curr = curr->next;
        }
        free(curr->next);
        curr->next = NULL;
        log->count--;
    }
}

