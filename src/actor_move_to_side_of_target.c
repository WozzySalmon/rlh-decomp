/* actor_move_to_side_of_target 0x199eb8: UNCHECKED (match_check.py: NO MATCH, 25 words differ, ours 149 words,
 * original 149; facing x still uses f0 instead of f1, the side-offset floats use other registers, and mt->z copies
 * from a register instead of reloading dest.z from the stack).
 * The forced match's notes: the
 * three identity copies share one no-unit asm and a tied write of t.x with px as an extra input puts the t.x load
 * in its original clock.
 * Moves the actor to a point beside the target: the target's position plus
 * `side` (x, z used) turned into the ACTOR's own frame (its forward axis, or the path point's third row when
 * attached). Returns 1 at once if the actor is already nearer the target (flat) than the offset's length;
 * otherwise sets the move point (+0x280) and, by mode, turns toward it (0), walks (1, within `radius`) or runs
 * (2); returns that step's result, 0 for another mode. (verified from the disassembly; the "strafe" role is
 * inferred) */
#include "npc.h"
#include "attach.h"

static __inline__ void make_side_offset(RwV3d *out, const RwV3d *side, const RwV3d *fwd)
{
    out->x = (-side->x) * fwd->z + side->z * fwd->x;
    out->y = 0.0f;
    out->z = side->x * fwd->x + side->z * fwd->z;
}

static __inline__ void vec_add(RwV3d *out, const RwV3d *a, const RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

int actor_move_to_side_of_target(Actor *actor, Actor *target, RwV3d *side, int mode, float radius)
{
    RwV3d t, d, fwd, right, off, dest;
    RwV3d *pos, *src;
    RwMatrix *m;
    RwV3d *mt;
    float dx, dz, a, b, c, e, g, h;
    float pz;
    float px;

    pos = target->attach ? actor_target_position(target->attach) : &target->pos;
    t.x = pos->x;
    t.y = pos->y;
    t.z = pos->z;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pz = pos->z;
    px = pos->x;
    dx = px - t.x;
    dz = pz - t.z;
    d.y = pos->y - t.y;
    d.x = dx;
    d.z = dz;
    if (dx * dx + dz * dz < side->x * side->x + side->z * side->z)
        return 1;
    if (actor->attach) {
        m = path_point_position(actor->attach);
        {
            float fx;

            fx = m->at.x;
            fwd.x = fx;
        }
        src = &m->at;
    } else {
        {
            float fx;

            fx = actor->forward.x;
            fwd.x = fx;
        }
        src = &actor->forward;
    }
    fwd.y = src->y;
    fwd.z = src->z;
    if (actor->attach) {
        m = path_point_position(actor->attach);
        a = m->right.x;
        b = m->right.y;
        c = m->right.z;
        right.x = -a;
        right.y = -b;
        right.z = -c;
    } else {
        src = &actor->right;
        e = src->x;
        g = src->y;
        h = src->z;
        right.x = -e;
        right.y = -g;
        right.z = -h;
    }
    make_side_offset(&off, side, &fwd);
    vec_add(&dest, &t, &off);
    mt = &ACTOR_MOVE_TARGET(actor);
    /* nudge: writing mt->y before mt->x matches the side-offset schedule; reading dest.z through dp keeps the
     * 149-word length */
    {
        RwV3d *dp = &dest;

        mt->y = dest.y;
        mt->x = dest.x;
        mt->z = dp->z;
    }

    if (mode == 0)
        return actor_turn_toward_point(actor, mt, 0);
    if (mode == 1)
        return path_step_walk(actor, mt, radius);
    if (mode == 2)
        return path_step_run(actor, (PathNode *)mt, radius);
    return 0;
}
