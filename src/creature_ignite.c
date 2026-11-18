/* creature_ignite 0x11ca18: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the slot walk
 * is the original's entry test as a guard then a do/while pointer walk (the pointer built after the branch, `i =
 * 0` in the branch's delay slot) and the call spells effect_start's prototype with the scale argument last, which
 * is the order its argument moves come out in (a0, a1, a2, a3, f12); the entry's stores go in_use, then n, then
 * count, then creature).
 * sets a creature on fire (inferred: roles; verified: the branches and stores). Puts out any entry the creature
 * already has in the eight-slot burning table (0x2b5690, BurnEntry, 52 bytes), takes the first free slot (in-use
 * word at +0x30 clear; none free: nothing), marks it in use, stores the creature and an effect count (at least 10:
 * the given count when above 9), and starts that many fire effects of effect id `effect` on the creature, each at
 * the joint named by the next word of creature_burn_joints, keeping the handles in the entry from +0x08.
 * The call below spells effect_start's prototype with the scale parameter last: the original's moves for a call's
 * arguments (a0, a1, a2, a3, f12) are emitted in the callee's declared parameter order, and its call site sets
 * f12 last. The registers are the same either way (o32 gives floats their own register space), so the call passes
 * exactly what include/effect_start.h's prototype passes. */
#include "creature.h"
#include "effect.h"

void creature_ignite(float scale, Creature *creature, int count, int effect)
{
    BurnEntry *e;
    int *p;
    int i;
    int j;
    int n;

    for (i = 0; i < 8; i++) {
        if (creature_burn_table[i].creature == creature)
            creature_extinguish(&creature_burn_table[i]);
    }
    /* the slot walk: the entry test once as a guard, then the pointer walk (the original's loop head) */
    e = creature_burn_table;
    i = 0;
    if (((int *)e)[12] != 0) {
        p = (int *)e + 12;
        do {
            i++;
            p += 13;
        } while (*p != 0);
    }
    if (i == 8)
        return;
    creature_burn_table[i].in_use = 1;
    n = count > 9 ? count : 10;
    creature_burn_table[i].count = n;
    creature_burn_table[i].creature = creature;
    for (j = 0; j < creature_burn_table[i].count; j++)
        creature_burn_table[i].handles[j] =
            ((int (*)(Actor *, int, RwV3d *, int, int, float))effect_start)((Actor *)creature, effect, 0, 1,
                                                                           creature_burn_joints[j], scale);
}
