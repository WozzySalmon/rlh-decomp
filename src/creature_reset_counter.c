/* creature_reset_counter 0x11e558: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets the live-creature
 * count to zero (verified: one store of zero to gp-24036 = 0x41118c, this file's own gp-relative word). */
#include "rlh.h"

OWN(0x41118c, int creature_live_count);

void creature_reset_counter(void)
{
    creature_live_count = 0;
}
