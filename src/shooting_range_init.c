/* shooting_range_init 0x130750: UNCHECKED (match_check.py: NO MATCH, 22 words differ, ours 26 words, original 25;
 * two causes: (1) range_target_count is the header's macro on the absolute address 0x4111cc, which GCC cannot put
 * in a branch delay slot (two instructions), while the original does, gp-relative (sw zero,-23972(gp) in the first
 * beq's slot) and absolute (lui at; sw) inside the loop: with extern int range_target_count AT(0x4111cc) in the
 * match build that part is the original's (15 words differ then); (2) the original's loop is not strength-reduced
 * and re-builds &range_targets[i] twice, ours hoists the table address)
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
    while (target && i < 16) {
        range_targets[i].actor = target;
        range_targets[i].unknown_04 = 0;
        i++;
        range_target_count = i;
        ACTOR_OWNER(target) = range;
        target = target->next_of_kind;
    }
}
