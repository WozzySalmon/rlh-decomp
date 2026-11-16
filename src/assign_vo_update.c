/* assign_vo_update 0x100648: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Update of the assign-voice-over entity: the common script entity update
 * (verified: a tail call). */
#include "scriptent.h"

void assign_vo_update(Actor *actor)
{
    scriptent_update_common(actor);
}
