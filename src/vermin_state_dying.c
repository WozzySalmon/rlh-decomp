/* vermin_state_dying 0x1432b8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the max_health
 * load written as its own statement with an empty asm that keeps it in a register (it otherwise folds into the
 * call's a1 argument and lands in the jal's delay slot); the load then heads the explode block, so reorg copies it
 * into the bc1tl's annulled slot and leaves it at the target, and the owner/count stores written owner first come
 * out in the original's order).
 * A vermin's death. It explodes (size 1.5, its max_health as the damage)
 * unless it is a young orbiter (timer above 0) that is not diving; then it leaves its creature's group
 * and, when it was the last one, frees the group (verified from the disassembly). */
#include "vermin.h"

/* The record is reached through a pointer (s0) and the vermin kept in s1, as the original does: vermin_explode
 * saves those registers and explosion_spawn's 256-byte template copy reads them back into the new actor (verified).
 * Record offsets: +0x18 max_health, +0x20 timer, +0x24 owner_creature. */

void vermin_state_dying(Actor *actor)
{
    char *record = (char *)actor + 0x168;
    int index;
    int damage;

    if (*(float *)(record + 0x20) <= 0.0f || actor->update == vermin_state_dive) {
        damage = *(int *)(record + 0x18);
        /* nudge: without it the load folds into the call's a1 argument and ends in the jal's delay slot;
         * kept as its own instruction before the 1.5f setup, reorg copies it into the bc1tl's annulled slot
         * and leaves it at the head of the block, as the original does (verified) */
        asm volatile("" : : "r"(damage));
        vermin_explode(1.5f, actor, damage);
    }
    index = vermin_group_find(*(Actor **)(record + 0x24));
    if (index != VERMIN_GROUP_COUNT) {
        VerminGroup *group = &vermin_groups[index];
        int alive = 0;
        Actor **slot = &group->slots[0].actor;
        int i;

        for (i = 0; i < 2; i++, slot += 2) {
            if (*slot == actor) {
                *slot = 0;
                group->count--;
            } else if (*slot != 0) {
                alive++;
            }
        }
        if (alive == 0) {
            /* written owner then count: cc1 emits the reversed pair, count (+8) then owner (+0),
             * which is the original's order (verified) */
            group->owner = 0;
            group->count = 0;
        }
    }
}
