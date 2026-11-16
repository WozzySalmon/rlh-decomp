/* decal_clear 0x1deb80: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the decal pool (verified). */
#include "decal.h"
#include "system.h"

void decal_clear(void)
{
    memset(decal_slots, 0, sizeof(decal_slots));
}
