/* collision_player_probe 0x1a2bc0: UNCHECKED (match_check.py: NO MATCH, 121 words differ, ours 140 words, original 140; the frame, the stack layout, the line setup and the hit-point arithmetic are the original's; what still differs is the scheduling of the back offset (the original stores all three forward components and reloads them for the multiplies) and the register numbers throughout).
 *
 * Probes the world with a vertical line (1 above and 1 below) placed `distance` behind the actor along its forward axis (y zeroed; the attached actor's matrix row at +32 when attached, else the forward at +0x80): rw_world_line_intersect with line_steep_hit_cb keeping the hit fraction in a local (-1 when none); when it is >= 0 the hit point is worked out into locals nothing reads and 1 is returned, else 0 (verified: the words; the stack locals' roles open). The forward axis is read as the attached matrix's `at` row and the line's two ends are copied through one temporary (verified: the original's lwc1/swc1 forms and its ldl/ldr copies through sp+0x50). */
#include "collision.h"
#include "attach.h"
#include "player.h"

int collision_player_probe(Player *p, float distance)
{
    RwV3d back, from, to;
    LineIntersection line;
    RwV3d tmp, hit, hit2, scaled, tp;
    RwV3d *forward;
    RwV3d *pos;
    RwMatrix *m;
    float best;
    float t;

    if (p->actor.attach) {
        m = path_point_position(p->actor.attach);
        from.x = m->at.x;
        forward = &m->at;
    } else {
        from.x = p->actor.forward.x;
        forward = &p->actor.forward;
    }
    from.y = forward->y;
    from.z = forward->z;
    back.y = 0.0f;
    back.x = from.x * -distance;
    back.y = -distance * back.y;
    back.z = from.z * -distance;
    if (p->actor.attach)
        pos = actor_target_position(p->actor.attach);
    else
        pos = &p->actor.pos;
    line.type = 1;
    back.x = back.x + pos->x;
    back.y = back.y + pos->y;
    back.z = back.z + pos->z;
    from.x = back.x;
    from.y = back.y + 1.0f;
    from.z = back.z;
    to.x = back.x;
    to.y = back.y - 1.0f;
    to.z = back.z;
    line.start = tmp = from;
    line.end = tmp = to;
    best = -1.0f;
    rw_world_line_intersect(collision_world, &line, line_steep_hit_cb, &best);
    if (0.0f <= best) {
        t = best;
        scaled.x = (1.0f - t) * from.x;
        scaled.y = (1.0f - t) * from.y;
        scaled.z = (1.0f - t) * from.z;
        tp.x = t * to.x;
        tp.y = t * to.y;
        tp.z = t * to.z;
        hit.x = scaled.x + tp.x;
        hit.y = scaled.y + tp.y;
        hit.z = scaled.z + tp.z;
        hit2.x = hit.x;
        hit2.y = hit.y;
        hit2.z = hit.z;
        best = hit.y - back.y;
        return 1;
    }
    return 0;
}
