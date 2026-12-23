/* actor_hit_side 0x1a3b40: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing vector
 * is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x lands in
 * $f1)).
 * Which side of the actor the point `from` is on: hit_side with the actor's position, its facing axis, its right
 * axis negated, and the two-way flag. An attached actor uses the attachment's position and matrix (at and right
 * rows) instead of its own forward (+0x80) and right (+0x60) (verified). */
#include "player.h"
#include "creature.h"
#include "attach.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int actor_hit_side(Actor *actor, RwV3d *from, int two_way)
{
    RwV3d facing, side;
    RwV3d *pos, *src;
    RwMatrix *m;
    float a, b, c, d, e, f;

    if (actor->attach)
        pos = actor_target_position(actor->attach);
    else
        pos = &actor->pos;
    if (actor->attach)
        copy_vec3(&facing, &((RwMatrix *)path_point_position(actor->attach))->at);
    else
        copy_vec3(&facing, &actor->forward);
    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        a = m->right.x;
        b = m->right.y;
        c = m->right.z;
        side.x = -a;
        side.y = -b;
        side.z = -c;
    } else {
        src = &actor->right;
        d = src->x;
        e = src->y;
        f = src->z;
        side.x = -d;
        side.y = -e;
        side.z = -f;
    }
    return hit_side(pos, &facing, &side, from, two_way);
}
