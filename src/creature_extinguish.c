/* creature_extinguish 0x11c9a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 *
 * Puts out a burning-table entry (BurnEntry, 52 bytes): stops each of its fire effects, then clears the
 * creature, the in-use flag and the effect count. The words are read through an int view because BurnEntry
 * names only +0x00: +0x04 the effect count, +0x08.. the effect handles, +0x30 the in-use flag (verified
 * from the loop's count load and the three stores; roles inferred). The original recomputes a handle's
 * address from the base every pass (sll + addu, no strength reduction), so the byte base is taken afresh
 * in the loop and the index is scaled in the source (inferred from the words). The three clears land as
 * words 0, 12 and 1 in the original; the order below is the source order that produces them. */
#include "creature.h"
#include "effect.h"

void creature_extinguish(void *entry)
{
    int *words = (int *)entry;
    int i;

    for (i = 0; i < words[1]; i++) {
        char *handles = (char *)entry + 8;
        effect_stop(*(int *)(handles + (i << 2)), 0);
    }
    words[12] = 0;
    words[1] = 0;
    words[0] = 0;
}
