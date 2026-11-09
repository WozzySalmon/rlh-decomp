/* biogrowth_init 0x12f840: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the model from the data block's first word; when the block's word at +0x20 is nonzero, sets class_flags (actor +0x104)
 * bit 0x40 (verified: disassembly; roles open). */
#include "gameplay.h"

void biogrowth_init(Actor *actor)
{
    int *d = (int *)((char *)actor + 0x168);

    actor_change_model(actor, d[0]);
    if (d[0x20 / 4])
        actor->class_flags |= 0x40;
}
