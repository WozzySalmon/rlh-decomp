/* body_radius 0x1a2a18: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The collision radius of an actor: for the player 0.4 while the chase camera has a side, else 0.375 or, from a
 * reply of 1.0 or more to message 57, 0.45 + 0.2 * (reply - 1.0); for any other actor the radius of its body
 * (+0x50) or, with none, its bounding radius. */
#include "collision.h"
#include "actor_kind.h"
#include "screenfx.h"
#include "creature.h"

float body_radius(Actor *actor)
{
    float reply;

    if (actor->kind == KIND_PLAYER) {
        if (stick_frame_side > 0)
            return 0.4f;
        reply = 0.0f;
        actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&reply, 0);
        if (reply < 1.0f)
            return 0.375f;
        return (reply - 1.0f) * 0.2f + 0.45f;
    }
    if (actor->body)
        return ((Body *)actor->body)->radius;
    return actor->bounding_radius;
}

/* line_any_hit_cb 0x1a2ae0 (no export entry: in body_radius' range): a line-test callback that notes a hit in
 * *data and stops at the first one (verified from the words). */
void *line_any_hit_cb(void *intersection, void *sector, void *triangle, float distance, int *data)
{
    *data = 1;
    return 0;
}
