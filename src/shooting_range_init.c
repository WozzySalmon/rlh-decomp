/* shooting_range_init 0x130750: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 25 words, original 25;
 * with the header change below only the count store's place in the loop body is off: the original writes
 * range_target_count between the two &range_targets[i] address builds, ours after both and the two element
 * stores).
 * Sets up the shooting range (verified: disassembly; roles inferred from the port's note): the range's state is 0; it takes the
 * actors of kind 0x4f (the first at kind_lists[0x4f], then Actor.next_of_kind) as its targets, at most 16: each goes into
 * range_targets with its second word 0, range_target_count counts them, and each target's owner (+0xa0) is the range. */
#include "gameplay.h"
#include "actor_kind.h"

void shooting_range_init(Actor *range)
{
    Actor *target;
    int i;

    ACTOR_STATE(range) = 0;
    i = 0;
    target = kind_lists[KIND_HOLO_TARGET].first;
    range_target_count = 0;
    if (!target)
        goto done;
loop:
    if (i < 16) {
        range_targets[i].actor = target;
        range_targets[i].unknown_04 = 0;
        range_target_count = ++i;
        ACTOR_OWNER(target) = range;
    }
    target = target->next_of_kind;
    if (target)
        goto loop;
done:
    ;
}
