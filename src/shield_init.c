/* shield_init 0x130080: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears data +0x30 and +0x34 and sets +0x2c (the current strength, 0x194) from +0x18 (the maximum, 0x180) (verified:
 * disassembly; the roles are inferred from the port's note). */
#include "gameplay.h"

void shield_init(Actor *actor)
{
    char *d = (char *)actor + 0x168;

    *(int *)(d + 0x34) = 0;
    *(int *)(d + 0x2c) = *(int *)(d + 0x18);
    *(int *)(d + 0x30) = 0;
}
