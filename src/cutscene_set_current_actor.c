/* cutscene_set_current_actor 0x161898: Remembers the actor now speaking. */
#include "cutscene.h"

void cutscene_set_current_actor(void *actor)
{
    cutscene_current_actor = actor;
}
