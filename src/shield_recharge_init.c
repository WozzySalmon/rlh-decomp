/* shield_recharge_init 0x12fe08: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the model from the data block's first word (+0x168) and copies the 16-bit charge at data +0x18 (+0x180) into the
 * 16-bit hit points at actor +0x26c (verified: disassembly; the port's note). */
#include "gameplay.h"

void shield_recharge_init(Actor *actor)
{
    char *d = (char *)actor + 0x168;

    actor_change_model(actor, *(int *)d);
    *(unsigned short *)((char *)actor + 0x26c) = *(unsigned short *)(d + 0x18);
}
