/* fire_update 0x1b0718: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the buffer's address is computed once into the plain pointer pv that the two lqc2 read, so the loop pass hoists it into the loop entry jump's delay slot, and the pinned $18 store base is set from that pointer, which keeps the six stores base-relative instead of folded into stack offsets). One update of a fire. Its triggers (A and B set, C clear) light it for FIRE_LIFETIME seconds (or until they end) and it then burns for FIRE_DURATION, ramping up and down; while burning it can travel along a spline, alarm nearby creatures (message 0x4d) and send message 10 (burn) to the actors of its classes in its radius or region, as many as its strength allows. A fire that is out and was a timed one deletes itself (verified from the disassembly; the meaning of the messages is inferred). */
#include "fire.h"
#include "actor_update.h"
#include "camera_track.h"
#include "container.h"
#include "gameplay.h"
#include "maths.h"
#include "scene_mgr.h"

#define TICK 0.033333335f     /* 1/30 s (verified: 0x3d088889) */
#define EPS 1e-6              /* a double (verified: 0x3eb0c6f7a0b5ed8d) */

/* The fire's own record, actor + 0x168: the words fire.h's FIRE_ macros name, as offsets this file's base
 * pointer reaches. The original keeps that base (addiu sN,actor,360) and reads every field off it (verified). */
typedef struct FireData {
    char unknown_00[0x14];     /* +0x14 on: the fire's words (nothing here is used) */
    int trigger_a;             /* +0x14 (actor +0x17c) FIRE_TRIGGER_A */
    int trigger_b;             /* +0x18 FIRE_TRIGGER_B */
    int trigger_c;             /* +0x1c FIRE_TRIGGER_C */
    float alarm_radius;        /* +0x20 FIRE_ALARM_RADIUS */
    float heat_radius;         /* +0x24 FIRE_HEAT_RADIUS */
    int region;                /* +0x28 FIRE_REGION */
    int burn_count;            /* +0x2c FIRE_BURN_COUNT */
    int burn_value;            /* +0x30 FIRE_BURN_VALUE */
    float lifetime;            /* +0x34 FIRE_LIFETIME */
    int spline;                /* +0x38 FIRE_SPLINE */
    float speed;               /* +0x3c FIRE_SPEED */
    int class_mask;            /* +0x40 FIRE_CLASS_MASK */
    float ramp_up;             /* +0x44 FIRE_RAMP_UP */
    float duration;            /* +0x48 FIRE_DURATION */
    float timer;               /* +0x4c FIRE_TIMER */
    int flags;                 /* +0x50 FIRE_FLAGS */
    float ramp;                /* +0x54 FIRE_RAMP */
    float burn_time;           /* +0x58 FIRE_BURN_TIME */
    char unknown_5c[0x04];     /* +0x5c padding (unused) */
    RwV3d region_centre;       /* +0x60 FIRE_REGION_CENTRE */
    char unknown_6c[0x04];     /* +0x6c the word between the centre and the radius (unused) */
    float region_radius;       /* +0x70 FIRE_REGION_RADIUS */
} FireData;

/* the unit vector of t[0..2] on VU0, in place (lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq; verified) */
static __inline__ void vu0_normalize(float *t)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(t) : "memory");
}

/* the distance from a to b on VU0: one 16-byte buffer per call, the second point at v[4..6] (verified: the
 * original copies both points there and runs two lqc2 off it) */
static __inline__ float vu0_distance_local(RwV3d *a, RwV3d *b)
{
    RwV3d ca, cb;
    float v[8] __attribute__((aligned(16)));
    /* nudge: the original fills v[8] through one base kept in $18 (its stores are 176(sp) for v[0] and
     * 4/8/16/20/24 of that base for v[1], v[2] and v[4..6]). The pin stops GCC folding those stores into
     * stack offsets; pv, the plain pointer the pin is set from, is what the two lqc2 read, so the address is
     * loop invariant and the loop pass hoists it into the loop entry jump's delay slot (addiu s2,sp,176) */
    float *pv;
    register float *pa asm("$18");
    /* nudge: the second point's base is built in the join's delay slot, in v0 */
    register float *pb asm("$2");
    float r;

    ca.x = a->x; ca.y = a->y; ca.z = a->z;
    cb.x = b->x; cb.y = b->y; cb.z = b->z;
    pv = v;
    pa = pv;
    v[0] = ca.x; pa[1] = ca.y; pa[2] = ca.z;
    pb = v + 4;
    pa[4] = cb.x; pa[5] = cb.y; pa[6] = cb.z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pv), "r"(pb) : "$2", "memory");
    return r;
}

/* the point an attached actor is drawn at, else its own position */
static __inline__ RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The timed fire's end of life: the burn time runs down (or starts again at the duration when the fire was just lit) and the flags become 9 while any is left, else 0. */
static __inline__ void fire_burn_down(FireData *d)
{
    if ((double)d->duration > EPS) {
        if (d->flags & 2)
            d->burn_time = d->duration;
        else
            d->burn_time = d->burn_time - TICK;
        if ((double)d->burn_time > EPS)
            d->flags = 9;
        else
            d->flags = 0;
    } else {
        d->flags = 0;
    }
}

