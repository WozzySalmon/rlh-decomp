/* camera_set_focus_actor 0x193158: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C:
 * camera_focus_actor is this file's own gp-relative data (OWN), and it is read again at each use, the previous
 * focus taken from it after the message; it was a forced match before, with the first read held in a pinned
 * local and its copy in a second pin).
 * Makes `actor` the camera's focus: the previous one is told (message 0, sender
 * the new one) and remembered, and the focus is reset unless both are type 0x43.
 * Returns 0 when it already was the focus (verified; the meaning of type 0x43 is
 * inferred). camera_focus_previous belongs to camera_targets_reset, so it stays the
 * header's plain AT. */
#include "path.h"

OWN(0x410128, Actor *camera_focus_actor);

int camera_set_focus_actor(Actor *actor)
{
    Actor *previous;

    if (camera_focus_actor == actor)
        return 0;
    if (camera_focus_actor)
        actor_send_message(camera_focus_actor, actor, 0, 0, 0);
    previous = camera_focus_actor;
    camera_focus_actor = actor;
    camera_focus_previous = previous;
    if (previous) {
        if (ACTOR_SUBTYPE(actor) == 0x43 && ACTOR_SUBTYPE(previous) == 0x43)
            return 1;
        camera_focus_reset(0);
    }
    return 1;
}
