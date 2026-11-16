/* creature_ignite 0x11ca18: UNCHECKED (match_check.py: NO MATCH, 22 words differ, ours 92 words, original 92; without that header change this file does not compile, and the saved src file is the same C through int casts at 36 words).
 * What is left with the header: the free-slot walk's base is built into v0 where the original uses v1 (and the
 * loaded word the other way round), `i = 0` sits before the test where the original has it in the branch's delay
 * slot, the entry's three stores come out with the base in a0 and n in a1 where the original has them in a1 and v1,
 * and effect_start's float argument is moved third where the original moves it last.
 * sets a creature on fire (inferred: roles; verified: the branches and stores). Puts out any entry the creature
 * already has in the eight-slot burning table (0x2b5690, BurnEntry, 52 bytes), takes the first free slot (in-use word at +0x30 clear;
 * none free: nothing), marks it in use, stores the creature and an effect count (at least 10: the given count when above 9), and
 * starts that many fire effects of effect id `effect` on the creature, each at the joint named by the next word of
 * creature_burn_joints, keeping the handles in the entry from +0x08. The entry's words are read through an int view
 * (BurnEntry names only +0x00): +0x04 count, +0x08.. handles. */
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
    e = creature_burn_table;
    p = (int *)e + 12;
    i = 0;
    while (*p != 0) {
        i++;
        p += 13;
    }
    if (i == 8)
        return;
    n = count > 9 ? count : 10;
    creature_burn_table[i].in_use = 1;
    creature_burn_table[i].count = n;
    creature_burn_table[i].creature = creature;
    for (j = 0; j < creature_burn_table[i].count; j++)
        creature_burn_table[i].handles[j] = effect_start((Actor *)creature, effect, scale, 0, 1, creature_burn_joints[j]);
}
