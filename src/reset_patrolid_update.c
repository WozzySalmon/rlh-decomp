/* reset_patrolid_update 0x102af0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Update of the reset-patrol-id entity: a tail call of scriptent_update_common (verified: disassembly). */
#include "scriptent.h"

void reset_patrolid_update(Actor *actor)
{
    scriptent_update_common(actor);
}
