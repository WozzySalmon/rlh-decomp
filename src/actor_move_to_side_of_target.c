/* actor_move_to_side_of_target 0x199eb8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its
 * frame is scoped 16-byte vectors with inline helpers; the actor's left is worked out and not used).
 * The forced match's notes: the three identity copies share one no-unit asm and a tied write of t.x with px as an
 * extra input puts the t.x load in its original clock. Moves the actor to a point beside the target: the target's
 * position plus `side` (x, z used) turned into the ACTOR's own frame (its forward axis, or the path point's third
 * row when attached). Returns 1 at once if the actor is already nearer the target (flat) than the offset's length;
 * otherwise sets the move point (+0x280) and, by mode, turns toward it (0), walks (1, within `radius`) or runs (2);
 * returns that step's result, 0 for another mode. (verified from the disassembly; the "strafe" role is inferred) */
#include "npc.h"
#include "attach.h"

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* o = the direction to the actor's left: its right row (or that of what it is attached to) turned round. */
static __inline__ void actor_left(RwV3d *o, Actor *a)
{
    if (a->attach)
        neg_vec3(o, (RwV3d *)path_point_position(a->attach));
    else
        neg_vec3(o, &a->right);
}

int actor_move_to_side_of_target(Actor *actor, Actor *target, RwV3d *side, int mode, float radius)
{
    PaddedVec there;
    PaddedVec d;

    copy_vec3(&there.v, POSITION(target));
    sub_vec3(&d.v, POSITION(actor), &there.v);
    if (d.v.x * d.v.x + d.v.z * d.v.z < side->x * side->x + side->z * side->z)
        return 1;
    {
        PaddedVec forward;
        PaddedVec left;
        PaddedVec off;
        PaddedVec to;

        actor_forward(&forward.v, actor);
        actor_left(&left.v, actor);
        set_vec3(&off.v, -side->x * forward.v.z + side->z * forward.v.x, 0.0f, side->x * forward.v.x + side->z * forward.v.z);
        add_vec3(&to.v, &there.v, &off.v);
        copy_vec3(&ACTOR_MOVE_TARGET(actor), &to.v);
    }
    if (mode == 0)
        return actor_turn_toward_point(actor, &ACTOR_MOVE_TARGET(actor), 0);
    if (mode == 1)
        return path_step_walk(actor, &ACTOR_MOVE_TARGET(actor), radius);
    if (mode == 2)
        return path_step_run(actor, (PathNode *)&ACTOR_MOVE_TARGET(actor), radius);
    return 0;
}
