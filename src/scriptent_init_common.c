/* scriptent_init_common 0x102900: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Common init of the script entities: sets the state (actor +0x270) to SCRIPTENT_READY (verified: disassembly). */
#include "scriptent.h"

void scriptent_init_common(Actor *actor)
{
    ACTOR_STATE(actor) = SCRIPTENT_READY;
}