/* a vector copied component by component, as the original's lwc1/lwc1/swc1/swc1/... triples show */
static __inline__ void copy_vec(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Travel along the spline: one step of d->speed * TICK towards the spline point nearest the position, the new
 * facing from the step, and the position moved along (verified). A file-local inline, so its vectors are temps. */
static __inline__ void fire_travel(Actor *actor, FireData *d)
{
    RwV3d pos, dir, ahead;
    float unit[4] __attribute__((aligned(16)));
    RwMatrix m;
    RwV3d *body;
    float step;

    RwV3d *p;
    /* nudge: the original keeps &dir in $16 across calls */
    register RwV3d *dv asm("$16");
    /* nudge: the original keeps the unit-vector base in v0 for its stores and reloads */
    register float *up asm("$2") = unit;

    body = &actor->pos;
    p = position_of(actor);
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    if (actor->attach) {
        p = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        copy_vec(&dir, p);
    } else {
        copy_vec(&dir, &actor->forward);
    }
    step = d->speed * TICK;
    unit[0] = step * dir.x;
    unit[1] = step * dir.y;
    unit[2] = step * dir.z;
    ahead.x = pos.x + unit[0];
    ahead.y = pos.y + unit[1];
    ahead.z = pos.z + unit[2];
    dv = &dir;
    {
        float r = path_spline_nearest(&pos, &ahead, d->spline, dv, 0.0f, d->ramp);
        /* nudge: the original reloads dir.x/y/z into $f2/$f1/$f0 after the spline call */
        register float dx asm("$f2");
        register float dy asm("$f1");
        register float dz asm("$f0");
        dx = dir.x;
        dy = dir.y;
        unit[0] = dx;
        up[1] = dy;
        d->ramp = r;
        dz = dir.z;
        up[2] = dz;
    }
    vu0_normalize(unit);
    dir.x = unit[0];
    dir.y = up[1];
    dir.z = up[2];
    matrix_from_direction(&m, dv);
    copy_vec(&actor->right, &m.right);
    actor->flags |= ACTOR_MOVED;
    copy_vec(&actor->up, &m.up);
    copy_vec(&actor->forward, &m.at);
    copy_vec(&actor->pos, &pos);
}

void fire_update(Actor *actor)
{
    FireData *d = (FireData *)ACTOR_DATA(actor);
    int was_burning = d->flags & 1;
    Actor *other;

    if (trigger_get(d->trigger_a) && trigger_get(d->trigger_b) && !trigger_get(d->trigger_c)) {
        if (d->lifetime > 0.0f) {
            if (!was_burning)
                d->timer = d->lifetime;
            else
                d->timer = d->timer - TICK;
            if (d->timer > 0.0f)
                d->flags = 3;
            else
                fire_burn_down(d);
        } else {
            d->flags = 3;
        }
        if ((double)d->ramp_up > EPS) {
            float t = d->burn_time + TICK;

            if (t < d->ramp_up && !(d->flags & 8)) {
                d->flags |= 4;
                d->burn_time = t;
            }
        }
    } else {
        fire_burn_down(d);
    }

    if (d->flags & 1) {
        /* travel along the spline */
        if (d->spline)
            fire_travel(actor, d);

        {
        RwV3d centre;
        ActorQuery query;
        float radius, alarm;
        int message[3];

        /* alarm the creatures near it */
        if (d->alarm_radius > 0.0f) {
            RwV3d *p = position_of(actor);

            copy_vec(&centre, p);
            actor_query_init_ret(&query, (int)actor, &centre, d->alarm_radius, 0.0f);
            actor_query_set_filter(&query, 4);
            alarm = d->alarm_radius;
            {
                Actor *near;

                while ((near = actor_query_iterate(&query)) != 0)
                    actor_send_message(near, actor, 0x4d, (int)&alarm, 0);
            }
        }

        if (!(d->heat_radius > 0.0f)) {
            if (d->region == 0)
                return;
            if (d->class_mask <= 0)
                return;
        }

        /* burn the actors in its radius or region */
        if (d->region) {
            copy_vec(&centre, &d->region_centre);
            radius = d->region_radius;
        } else {
            RwV3d *p = position_of(actor);

            copy_vec(&centre, p);
            radius = d->heat_radius;
        }
        actor_query_init_ret(&query, (int)actor, &centre, radius, 0.0f);
        actor_query_set_options(&query, 1);
        {
            float strength = (float)d->burn_count;

            if (d->flags & 4)
                strength = strength * (d->burn_time / d->ramp_up);
            else if (d->flags & 8)
                strength = strength * (d->burn_time / d->duration);
            message[1] = d->burn_value;
            message[2] = 0;
            message[0] = (int)(strength + 0.5f);
        }
        {
            int mask = d->class_mask;

            actor_query_set_filter(&query, (mask & 8) ? ((mask & 7) | 0x80) : (mask & 7));
        }
        /* nudge: a volatile read keeps message[0] from being hoisted into the loop preheader */
            while (*(volatile int *)&message[0] > 0 && (other = actor_query_iterate(&query)) != 0) {
            RwV3d target;
            int hit;
            RwV3d *p = position_of(other);

            target.x = p->x;
            target.y = p->y;
            target.z = p->z;
            if (d->region) {
                hit = region_contains_point(other->height + other->height, &target, d->region);
            } else {
                float h = other->height;

                if (target.y < centre.y) {
                    float y = target.y + h;

                    if (y < centre.y)
                        target.y = y;
                    else
                        target.y = centre.y;
                }
                hit = vu0_distance_local(&centre, &target) < radius;
            }
            if (hit) {
                actor_send_message(other, actor, 10, (int)message, 0);
                if (d->alarm_radius <= 0.0f)
                    actor_send_message(other, actor, 0x4d, (int)&radius, 0);
            }
        }
        }
    } else {
        if (was_burning && d->lifetime != 0.0f)
            actor_delete(actor);
    }
}
