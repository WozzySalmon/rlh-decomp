/* shadow_add_spawned 0x153190: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the block
 * pointer inside the kind test keeps its addiu in the loop, and the loop keeps both the index and the slot walk).
 * An actor of kind 5 to 7 with a shadow word takes the first free spawned-shadow slot (75 to 99), recording its
 * shadow byte (the low byte of the kind's block word 14, at actor +0x1a0) and the low half of its serial. */
#include "shadow.h"
#include "actor_kind.h"

void shadow_add_spawned(Actor *actor)
{
    int i;
    ShadowSlot *slot;

    i = SHADOW_SPAWNED_FIRST;
    slot = &shadow_slots[i];
    for (; i < SHADOW_SLOTS; i++, slot++) {
        if ((unsigned int)(actor->kind - KIND_PLAYER) <= 2) {
            int *block = (int *)(ACTOR_DATA(actor));   /* the kind's block; word 14 is the shadow word (shadow.h) */

            if (block[14] != 0 && slot->actor == 0) {
                slot->actor = actor;
                slot->shadow = *(unsigned char *)&block[14];
                slot->serial = actor->serial;
                return;
            }
        }
    }
}
