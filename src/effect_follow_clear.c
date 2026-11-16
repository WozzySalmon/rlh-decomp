/* effect_follow_clear 0x17c2c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; it returns 0, so
 * level.h now declares it int).
 * Clears the follow table (64 entries of 16 bytes) and sets the follow-ready flag (verified from the words; roles
 * inferred). */
#include "effect.h"
#include "level.h"

OWN(0x410000, int effect_follow_ready);   /* the follow table is in use (inferred: set here, cleared by effect_follow_reset) */

int effect_follow_clear(void)
{
    memset(effect_follow, 0, sizeof(effect_follow));
    effect_follow_ready = 1;
    return 0;
}
