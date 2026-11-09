/* goal_update 0x101ff8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Update of the goal entity: a tail call of scriptent_update_common (verified: disassembly). */
#include "scriptent.h"

void goal_update(Actor *actor)
{
    scriptent_update_common(actor);
}
