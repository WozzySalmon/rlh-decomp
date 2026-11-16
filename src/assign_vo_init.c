/* assign_vo_init 0x100650: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Init of the assign-voice-over entity: the common script entity init, which
 * arms it (verified: a tail call). */
#include "scriptent.h"

void assign_vo_init(Actor *actor)
{
    scriptent_init_common(actor);
}
