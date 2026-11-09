/* boss5c_mark 0x10f2c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets bit 4 of the actor's flags2 (+0xc) (verified). */
#include "creature_update.h"

void boss5c_mark(Creature *creature)
{
    creature->flags2 |= 4;
}
