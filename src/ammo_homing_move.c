/* ammo_homing_move 0x14c760: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and it is built as C++).
 * The step of a homing projectile (flag 0x1000), by its phase (actor +0x270, AMMO_ACTOR_0X270; the
 * `ammo_homing_phase` below). Writes the step (a position delta) to `out`; returns `out` (verified: v0). Position
 * and heading (forward axis, attach matrix row +0x20 or the actor's own) are taken first. Phases (verified from the
 * words, meanings inferred):  0 approach: steer at the tangent point AMMO_AIM_POINT (the point heading + 10 x
 * forward leads to), step = unit direction x speed / 30, turning the model when flag 0x100; once the point is within
 * 1 unit in x and z, phase 1.  1 circle the homing target (record +0x94) at the average of its radius floats (+0x14,
 * +0x18) on its centre, height from +0x1c, +0x20; then, if the real target (AMMO_TARGET) is within 30 degrees ahead
 * (cos 0.866) and the line to it is clear of the world, phase 2 and the closest distance resets.  2 attack:
 * ammo_steer_to_target's step; within 15 units and heading within 0.999 of the target (cos, the original's
 * 0x3f7fbe77 at 0x14ce94), phase 3; and while it is closing keeps the closest distance, ending its life (life_frames
 * = 0) once within the record's blast_inner and receding.  3 dive: speed grows by 1/30 of itself per update, straight along
 * the heading; the same closest-distance end test. Other values leave the step unset. */
#define BUILT_AS_CXX
#include "ammo.h"
#include "attach.h"
#include "collision.h"
#include "maths.h"
#include "system.h"
#include "world.h"

OWN(0x40f8cc, float homing_closest_distance);   /* the least distance to the target seen so far by phases 2 and 3; phase 1 resets it to 1e37 (verified) */

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The homing target's data block, only the words this function reads: a ring to fly round. */
typedef struct RingData {
    char unknown_00[0x14];       /* +0x00 the head of the ring actor's record; the homing code does not read it
                                  * (verified) */
    float inner;                 /* +0x14 */
    float outer;                 /* +0x18 */
    float low;                   /* +0x1c */
    float high;                  /* +0x20 */
} RingData;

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

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* o = v x k, worked out in a vector of its own. */
static __inline__ void set_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    copy_vec3(o, &p);
}

