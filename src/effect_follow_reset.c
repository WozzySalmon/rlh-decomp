/* effect_follow_reset 0x17c300: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; it returns 0, so
 * level.h now declares it int).
 * Clears the follow-ready flag (verified from the words). */
#include "effect.h"
#include "level.h"

OWN(0x410000, int effect_follow_ready);   /* the follow table is in use (inferred: set by effect_follow_clear) */

int effect_follow_reset(void)
{
    effect_follow_ready = 0;
    return 0;
}
