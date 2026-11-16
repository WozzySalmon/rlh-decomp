/* send_to_kind 0x1901b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a do-while whose top
 * 'kind--' the loop pass copies into the loop's preheader, so it stays an in-place decrement; 'kind = 0x50' or a
 * decrement before the loop folds to a constant 80 load).
 * Sends a message to every actor of one kind; kind 0x51 means every kind from 0x50 down to 0 (the triggers go in
 * before kind 10's actors) and then the node lines. Returns how many actors got it. */
#include "actor_update.h"
#include "actor_kind.h"

int send_to_kind(Actor *source, int message, int data, int kind, void *reply)
{
    int count = 0;
    Actor *actor;

    if (kind == KIND_ALL) {
        kind = KIND_ALL;
        do {
            kind--;
            if (kind == KIND_TRIGGER_LIST)
                triggers_send(source, message, data, reply);
            for (actor = kind_lists[kind].first; actor; actor = actor->next_of_kind) {
                count++;
                actor_send_message(actor, source, message, data, reply);
            }
        } while (kind != 0);
        nodes_mention_line(source, message, data, reply);
        return count;
    }
    for (actor = kind_lists[kind].first; actor; actor = actor->next_of_kind) {
        count++;
        actor_send_message(actor, source, message, data, reply);
    }
    return count;
}
