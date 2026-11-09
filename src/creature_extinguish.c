/* creature_extinguish 0x11c9a0: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 29 words, original 30; the original indexes the effect array each pass with a second register for the base and no strength reduction, and stores the three clears in the order word 0, word 12, word 1; ours steps a pointer). Puts out a burning-table entry (BurnEntry,
 * 52 bytes): stops each of its fire effects, then clears the creature, the in-use flag and the effect count. The words are read
 * through an int view because BurnEntry names only +0x00: +0x04 the effect count, +0x08.. the effect handles, +0x30 the in-use flag
 * (verified from the loop and the stores; roles inferred). */
#include "creature.h"
#include "effect.h"

void creature_extinguish(void *entry)
{
    int *words = (int *)entry;
    int i;

    for (i = 0; i < words[1]; i++)
        effect_stop(words[2 + i], 0);
    words[1] = words[12] = words[0] = 0;
}
