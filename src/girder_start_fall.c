/* girder_start_fall 0x1b31d8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the negated
 * vector is filled through a three-float helper (the original batches the loads, negates, then stores), the scaled
 * vector goes through pos and is copied to the record through a pointer, each attach arm has its own negation with
 * the else arm's base built for two loads, the pivot's zeros are a value in a register rather than a literal, the
 * second asin's argument reuses d (d = d + drop) between the two calls, and the 64-byte matrix copy goes through
 * an 8-aligned twin of RwMatrix).
 * Takes the next of 4 fall slots for the girder
 * and works out its fall: the drop from joint 3 to the floor (at most 5), the
 * number of updates it takes (sqrt(2 x drop / 9.8066) x 15 + 0.5) and the two
 * turn rates (80 / steps about y, the change of asin over the drop about z).
 * Verified: the fields it writes and the two attach ternaries. */
#include "girder.h"
#include "maths.h"
#include "system.h"
#include "collision.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so the copy is ld/sd pairs as in
 * the original. */
typedef struct {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

/* Three floats into a vector: the original computes all three first and stores
 * them after (the loads are batched, then the negations, as its code shows). */
static __inline__ void set3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The original's own global, reached gp-relative. */
OWN(0x410440, int girder_next_slot);

void girder_start_fall(Actor *actor)
{
    GirderFall *f = &girder_falls[girder_next_slot];
    RwV3d pos, neg, *p, *q, *v, *z, *s, *dst;
    AlignedMatrix *m;
    float drop, d, root, a0, a1, zero;
    int steps;

    GIRDER_SLOT(actor) = girder_next_slot;
    /* Each arm negates a pointer's vector (the attach point's matrix's first
     * row when attached, else the actor's own right axis): the original reads
     * the else arm through a base it builds for two of the three loads. */
    if (actor->attach) {
        p = path_point_position(actor->attach);
        set3(&neg, -p->x, -p->y, -p->z);
    } else {
        v = &actor->right;
        set3(&neg, -v->x, -v->y, -v->z);
    }
    /* The original scales through pos (its three stores land in pos's slot)
     * and copies them to the record through a base it builds (x folded). */
    pos.x = neg.x * 0.0f;
    pos.y = neg.y * 0.0f;
    pos.z = neg.z * 0.0f;
    z = &f->zero_scaled;
    z->x = pos.x;
    z->y = pos.y;
    z->z = pos.z;

    q = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = q->x;
    pos.y = q->y;
    pos.z = q->z;
    f->floor_height = collision_floor_height_below(&pos, 0, 10.0f);
    actor_joint_world_position(actor, 2, &f->joint2);
    actor_joint_world_position(actor, 3, &f->joint3);

    drop = f->joint3.y - f->floor_height;
    /* A zero that is a value, not a literal: the original stores it with swc1
     * from a register. Its source order is y, z, x, which is the order the
     * original's stores come out in (x, z, y with y in the branch's slot). */
    zero = 0.0f;
    f->pivot.y = zero;
    f->pivot.z = 2.5f;
    f->pivot.x = zero;
    if (5.0f < drop)
        drop = 5.0f;
    root = vu0_sqrt((drop + drop) / 9.8066f);
    d = f->joint2.y - f->joint3.y;
    steps = (int)(root * 0.5f * 30.0f + 0.5f);
    f->steps = steps;
    f->turn_y = 80.0f / (float)steps;
    a0 = asinf(d / 5.0f);
    d = d + drop;                    /* the original reuses d for the sum */
    a1 = asinf(d / 5.0f);
    f->turn_z = (a1 - a0) * 57.295776f * 1.3f / (float)f->steps;

    m = actor->attach ? (AlignedMatrix *)path_point_position(actor->attach) : (AlignedMatrix *)&actor->right;
    *(AlignedMatrix *)&f->start_matrix = *m;
    s = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    dst = &f->start_position;
    dst->x = s->x;
    dst->y = s->y;
    dst->z = s->z;
    girder_next_slot = (girder_next_slot + 1) % 4;
}
