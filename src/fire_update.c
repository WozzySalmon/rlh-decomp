/* fire_update 0x1b0718: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors are
 * scoped 16-byte locals moved by whole-vector inline helpers and maths.h's inline VU0 ones, and it is built as C++:
 * its sibling scopes share stack slots).
 * One update of a fire. Its triggers (A and B set, C clear) light it for FIRE_LIFETIME seconds (or until they end)
 * and it then burns for FIRE_DURATION, ramping up and down; while burning it can travel along a spline, alarm nearby
 * creatures (message 0x4d) and send message 10 (burn) to the actors of its classes in its radius or region, as many
 * as its strength allows. A fire that is out and was a timed one deletes itself (verified from the disassembly; the
 * meaning of the messages is inferred). */
#define BUILT_AS_CXX
#include "fire.h"
#include "actor_update.h"
#include "camera_track.h"
#include "container.h"
#include "creature.h"
#include "gameplay.h"
#include "maths.h"
#include "scene_mgr.h"

#define TICK 0.033333335f     /* 1/30 s (verified: 0x3d088889) */
#define EPS 1e-6              /* a double (verified: 0x3eb0c6f7a0b5ed8d) */

/* The fire's fields come from fire.h's FIRE_ macros. d is the actor's data block; the macros
 * reach it through the owning actor, and GCC reads the fields off d's base (verified: this file matches). */
#define F(field) FIRE_##field(DATA_OWNER(Actor, d))

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } PaddedVec;

/* the point an attached actor is drawn at, else its own position */
static __inline__ RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The timed fire's end of life: the burn time runs down (or starts again at the duration when the fire was just lit) and the flags become 9 while any is left, else 0. */
static __inline__ void fire_burn_down(char *d)
{
    if ((double)F(DURATION) > EPS) {
        if (F(FLAGS) & 2)
            F(BURN_TIME) = F(DURATION);
        else
            F(BURN_TIME) = F(BURN_TIME) - TICK;
        if ((double)F(BURN_TIME) > EPS)
            F(FLAGS) = 9;
        else
            F(FLAGS) = 0;
    } else {
        F(FLAGS) = 0;
    }
}

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void copy_all(RwV3d *dst, RwV3d *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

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

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* o = p + v x k. */
static __inline__ void point_along(RwV3d *o, RwV3d *p, RwV3d *v, float k)
{
    RwV3d d;

    scale_vec3(&d, v, k);
    add_vec3(o, p, &d);
}

/* o = v x k + w. */
static __inline__ void scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(o, &p, w);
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

void fire_update(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    int was_burning = F(FLAGS) & 1;
    Actor *other;

    if (trigger_get(F(TRIGGER_A)) && trigger_get(F(TRIGGER_B)) && !trigger_get(F(TRIGGER_C))) {
        if (F(LIFETIME) > 0.0f) {
            if (!was_burning)
                F(TIMER) = F(LIFETIME);
            else
                F(TIMER) = F(TIMER) - TICK;
            if (F(TIMER) > 0.0f)
                F(FLAGS) = 3;
            else
                fire_burn_down(d);
        } else {
            F(FLAGS) = 3;
        }
        if ((double)F(RAMP_UP) > EPS) {
            float t = F(BURN_TIME) + TICK;

            if (t < F(RAMP_UP) && !(F(FLAGS) & 8)) {
                F(FLAGS) |= 4;
                F(BURN_TIME) = t;
            }
        }
    } else {
        fire_burn_down(d);
    }

    if (F(FLAGS) & 1) {
        /* travel along the spline */
        if (F(SPLINE)) {
            PaddedVec pos;
            PaddedVec dir;
            PaddedVec ahead;

            copy_vec3(&pos.v, position_of(actor));
            if (actor->attach)
                copy_vec3(&dir.v, &((RwMatrix *)path_point_position(actor->attach))->at);
            else
                copy_vec3(&dir.v, &actor->forward);
            point_along(&ahead.v, &pos.v, &dir.v, F(SPEED) * TICK);
            F(RAMP) = path_spline_nearest(&pos.v, &ahead.v, F(SPLINE), &dir.v, 0.0f, F(RAMP));
            vec3_normalize_inline(&dir.v);
            {
                RwMatrix m;

                matrix_from_direction(&m, &dir.v);
                copy_vec3(&actor->right, &m.right);
                actor->flags |= ACTOR_MOVED;
                copy_vec3(&actor->up, &m.up);
                copy_vec3(&actor->forward, &m.at);
                copy_vec3(&actor->pos, &pos.v);
            }
        }

        /* alarm the creatures near it */
        if (F(ALARM_RADIUS) > 0.0f) {
            PaddedVec centre;
            ActorQuery query;
            float alarm;
            Actor *near;

            copy_vec3(&centre.v, position_of(actor));
            actor_query_init_ret(&query, (int)actor, &centre.v, F(ALARM_RADIUS), 0.0f);
            actor_query_set_filter(&query, 4);
            alarm = F(ALARM_RADIUS);
            while ((near = actor_query_iterate(&query)) != 0)
                actor_send_message(near, actor, 0x4d, (int)&alarm, 0);
        }

        /* burn the actors in its radius or region */
        if (F(HEAT_RADIUS) > 0.0f || (F(REGION) && F(CLASS_MASK) > 0)) {
            PaddedVec centre;
            ActorQuery query;
            CreatureHit message;
            float radius;
            float strength;
            Actor *other;

            if (F(REGION)) {
                copy_vec3(&centre.v, &F(REGION_CENTRE));
                radius = F(REGION_RADIUS);
            } else {
                copy_vec3(&centre.v, position_of(actor));
                radius = F(HEAT_RADIUS);
            }
            actor_query_init_ret(&query, (int)actor, &centre.v, radius, 0.0f);
            actor_query_set_options(&query, 1);
            strength = (float)F(BURN_COUNT);
            if (F(FLAGS) & 4)
                strength *= F(BURN_TIME) / F(RAMP_UP);
            else if (F(FLAGS) & 8)
                strength *= F(BURN_TIME) / F(DURATION);
            message.damage = (int)(strength + 0.5f);
            message.type = F(BURN_VALUE);
            message.joint = 0;
            actor_query_set_filter(&query, F(CLASS_MASK) & 8 ? (F(CLASS_MASK) & 7) | 0x80 : F(CLASS_MASK) & 7);
            while (message.damage > 0 && (other = actor_query_iterate(&query)) != 0) {
                PaddedVec target;
                int hit;

                copy_vec3(&target.v, position_of(other));
                if (F(REGION)) {
                    hit = region_contains_point(&target.v, other->height + other->height, F(REGION));
                } else {
                    float h = other->height;

                    if (target.v.y < centre.v.y) {
                        if (target.v.y + h < centre.v.y)
                            target.v.y += h;
                        else
                            target.v.y = centre.v.y;
                    }
                    hit = point_distance(&centre.v, &target.v) < radius;
                }
                if (hit) {
                    actor_send_message(other, actor, 10, (int)&message, 0);
                    if (F(ALARM_RADIUS) <= 0.0f)
                        actor_send_message(other, actor, 0x4d, (int)&radius, 0);
                }
            }
        }
    } else if (was_burning && F(LIFETIME) != 0.0f) {
        actor_delete(actor);
    }
}
