/* persist_slot_query 0x18f9a8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one return for
 * every path, the loop behind an if (target != 0) guard: the guard's return block is the original's single beq
 * target, with a constant 0 for the empty list).
 * The export's name is wrong; sends message 0x5b (sender `actor`, data a stack word set
 * to 0) to the actors of one kind in turn and stops at the first that leaves the word nonzero; returns it (verified:
 * disassembly). The loop is guarded by the `if` rather than tested at its top, and has one exit block: that is what
 * makes the lone `beq` into the return block, which yields a constant 0 for the empty list. */
#include "actor_update.h"

int persist_slot_query(Actor *actor, int kind)
{
    int answer = 0;
    Actor *target = kind_lists[kind].first;

    if (target != 0) {
        do {
            actor_send_message(target, actor, 0x5b, (int)&answer, 0);
            target = target->next_of_kind;
        } while (target != 0 && answer == 0);
    }
    return answer;
}
