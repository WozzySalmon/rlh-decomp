/* send_to_kind 0x1901b8: sends a message to every actor of one kind; kind 0x51 means every kind from 0x50 down to 0 (the triggers go in before kind 10's actors) and then the node lines. Returns how many actors got it. */
#include "actor_update.h"

int send_to_kind(Actor *source, int message, int data, int kind, void *reply)
{
    int count = 0;
    Actor *actor;

    if (kind == KIND_ALL) {
        kind = 0x50;
        for (;;) {
            if (kind == KIND_TRIGGER_LIST)
                triggers_send(source, message, data, reply);
            for (actor = kind_lists[kind].first; actor; actor = actor->next_of_kind) {
                count++;
                actor_send_message(actor, source, message, data, reply);
            }
            if (kind == 0)
                break;
            kind--;
        }
        nodes_mention_line(source, message, data, reply);
        return count;
    }
    for (actor = kind_lists[kind].first; actor; actor = actor->next_of_kind) {
        count++;
        actor_send_message(actor, source, message, data, reply);
    }
    return count;
}
