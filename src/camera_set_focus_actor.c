/* camera_set_focus_actor 0x193158: makes `actor` the camera's focus: the
 * previous one is told (message 0, sender the new one) and remembered, and
 * the focus is reset unless both are type 0x43. Returns 0 when it already
 * was the focus (verified; the meaning of type 0x43 is inferred). */
#include "path.h"

int camera_set_focus_actor(Actor *actor)
{
    Actor *old = camera_focus_actor;

    if (old == actor)
        return 0;
    if (old) {
        actor_send_message(old, actor, 0, 0, 0);
        old = camera_focus_actor;
    }
    camera_focus_actor = actor;
    camera_focus_previous = old;
    if (old) {
        if (ACTOR_SUBTYPE(actor) == 0x43 && ACTOR_SUBTYPE(old) == 0x43)
            return 1;
        camera_focus_reset(0);
    }
    return 1;
}
