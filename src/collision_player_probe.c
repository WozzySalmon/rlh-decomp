/* collision_player_probe 0x1a2bc0: UNCHECKED (match_check.py: NO MATCH, 133 words differ, ours 127 words, original 140; a first translation: frame 240 against 224, the stack temporaries are laid out differently and the copies of the start and end points are done through an extra temporary in the original).
 *
 * Probes the world with a vertical line (1 above and 1 below) placed `distance` behind the actor along its forward axis (y zeroed; the attached actor's matrix row at +32 when attached, else the forward at +0x80): rw_world_line_intersect with line_steep_hit_cb keeping the hit fraction in a local (-1 when none); when it is >= 0 the hit point is worked out into locals nothing reads and 1 is returned, else 0 (verified: the words; the stack locals' roles open). */
#include "collision.h"
#include "attach.h"
#include "player.h"

int collision_player_probe(Player *p, float distance)
{
    RwV3d back, dir, low, tmp;
    RwV3d scaled, hit_point, hit_point2, from, to;
    LineIntersection line;
    RwV3d *forward;
    RwV3d *pos;
    float best;
    float t;

    if (p->actor.attach)
        forward = (RwV3d *)((char *)path_point_position(p->actor.attach) + 32);
    else
        forward = &p->actor.forward;
    dir.x = forward->x;
    dir.y = forward->y;
    dir.z = forward->z;
    back.y = 0.0f;
    back.x = dir.x * -distance;
    back.y = -distance * back.y;
    back.z = dir.z * -distance;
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
    line.start = from;
    line.end = to;
    best = -1.0f;
    rw_world_line_intersect(collision_world, &line, line_steep_hit_cb, &best);
    if (0.0f <= best) {
        t = best;
        scaled.x = (1.0f - t) * from.x;
        scaled.y = (1.0f - t) * from.y;
        scaled.z = (1.0f - t) * from.z;
        hit_point.x = scaled.x + t * to.x;
        hit_point.y = scaled.y + t * to.y;
        hit_point.z = scaled.z + t * to.z;
        hit_point2 = hit_point;
        best = hit_point.y - back.y;
        return 1;
    }
    return 0;
}
