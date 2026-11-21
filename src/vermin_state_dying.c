/* vermin_state_dying 0x1432b8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, max_health read
 * in each exploding arm before a shared goto to the explode call).
 * A vermin's death. It explodes (size 1.5, its max_health as the damage)
 * unless it is a young orbiter (timer above 0) that is not diving; then it leaves its creature's group
 * and, when it was the last one, frees the group (verified from the disassembly). */
#include "vermin.h"

/* The record is reached through a pointer (s0) and the vermin kept in s1, as the original does: vermin_explode
 * saves those registers and explosion_spawn's 256-byte template copy reads them back into the new actor (verified).
 * Record offsets: +0x18 max_health, +0x20 timer, +0x24 owner_creature.
 * Each path that explodes reads max_health itself; both jump to the one explode call. reorg copies the read
 * into the two tests' delay slots, which is the original's shape (verified from the words). */

void vermin_state_dying(Actor *actor)
{
    char *record = (char *)actor + 0x168;
    int index;
    int damage;

    if (*(float *)(record + 0x20) <= 0.0f) {
        damage = *(int *)(record + 0x18);
        goto boom;
    }
    if (actor->update == vermin_state_dive) {
        damage = *(int *)(record + 0x18);
        goto boom;
    }
    goto joined;
boom:
    vermin_explode(1.5f, actor, damage);
joined:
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
