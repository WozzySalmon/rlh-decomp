/* cutscene_set_current_actor 0x161898: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Remembers the actor now speaking. */
#include "cutscene.h"

void cutscene_set_current_actor(void *actor)
{
    cutscene_current_actor = actor;
}
