/* ammo_init 0x14bb20: byte for byte the original's (match_check.py: MATCH).
 * Finishes a new projectile. Takes the holder's forward axis (the attachment's, else the actor's), loads the
 * type's defaults, sets class bit 0x40 for flag 0x800 and type 114, starts the particle or smoke trail of
 * types 119, 127 and 129, then sets the velocity: speed times the forward axis (flag 1: when
 * scope_view_active is clear, a lob at 15 degrees up, or 45 +- a bell-curve spread with flag 8, along the flat
 * forward; flag 2 or type 124: none), the life in updates (range / speed * 30, -1 without one or with flag
 * 0x80) and calls item_init. */
#include "attach.h"
#include "ammo.h"
#include "weapon.h"
#include "item.h"
#include "rand.h"


static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

/* VU0 in-place vector normalize with a typed memory operand (no global memory clobber so r->flags stays live). */
static __inline__ void vu0_normalize_at(float *pa)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%1)"
        : "+m"(*(Vec4f *)pa) : "r"(pa));
}

static __inline__ void v3_normalize(RwV3d *v, float *pa)
{
    pa[0] = v->x;
    pa[1] = v->y;
    pa[2] = v->z;
    vu0_normalize_at(pa);
    v->x = pa[0];
    v->y = pa[1];
    v->z = pa[2];
}

void ammo_init(Ammo *ammo)
{
    Actor *actor = &ammo->actor;
    AmmoRecord *r = &ammo->r;
    RwV3d fwd;
    u_long128 buf;

    if (actor->attach)
        v3_copy(&fwd, (RwV3d *)((char *)path_point_position(actor->attach) + 0x20));
    else
        v3_copy(&fwd, &actor->forward);
    r->light = 0;
    ammo_defaults(r);
    if (r->flags & 0x800)
        actor->class_flags |= 0x40;
    switch (r->type) {
    case 129:
        r->trail = smoke_trail_alloc(150, 1.0f, 0.20000000298023224f, ammo_smoke_colour_a, ammo_smoke_colour_b);
        break;
    case 127:
        /* The two colour pairs are the words next to ammo_last_tint: 0x40f8d8/0x40f8e0
         * and 0x40f8f8/0x40f900, addressed through the named global at 0x40f8d4. */
        if (r->type != 127)
            particle_set_colour_range((unsigned char *)(&ammo_last_tint + 1),
                                      (unsigned char *)(&ammo_last_tint + 3));
        else
            particle_set_colour_range((unsigned char *)(&ammo_last_tint + 9),
                                      (unsigned char *)(&ammo_last_tint + 11));
        r->trail = particle_trail_alloc(50, 0.1666666716337204f, 0.20000000298023224f);
        break;
    case 119:
        particle_set_colour_range(ammo_colour_type119_a, ammo_colour_type119_b);
        r->trail = particle_trail_alloc(50, 0.1666666716337204f, 0.20000000298023224f);
        break;
    case 114:
        actor->class_flags |= 0x40;
        break;
    case 113: case 115: case 116: case 117: case 118:
    case 120: case 121: case 122: case 123: case 124: case 125:
    case 126: case 128:
        break;
    }

    if ((r->flags & 1) && r->type != 124) {
        if (scope_view_active == 0) {
            float angle;
            int index;
            float sine, cosine;

            if (r->flags & 8)
                angle = (rand_bell() * 5.0f + 45.0f) * 0.01745329238474369f;
            else
                angle = (rand_bell() + 15.0f) * 0.01745329238474369f;
            {
                /* nudge: filling pa before the table lookups matches the original's schedule of fwd.x/fwd.y. */
                float *pa = (float *)&buf;

                fwd.y = 0.0f;
                index = (int)(angle * 2048.0f / 6.2831854820251465f) & TURN_MASK;
                pa[0] = fwd.x;
                pa[1] = fwd.y;
                pa[2] = fwd.z;
                cosine = cos_table[index] * r->speed;
                sine = sin_table[index] * r->speed;
                vu0_normalize_at(pa);
                fwd.x = pa[0];
                fwd.y = pa[1];
                fwd.z = pa[2];
            }
            r->velocity.y = sine;
            r->velocity.x = cosine * fwd.x;
            r->velocity.z = cosine * fwd.z;
        } else {
            r->velocity.x = r->speed * fwd.x;
            r->velocity.y = r->speed * fwd.y;
            r->velocity.z = r->speed * fwd.z;
        }
    } else if (!(r->flags & 2) && r->type != 124) {
        v3_normalize(&fwd, (float *)&buf);
        r->velocity.x = r->speed * fwd.x;
        r->velocity.y = r->speed * fwd.y;
        r->velocity.z = r->speed * fwd.z;
    }

    r->section = -1;
    r->word2 = 0;
    if (!(r->flags & 0x80)) {
        if (r->range > 0 && 0.0f < r->speed)
            r->life_frames = (int)((float)r->range / r->speed * 30.0f);
        else
            r->life_frames = -1;
    }
    r->distance_flown = 0;
    item_init(actor);
}
