/* creature_ignite 0x11ca18: UNCHECKED (match_check.py: NO MATCH, 36 words differ, ours 92 words, original 92; the
 * free-slot search now has the original's unbounded pointer walk, but ours keeps the table's base in s4 and the
 * count in s5 where the original has the table's high half in s5 and the count in s4 (ours keeps the full address,
 * the original only the `lui` half and adds the low half per use), so the slot search and the store block use the
 * other registers and the handle store folds the +8 into the base where the original keeps it as the store's
 * displacement).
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
    int *words;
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
    words = (int *)&creature_burn_table[i];
    words[12] = 1;
    words[1] = n;
    creature_burn_table[i].creature = creature;
    for (j = 0; j < ((int *)&creature_burn_table[i])[1]; j++)
        ((int *)&creature_burn_table[i])[2 + j] = effect_start((Actor *)creature, effect, scale, 0, 1, creature_burn_joints[j]);
}
