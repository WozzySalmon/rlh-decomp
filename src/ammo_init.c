/* ammo_init 0x14bb20: finishes a new projectile. Takes the holder's forward
 * axis (the attachment's, else the actor's), loads the type's defaults, sets
 * class bit 0x40 for flag 0x800 and type 114, starts the particle or smoke
 * trail of types 119, 127 and 129, then sets the velocity: speed times the
 * forward axis (flag 1: when weapon_beam_suspended is clear, a lob at 15
 * degrees up, or 45 +- a bell-curve spread with flag 8, along the flat
 * forward; flag 2 or type 124: none), the life in updates (range / speed *
 * 30, -1 without one or with flag 0x80) and calls item_init. */
#include "ammo.h"
#include "weapon.h"
#include "rand.h"

RwV3d *path_point_position(void *attach);   /* 0x192970 */
void particle_set_colour_range(unsigned char *a, unsigned char *b);   /* 0x1c36f8 */
int particle_trail_alloc(int a0, float f12, float f13);               /* 0x1c3d78 (args inferred) */
int smoke_trail_alloc(int a0, float f12, float f13, unsigned char *a, unsigned char *b);   /* 0x1c6da0 (args inferred) */
void item_init(Actor *actor);               /* 0x127508 */

static __inline__ void normalize_vu0(float v[4])
{
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0"
        : "+m"(*(float (*)[4])v));
}

void ammo_init(Ammo *ammo)
{
    Actor *actor = &ammo->actor;
    AmmoRecord *r = &ammo->r;
    RwV3d *f;
    RwV3d fwd;
    float v[4] __attribute__((aligned(16)));
    unsigned int flags;

    if (actor->attach)
        f = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        f = &actor->forward;
    fwd.x = f->x;
    fwd.y = f->y;
    fwd.z = f->z;
    r->word6c = 0;
    ammo_defaults(r);
    if (r->flags & 0x800)
        actor->class_flags |= 0x40;
    switch (r->type) {
    case 114:
        actor->class_flags |= 0x40;
        break;
    case 119:
        particle_set_colour_range(ammo_colour_type119_a, ammo_colour_type119_b);
        r->trail = particle_trail_alloc(50, 0.1666666716337204f, 0.20000000298023224f);
        break;
    case 127:
        particle_set_colour_range(ammo_colour_type127_a, ammo_colour_type127_b);
        r->trail = particle_trail_alloc(50, 0.1666666716337204f, 0.20000000298023224f);
        break;
    case 129:
        r->trail = smoke_trail_alloc(150, 1.0f, 0.20000000298023224f, ammo_smoke_colour_a, ammo_smoke_colour_b);
        break;
    }

    flags = r->flags;
    if ((flags & 1) && r->type != 124) {
        if (weapon_beam_suspended == 0) {
            float degrees, angle, sine, cosine;
            int index;

            if (flags & 8)
                degrees = rand_bell() * 5.0f + 45.0f;
            else
                degrees = rand_bell() + 15.0f;
            fwd.y = 0.0f;
            angle = degrees * 0.01745329238474369f;
            index = (int)(angle * 2048.0f / 6.2831854820251465f) & TURN_MASK;
            v[0] = fwd.x;
            v[1] = fwd.y;
            v[2] = fwd.z;
            sine = sin_table[index] * r->speed;
            cosine = cos_table[index] * r->speed;
            normalize_vu0(v);
            fwd.x = v[0];
            r->velocity.y = sine;
            r->velocity.x = cosine * v[0];
            fwd.y = v[1];
            fwd.z = v[2];
            r->velocity.z = cosine * v[2];
            flags = r->flags;
        } else {
            r->velocity.x = r->speed * fwd.x;
            r->velocity.y = r->speed * fwd.y;
            r->velocity.z = r->speed * fwd.z;
        }
    } else if (!(flags & 2) && r->type != 124) {
        v[0] = fwd.x;
        v[1] = fwd.y;
        v[2] = fwd.z;
        normalize_vu0(v);
        fwd.x = v[0];
        r->velocity.x = r->speed * v[0];
        fwd.y = v[1];
        r->velocity.y = r->speed * v[1];
        fwd.z = v[2];
        r->velocity.z = r->speed * v[2];
    }

    r->word1 = -1;
    r->word2 = 0;
    if (!(flags & 0x80)) {
        if (r->range > 0 && 0.0f < r->speed)
            r->life_frames = (int)((float)r->range / r->speed * 30.0f);
        else
            r->life_frames = -1;
    }
    r->word88 = 0;
    item_init(actor);
}