static __inline__ void div_vec3(RwV3d *v, float k)
{
    float x = v->x / k;
    float y = v->y / k;
    float z = v->z / k;

    v->x = x;
    v->y = y;
    v->z = z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

RwV3d *ammo_homing_move(RwV3d *out, Actor *ammo)
{
    AmmoRecord *r = &((Ammo *)ammo)->r;
    PaddedVec pos;
    PaddedVec fwd;
    PaddedVec step;

    copy_vec3(&pos.v, ammo->attach ? actor_target_position(ammo->attach) : &ammo->pos);
    if (ammo->attach)
        copy_vec3(&fwd.v, &((RwMatrix *)path_point_position(ammo->attach))->at);
    else
        copy_vec3(&fwd.v, &ammo->forward);
    switch (AMMO_ACTOR_0X270(ammo)) {
    case 0: {
        PaddedVec d;
        PaddedVec dir;

        sub_vec3(&d.v, &AMMO_AIM_POINT(ammo), &pos.v);
        {
            PaddedVec p;

            scale_vec3(&p.v, &fwd.v, 10.0f);
            add_vec3(&dir.v, &p.v, &d.v);
        }
        vec3_normalize_inline(&dir.v);
        set_scaled(&step.v, &dir.v, r->speed * (1.0f / 30.0f));
        if (r->flags & 0x100)
            weapon_orient_to_direction(ammo, &dir.v);
        if (__builtin_fabsf(d.v.x) < 1.0f && __builtin_fabsf(d.v.z) < 1.0f)
            AMMO_ACTOR_0X270(ammo) = 1;
        break;
    }
    case 1: {
        RingData *ring = (RingData *)ACTOR_DATA(r->homing_target);
        PaddedVec centre;
        PaddedVec d;
        float k;
        float length;
        float radius;

        copy_vec3(&centre.v, r->homing_target->attach ? actor_target_position(r->homing_target->attach) : &r->homing_target->pos);
        centre.v.y += (ring->high + ring->low) * 0.5f;
        k = r->speed * (1.0f / 30.0f);
        scale_vec3(&step.v, &fwd.v, k);
        {
            PaddedVec ahead;

            add_vec3(&ahead.v, &pos.v, &step.v);
            d.v.x = centre.v.x - ahead.v.x;
            d.v.y = 0.0f;
            d.v.z = centre.v.z - ahead.v.z;
        }
        length = vec3_length_inline(&d.v);
        radius = (ring->inner + ring->outer) * 0.5f;
        if (radius < length) {
            PaddedVec spot;
            PaddedVec way;
            float ratio = length / radius;

            set_vec3(&spot.v, centre.v.x + ratio * d.v.x, centre.v.y + ratio * d.v.y, centre.v.z + ratio * d.v.z);
            sub_vec3(&way.v, &spot.v, &pos.v);
            vec3_normalize_inline(&way.v);
            {
                PaddedVec dir;

                {
                    PaddedVec p;

                    scale_vec3(&p.v, &fwd.v, 20.0f);
                    add_vec3(&dir.v, &p.v, &way.v);
                }
                dir.v.y = 0.0f;
                vec3_normalize_inline(&dir.v);
                set_scaled(&step.v, &dir.v, k);
                if (r->flags & 0x100)
                    weapon_orient_to_direction(ammo, &dir.v);
            }
        }
        if (AMMO_TARGET(ammo)) {
            PaddedVec aim;
            PaddedVec dir;

            actor_send_message(AMMO_TARGET(ammo), ammo, MSG_AIM_POINT, (int)&aim, 0);
            dir.v.x = aim.v.x - pos.v.x;
            dir.v.y = 0.0f;
            dir.v.z = aim.v.z - pos.v.z;
            vec3_normalize_inline(&dir.v);
            if (fwd.v.x * dir.v.x + fwd.v.y * dir.v.y + fwd.v.z * dir.v.z > 0.866f) {
                if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &pos.v, &aim.v)) {
                    AMMO_ACTOR_0X270(ammo) = 2;
                    homing_closest_distance = 1e37f;
                }
            }
        }
        break;
    }
    case 2: {
        PaddedVec aim;
        PaddedVec dir;
        float distance;

        ammo_steer_to_target(&aim.v, ammo);
        copy_vec3(&step.v, &aim.v);
        actor_send_message(AMMO_TARGET(ammo), ammo, MSG_AIM_POINT, (int)&aim, 0);
        sub_vec3(&dir.v, &aim.v, &pos.v);
        distance = point_distance(&aim.v, &pos.v);
        div_vec3(&dir.v, distance);
        {
            PaddedVec f;

            if (ammo->attach)
                copy_vec3(&f.v, &((RwMatrix *)path_point_position(ammo->attach))->at);
            else
                copy_vec3(&f.v, &ammo->forward);
            if (distance < 15.0f && dir.v.x * f.v.x + dir.v.y * f.v.y + dir.v.z * f.v.z > 0.999f)
                AMMO_ACTOR_0X270(ammo) = 3;
        }
        if (distance < r->blast_inner && homing_closest_distance < distance)
            r->life_frames = 0;
        else
            homing_closest_distance = distance;
        break;
    }
    case 3: {
        float k = r->speed * (1.0f / 30.0f);

        set_scaled(&step.v, &fwd.v, k);
        r->speed += k;
        {
            PaddedVec aim;
            PaddedVec dir;
            float distance;

            actor_send_message(AMMO_TARGET(ammo), ammo, MSG_AIM_POINT, (int)&aim, 0);
            sub_vec3(&dir.v, &aim.v, &pos.v);
            distance = point_distance(&aim.v, &pos.v);
            if (distance < r->blast_inner && homing_closest_distance < distance)
                r->life_frames = 0;
            else
                homing_closest_distance = distance;
        }
        break;
    }
    }
    copy_vec3(out, &step.v);
    return out;
}
