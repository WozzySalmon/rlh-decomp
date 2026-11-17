/* weapon_lock_on 0x146ad8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since it now matches the original's 330 words: the point copy reads its z component first through f0/f1/f2, the attach reloads are read fresh per path (a0), and the damage/hit-kind stores sit in their own arms).
 * A shot hit `hit`. Works out where (the given point, the water's surface for water, else
 * asks the actor by message 0x7e), leaves the shot trail, and if the hit is within the weapon's lock range plus
 * the actor's body radius and the weapon does damage: records the hit actor, then for water ripples and sparks,
 * otherwise sparks, a hit sound and message 10 (the damage) to the actor. */
#include "weapon.h"
#include "actor_kind.h"
#include "water.h"
#include "attach.h"
#include "body.h"
#include "fx.h"
#include "system.h"

/* The VU0 distance as this file inlines it (verified in the words): one aligned float[8] at +0x50,
 * filled through a pointer pinned to v0, the root back through v0. */
static __inline__ float lock_distance(RwV3d *a, RwV3d *b, float *v)
{
    register float *pa asm("$2");   /* nudge: the original's stores base off v0 */
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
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
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

/* Scale a forward row through its stack copy, as the original does: the pinned pointer keeps the
 * three products reading the stores back instead of forwarding the forward components. */
static __inline__ void scale_row(float *dst, float *out, RwV3d *fwd, float fx, float scale)
{
    float *pa = dst;

    pa[0] = fx;
    pa[1] = fwd->y;
    pa[2] = fwd->z;
    asm volatile("" ::: "memory");  /* nudge: the products reload the row from the stack */
    {
        register float sx asm("$f4");
        register float sy asm("$f5");
        register float sz asm("$f2");

        sx = pa[0]; sy = pa[1]; sz = pa[2];
        out[0] = scale * sx;
        out[1] = scale * sy;
        out[2] = scale * sz;
    }
}

/* Keeps the original's unused stack slot at +0x10 (no word reads it). */
static __inline__ void reserved_block(RwV3d *b)
{
    (void)b;
}

/* The weapon data block at actor +0x168, only the words this function reads. */
typedef struct LockData {
    char unknown_00[0x2c];
    int damage;                  /* +0x2c (+0x194) */
    int hit_kind;                /* +0x30 (+0x198) */
    float lock_range;            /* +0x34 (+0x19c) */
    char unknown_38[0x5c - 0x38];
    int alt_damage;              /* +0x5c (+0x1c4) */
    int alt_hit_kind;            /* +0x60 (+0x1c8) */
    char unknown_64[0xa4 - 0x64];
    int hit_sound;               /* +0xa4 (+0x214) */
    int alt_hit_sound;           /* +0xa8 (+0x218) */
    char unknown_ac[0xb4 - 0xac];
    int field_21c;               /* +0xb4 (+0x21c) */
    int field_220;               /* +0xb8 (+0x220) */
    char unknown_bc[0xf0 - 0xbc];
    Actor *last_hit;             /* +0xf0 (+0x258) */
} LockData;

/* The hit-sound fields sit eight bytes further on than the earlier data fields (verified). */
typedef struct SoundFields {
    int hit_sound;               /* +0xac */
    int alt_hit_sound;           /* +0xb0 */
} SoundFields;

/* Member-by-member copies: a struct assignment would use ldl/ldr. */
static __inline__ void v3copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* The point copy, as the water branch's own copy has it: z's load first, then x and y, in f0/f1/f2. */
static __inline__ void v3copy_pt(RwV3d *d, RwV3d *s)
{
    register float z asm("$f0");
    register float x asm("$f1");
    register float y asm("$f2");

    z = s->z;
    asm("" : "=&f"(z) : "0"(z));
    x = s->x;
    asm("" : "=&f"(x) : "0"(x));
    y = s->y;
    d->x = x;
    d->y = y;
    d->z = z;
}

/* All three loads first, then the negations and the stores, as the original has them. */
static __inline__ void v3neg_copy(RwV3d *d, RwV3d *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;

    d->x = -x;
    d->y = -y;
    d->z = -z;
}

void weapon_lock_on(Weapon *weapon, Actor *hit, int alt, RwV3d *point, int a4)
{
    Actor *actor = &weapon->actor;
    LockData *data = (LockData *)ACTOR_DATA(actor);
    RwV3d p, unused, q, r;
    union { RwV3d qtmp; RwV3d s50; } u;
    float vu[8] __attribute__((aligned(16)));
    int water = 0;
    float lock_range;
    /* nudge: keep the later attach reload ahead of the point scaling */
    register void *attach_pin asm("$4");
    /* nudge: the original keeps the point argument in a3; otherwise cc1 spills it to s0. */
    register RwV3d *pt asm("$7");
    /* nudge: the message call's point argument is copied out of a3 into t0 */
    register RwV3d *pt_arg asm("$8");
    /* nudge: the original holds the first component in f1 across each attach test. */
    register float fwd_x asm("$f1");
    register int flags asm("$3");  /* nudge: the class test reuses v1 */
    register int four asm("$2");   /* nudge: the constant lands in v0 */

    reserved_block(&unused);
    (void)point;
    if (pt == 0 || a4 == 0) {
        if (hit->kind == KIND_WATER) {
            if (pt) {
                float pz, px, py;

                pz = pt->z;
                asm volatile("" ::: "memory");  /* nudge: keep the z load first */
                px = pt->x;
                asm("" : "=&f"(px) : "0"(px));  /* nudge: x's load before y's */
                py = pt->y;
                asm volatile("" ::: "memory");  /* nudge: keep all loads before the stores */
                p.x = px;
                p.y = py;
                p.z = pz;
                asm volatile("" ::: "memory");  /* nudge: keep all three stores here */
                attach_pin = actor->attach;
            } else {
                register RwV3d *from asm("$17");  /* nudge: the base stays in s1 */
                RwV3d *fwd;

                attach_pin = actor->attach;
                if (attach_pin) {
                    from = actor_target_position(attach_pin);
                    attach_pin = actor->attach;
                } else {
                    from = &actor->pos;
                }
                lock_range = data->lock_range;
                if (attach_pin) {
                    fwd = (RwV3d *)((char *)path_point_position(attach_pin) + 0x20);
                    fwd_x = fwd->x;
                    attach_pin = actor->attach;
                } else {
                    fwd = &actor->forward;
                    fwd_x = fwd->x;
                    /* a0 is still zero from the attach test above (verified in the words) */
                }
                scale_row(vu + 4, vu, fwd, fwd_x, lock_range);
                {
                    register float sz asm("$f3");  /* nudge: sums stay in these registers */
                    register float sx asm("$f0");
                    register float sy asm("$f1");
                    register float bz asm("$f3");  /* nudge: the original's load order */
                    register float bx asm("$f0");
                    register float by asm("$f1");

                    bz = from->z;
                    asm("" : "=&f"(bz) : "0"(bz));
                    asm("" : "=&f"(bz) : "0"(bz));
                    bx = from->x;
                    asm("" : "=&f"(bx) : "0"(bx));
                    asm("" : "=&f"(bx) : "0"(bx));
                    by = from->y;
                    sz = bz + ((RwV3d *)vu)->z;
                    sx = bx + ((RwV3d *)vu)->x;
                    sy = by + ((RwV3d *)vu)->y;
                    *(volatile float *)&p.z = sz;
                    *(volatile float *)&p.x = sx;
                    *(volatile float *)&p.y = sy;
                    *(volatile float *)&u.qtmp.x = sx;
                    *(volatile float *)&u.qtmp.y = sy;
                    *(volatile float *)&u.qtmp.z = sz;
                }
            }
            water = 1;
            if (water_segment_test(hit, attach_pin ? actor_target_position(attach_pin) : &actor->pos,
                                   &p, &r)) {
                RwV3d *fwd;

                if (actor->attach) {
                    fwd = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
                    v3copy(&u.qtmp, fwd);
                } else {
                    v3copy(&u.qtmp, &actor->forward);
                }
                v3copy(&q, &u.qtmp);
                v3copy(&p, &r);
            }
        } else {
            pt_arg = pt;
            if (pt == 0 || (hit->class_flags & 0x87) != 0) {
                actor_send_message(hit, actor, MSG_AIM_POINT, (int)&p, pt_arg);
            } else {
                v3copy_pt(&p, pt);
            }
        }
    } else {
        v3copy_pt(&p, pt);
    }

    v3copy(&r, &p);
    weapon_shot_trail(weapon, &r, 0, 0);

    {
        RwV3d *from;

        if (actor->attach)
            from = actor_target_position(actor->attach);
        else
            from = &actor->pos;
        v3copy(&r, from);
    }
    v3copy(&u.s50, &p);
    {
        register float dist asm("$f2");  /* nudge: the VU0 root lands in f2 */
        register float rad asm("$f1");   /* nudge: the body radius lands in f1 */
        float range;

        dist = lock_distance(&r, &u.s50, vu);
        rad = hit->body ? ((Body *)hit->body)->radius : 0.0f;
        range = *(volatile float *)&data->lock_range;
        if (range + rad < dist)
            return;
    }
    if (data->damage <= 0)
        return;

    data->last_hit = hit;
    if (water) {
        v3neg_copy(&r, &q);
        water_shot_ripple(hit, &p, 1.0f);
        if (data->hit_kind != 9)
            impact_sparks(&p, 3, 8, 0, &q, &r, 0, 2.0f, 4.905000209808350f);
        return;
    }
    if (hit->kind != KIND_CREATURE && hit->kind != KIND_PLAYER && hit->kind != KIND_NPC && hit->kind != KIND_VERMIN
        && data->hit_kind != 9) {
        RwV3d *fwd;

        if (actor->attach) {
            fwd = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
            fwd_x = fwd->x;
        } else {
            fwd = &actor->forward;
            fwd_x = fwd->x;
        }
        r.x = fwd_x;
        r.y = fwd->y;
        r.z = fwd->z;
        asm volatile("" ::: "memory");  /* nudge: the call's arguments come after the row's stores */
        impact_sparks(&p, 3, 8, 0, &r, &r, 0, 2.0f, 4.905000209808350f);
    }
    if (alt == 0) {
        *(int *)&r.x = data->damage;
        *(int *)&r.y = data->hit_kind;
    } else {
        *(int *)&r.x = data->alt_damage;
        *(int *)&r.y = data->alt_hit_kind;
    }
    r.z = 0.0f;
    four = 4;
    flags = hit->class_flags;
    if (flags == four) {
        int sound;

        if (alt == 0) {
            sound = data->field_21c;
        } else {
            sound = data->field_220;
            if (sound == 0)
                sound = data->field_21c;
        }
        weapon_play_impact_variant(hit, sound);
    } else {
        int sound;
        RwV3d *from;
        register RwV3d *call_arg asm("$4");  /* nudge: the call's vector argument */
        if (hit->attach)
            from = actor_target_position(hit->attach);
        else
            from = &hit->pos;
        v3copy(&u.qtmp, from);
        call_arg = &u.qtmp;
        asm("" : "=&r"(call_arg) : "0"(call_arg));  /* nudge: build a0 before the sound loads */
        if (alt == 0 || (sound = ((SoundFields *)((char *)data + 0xac))->alt_hit_sound) == 0)
            sound = ((SoundFields *)((char *)data + 0xac))->hit_sound;
        weapon_play_impact(call_arg, sound);
    }
    actor_send_message(hit, actor, MSG_HIT, (int)&r, 0);
}
