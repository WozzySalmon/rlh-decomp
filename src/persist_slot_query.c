/* persist_slot_query 0x18f9a8: the export's name is wrong; sends message 0x5b (sender `actor`, data a stack word set to 0) to the actors of one kind in turn and stops at the first that leaves the word nonzero; returns it (verified: disassembly). */
#include "actor_update.h"

int persist_slot_query(Actor *actor, int kind)
{
    int answer = 0;
    Actor *target = kind_lists[kind].first;

    if (target == 0)
        return 0;
    do {
        actor_send_message(target, actor, 0x5b, (int)&answer, 0);
        target = target->next_of_kind;
    } while (target != 0 && answer == 0);
    return answer;
}
