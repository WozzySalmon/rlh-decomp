/* ammo_init 0x14bb20: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the 113..129 jump table, the type-127 colour pair addressed through ammo_last_tint, the pinned VU0 vector bases, and the shared velocity-z store give every word and address).
 * Finishes a new projectile. Takes the holder's forward
 * axis (the attachment's, else the actor's), loads the type's defaults, sets
 * class bit 0x40 for flag 0x800 and type 114, starts the particle or smoke
 * trail of types 119, 127 and 129, then sets the velocity: speed times the
 * forward axis (flag 1: when scope_view_active is clear, a lob at 15
 * degrees up, or 45 +- a bell-curve spread with flag 8, along the flat
 * forward; flag 2 or type 124: none), the life in updates (range / speed *
 * 30, -1 without one or with flag 0x80) and calls item_init. */
#include "attach.h"
#include "ammo.h"
#include "weapon.h"
#include "item.h"
#include "rand.h"


static __inline__ void normalize_vu0(float *pa)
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
        : : "r"(pa) : "memory");
}

void ammo_init(Ammo *ammo)
{
    Actor *actor = &ammo->actor;
    AmmoRecord *r = &ammo->r;
    RwV3d *f;
    RwV3d fwd;
    float v[4] __attribute__((aligned(16)));
    register float fx asm("$f1");  /* nudge: the original keeps the holder x in f1 */
    register float zvel asm("$f2");  /* nudge: the shared velocity-z store reads f2 */
    float vx, vy;
    register int flag80 asm("$3");  /* nudge: the original flag-0x80 test lands in v1 */
    register unsigned int flags asm("$6");       /* nudge: the original keeps the flags in a2 */
    register unsigned int flags_copy asm("$4");  /* nudge: and the copy used by the no-velocity test in a0 */

    if (actor->attach) {
        f = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        fx = f->x;
    } else {
        f = &actor->forward;
        fx = f->x;
    }
    fwd.x = fx;
    fwd.y = f->y;
    fwd.z = f->z;
    asm volatile("" ::: "memory");  /* nudge: keep the forward copies before the defaults call */
    r->word6c = 0;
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
            particle_set_colour_range((unsigned char *)(&ammo_last_tint + 1), (unsigned char *)(&ammo_last_tint + 3));
        else
            particle_set_colour_range((unsigned char *)(&ammo_last_tint + 9), (unsigned char *)(&ammo_last_tint + 11));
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

    flags = r->flags;
    flags_copy = flags;
    if ((flags & 1) && r->type != 124) {
        if (scope_view_active == 0) {
            float degrees, angle;
            int index;
            register float *cos_base asm("$2");  /* nudge: the original keeps the cosine table base in v0 */
            register float *sin_base asm("$3");  /* nudge: and the sine table base in v1 */
            register float sine, cosine;
            register float tmp asm("$f0");  /* nudge: the original reuses f0 for the vector words */
            register float vx asm("$f0");  /* nudge: the aimed x product lands in f0 */
            float tmp1;
            register float *pa asm("$5");  /* nudge: the aimed block keeps the vector base in a1 */
            register int flag8 asm("$2");  /* nudge: the original flag-8 test lands in v0 */

            flag8 = flags & 8;
            if (flag8) {
                degrees = rand_bell() * 5.0f + 45.0f;
                angle = degrees * 0.01745329238474369f;
            } else {
                degrees = rand_bell() + 15.0f;
                angle = degrees * 0.01745329238474369f;
            }
            fwd.y = 0.0f;
            index = (int)(angle * 2048.0f / 6.2831854820251465f) & TURN_MASK;
            pa = v;
            pa[0] = fwd.x;
            pa[1] = fwd.y;
            pa[2] = fwd.z;
            cos_base = &cos_table[index];
            sin_base = &sin_table[index];
            sine = *sin_base * r->speed;
            cosine = *cos_base * r->speed;
            normalize_vu0(pa);
            tmp = pa[0];
            r->velocity.y = sine;
            fwd.x = tmp;
            vx = cosine * tmp;
            r->velocity.x = vx;
            tmp1 = pa[1];
            fwd.y = tmp1;
            flags = r->flags;
            asm volatile("" ::: "memory");  /* nudge: keep the flags reload before the exit branch */
            tmp = pa[2];
            zvel = cosine * tmp;
            fwd.z = tmp;
            goto z_common;
        } else {
            r->velocity.x = r->speed * fwd.x;
            r->velocity.y = r->speed * fwd.y;
            r->velocity.z = r->speed * fwd.z;
            goto life;
        }
    } else {
        register int flag2 asm("$2");  /* nudge: the original flag-2 test lands in v0 */
        register float *pa asm("$2");  /* nudge: the straight block keeps the vector base in v0 */
        register float tx asm("$f1");  /* nudge: the original straight block keeps x in f1, y in f0 */
        register float ty asm("$f0");
        register float tz asm("$f3");
        flag2 = flags_copy & 2;
        if (!(flag2) && r->type != 124) {
            pa = v;
            pa[0] = fwd.x;
            pa[1] = fwd.y;
            pa[2] = fwd.z;
            normalize_vu0(pa);
            tx = pa[0];
            fwd.x = tx;
            vx = r->speed * tx;
            ty = pa[1];
            fwd.y = ty;
            r->velocity.x = vx;
            vy = r->speed * ty;
            tz = pa[2];
            r->velocity.y = vy;
            zvel = r->speed * tz;
            fwd.z = tz;
            goto z_common;
        }
        goto life;
    }

z_common:
    r->velocity.z = zvel;
life:
    r->word1 = -1;
    r->word2 = 0;
    flag80 = flags & 0x80;
    if (!(flag80)) {
        if (r->range > 0 && 0.0f < r->speed)
            r->life_frames = (int)((float)r->range / r->speed * 30.0f);
        else
            r->life_frames = -1;
    }
    r->word88 = 0;
    item_init(actor);
}
