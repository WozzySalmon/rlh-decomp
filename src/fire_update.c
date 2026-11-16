/* fire_update 0x1b0718: one update of a fire. Its triggers (A and B set, C clear) light it for FIRE_LIFETIME
 * seconds (or until they end) and it then burns for FIRE_DURATION, ramping up and down; while burning it can
 * travel along a spline, alarm nearby creatures (message 0x4d) and send message 10 (burn) to the actors of its
 * classes in its radius or region, as many as its strength allows. A fire that is out and was a timed one deletes
 * itself (verified from the disassembly; the meaning of the messages is inferred). */
#include "fire.h"
#include "actor_update.h"
#include "camera_track.h"
#include "container.h"
#include "gameplay.h"
#include "maths.h"
#include "scene_mgr.h"

#define TICK 0.033333335f     /* 1/30 s (verified: 0x3d088889) */
#define EPS 1e-6              /* a double (verified: 0x3eb0c6f7a0b5ed8d) */

/* the unit vector of *v on VU0 (lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq; verified) */
static void vu0_normalize(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

/* the distance from a to b on VU0 (as vu0_distance in maths.h) */
static RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The timed fire's end of life: the burn time runs down (or starts again at the duration when the fire was just lit) and the flags become 9 while any is left, else 0. */
static void fire_burn_down(Actor *actor)
{
    if (!((double)FIRE_DURATION(actor) > EPS)) {
        FIRE_FLAGS(actor) = 0;
        return;
    }
    if (FIRE_FLAGS(actor) & 2)
        FIRE_BURN_TIME(actor) = FIRE_DURATION(actor);
    else
        FIRE_BURN_TIME(actor) = FIRE_BURN_TIME(actor) - TICK;
    if ((double)FIRE_BURN_TIME(actor) > EPS)
        FIRE_FLAGS(actor) = 9;
    else
        FIRE_FLAGS(actor) = 0;
}

void fire_update(Actor *actor)
{
    int was_burning = FIRE_FLAGS(actor) & 1;
    ActorQuery query;
    RwV3d centre;
    float radius, alarm;
    int message[3];
    Actor *other;

    if (trigger_get(FIRE_TRIGGER_A(actor)) && trigger_get(FIRE_TRIGGER_B(actor)) && !trigger_get(FIRE_TRIGGER_C(actor))) {
        if (FIRE_LIFETIME(actor) > 0.0f) {
            if (!was_burning)
                FIRE_TIMER(actor) = FIRE_LIFETIME(actor);
            else
                FIRE_TIMER(actor) = FIRE_TIMER(actor) - TICK;
            if (FIRE_TIMER(actor) > 0.0f)
                FIRE_FLAGS(actor) = 3;
            else
                fire_burn_down(actor);
        } else {
            FIRE_FLAGS(actor) = 3;
        }
        if ((double)FIRE_RAMP_UP(actor) > EPS) {
            float t = FIRE_BURN_TIME(actor) + TICK;

            if (t < FIRE_RAMP_UP(actor) && !(FIRE_FLAGS(actor) & 8)) {
                FIRE_FLAGS(actor) |= 4;
                FIRE_BURN_TIME(actor) = t;
            }
        }
    } else {
        fire_burn_down(actor);
    }

    if (!(FIRE_FLAGS(actor) & 1)) {
        if (was_burning && FIRE_LIFETIME(actor) != 0.0f)
            actor_delete(actor);
        return;
    }

    /* travel along the spline */
    if (FIRE_SPLINE(actor)) {
        RwV3d pos, dir, ahead, unit;
        RwMatrix m;
        float step;

        pos = *position_of(actor);
        if (actor->attach)
            dir = *(RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        else
            dir = actor->forward;
        step = FIRE_SPEED(actor) * TICK;
        unit.x = step * dir.x;
        unit.y = step * dir.y;
        unit.z = step * dir.z;
        ahead.x = pos.x + unit.x;
        ahead.y = pos.y + unit.y;
        ahead.z = pos.z + unit.z;
        FIRE_RAMP(actor) = path_spline_nearest(&pos, &ahead, FIRE_SPLINE(actor), &dir, 0.0f, FIRE_RAMP(actor));
        unit = dir;
        vu0_normalize(&unit);
        dir = unit;
        matrix_from_direction(&m, &dir);
        actor->right = m.right;
        actor->flags |= ACTOR_MOVED;
        actor->up = m.up;
        actor->forward = m.at;
        actor->pos = pos;
    }

    /* alarm the creatures near it */
    if (FIRE_ALARM_RADIUS(actor) > 0.0f) {
        centre = *position_of(actor);
        actor_query_init_ret(&query, (int)actor, &centre, FIRE_ALARM_RADIUS(actor), 0.0f);
        actor_query_set_filter(&query, 4);
        alarm = FIRE_ALARM_RADIUS(actor);
        while ((other = actor_query_iterate(&query)) != 0)
            actor_send_message(other, actor, 0x4d, (int)&alarm, 0);
    }

    if (!(FIRE_HEAT_RADIUS(actor) > 0.0f)) {
        if (FIRE_REGION(actor) == 0)
            return;
        if (FIRE_CLASS_MASK(actor) <= 0)
            return;
    }

    /* burn the actors in its radius or region */
    if (FIRE_REGION(actor)) {
        centre = FIRE_REGION_CENTRE(actor);
        radius = FIRE_REGION_RADIUS(actor);
    } else {
        centre = *position_of(actor);
        radius = FIRE_HEAT_RADIUS(actor);
    }
    actor_query_init_ret(&query, (int)actor, &centre, radius, 0.0f);
    actor_query_set_options(&query, 1);
    {
        float strength = (float)FIRE_BURN_COUNT(actor);
        int mask = FIRE_CLASS_MASK(actor);

        if (FIRE_FLAGS(actor) & 4)
            strength = strength * (FIRE_BURN_TIME(actor) / FIRE_RAMP_UP(actor));
        else if (FIRE_FLAGS(actor) & 8)
            strength = strength * (FIRE_BURN_TIME(actor) / FIRE_DURATION(actor));
        message[1] = FIRE_BURN_VALUE(actor);
        message[2] = 0;
        message[0] = (int)(strength + 0.5f);
        actor_query_set_filter(&query, (mask & 8) ? ((mask & 7) | 0x80) : (mask & 7));
    }
    while (message[0] > 0 && (other = actor_query_iterate(&query)) != 0) {
        RwV3d target = *position_of(other);
        int hit;

        if (FIRE_REGION(actor) == 0) {
            if (target.y < centre.y) {
                float y = target.y + other->height;

                if (y < centre.y)
                    target.y = y;
                else
                    target.y = centre.y;
            }
            hit = vu0_distance(&centre, &target) < radius;
        } else {
            hit = region_contains_point(other->height + other->height, &target, FIRE_REGION(actor));
        }
        if (hit) {
            actor_send_message(other, actor, MSG_HIT, (int)message, 0);
            if (FIRE_ALARM_RADIUS(actor) <= 0.0f)
                actor_send_message(other, actor, 0x4d, (int)&radius, 0);
        }
    }
}
