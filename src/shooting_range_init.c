/* shooting_range_init 0x130750: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since 2026-11-17:
 * writing the zeroed unknown_04 field through a void * gives that store the alias set that schedules the
 * range_target_count store between the two range_targets address builds, as in the original).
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
        /* A pointer-typed zero gives this store the alias set that puts the count store between the two
         * range_targets address builds, as in the original. */
        *(void **)&range_targets[i].unknown_04 = 0;
        range_target_count = ++i;
        ACTOR_OWNER(target) = range;
    }
    target = target->next_of_kind;
    if (target)
        goto loop;
done:
    ;
}
