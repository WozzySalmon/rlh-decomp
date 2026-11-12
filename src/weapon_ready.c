/* weapon_ready 0x145af0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the waits and the flags are read from the weapon's data block at +0x168, as the original addresses them).
 * 1 when the weapon's wait is over: the alternate
 * fire's (+0x234) when mode_flags has bit 0x80000000 and not bit 0x20000,
 * else the normal one (+0x230). */
#include "weapon.h"

int weapon_ready(Weapon *weapon)
{
    /* The original works from the weapon's data block at actor +0x168
     * (verified: addiu a1,a0,360, then 28/200/204(a1)); include/weapon.h
     * flattens those fields into Weapon, where they are +0x184 (mode_flags),
     * +0x230 (wait) and +0x234 (alt_wait), i.e. +0x1c, +0xc8 and +0xcc of
     * the block. */
    char *data = (char *)weapon + 0x168;

    if ((*(unsigned int *)(data + 0x1c) & 0x80020000) != 0x80000000)
        return *(float *)(data + 0xc8) <= 0.0f;
    else
        return *(float *)(data + 0xcc) <= 0.0f;
}
