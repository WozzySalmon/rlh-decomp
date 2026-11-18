/* camera_set_focus_actor 0x193158: byte for byte the original's (match_check.py: MATCH, 2026-11-16,
 * camera_focus_actor is this file's own gp-relative data (OWN) and the merged old focus is a separate a0 copy of
 * the v0 load (two register pins)).
 * Makes `actor` the camera's focus: the previous one is told (message 0, sender
 * the new one) and remembered, and the focus is reset unless both are type 0x43.
 * Returns 0 when it already was the focus (verified; the meaning of type 0x43 is
 * inferred). camera_focus_previous belongs to camera_targets_reset, so it stays the
 * header's plain AT. */
#include "path.h"

OWN(0x410128, Actor *camera_focus_actor);

int camera_set_focus_actor(Actor *actor)
{
    register Actor *old asm("$2") = camera_focus_actor;   /* nudge: the original loads old into v0 */
    register Actor *previous asm("$4");   /* nudge: the original keeps the merged old in a0 (daddu a0,v0 at the join) */

    if (old == actor)
        return 0;
    if (old) {
        actor_send_message(old, actor, 0, 0, 0);
        old = camera_focus_actor;
    }
    camera_focus_actor = actor;
    previous = old;
    camera_focus_previous = previous;
    if (previous) {
        if (ACTOR_SUBTYPE(actor) == 0x43 && ACTOR_SUBTYPE(previous) == 0x43)
            return 1;
        camera_focus_reset(0);
    }
    return 1;
}
