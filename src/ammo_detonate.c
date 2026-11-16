/* ammo_detonate 0x14aa88: a projectile goes off (verified from the
 * disassembly; roles inferred from the port's notes). With a blast radius
 * (f2c above 0) and no flag 0x200 it sets actor flag 0x80, spawns the
 * explosion (flag 4: style 3 tinted by the doubled colour word; type 124:
 * style 4; else, unless flag 0x8000, style 0) and sends message 10 (hit:
 * a damage and a hit type) to every actor of filter 0xa7 within the radius
 * that has a clear line: full damage within f30, less (d - f30) x w34
 * beyond it, none past the radius. Otherwise a direct hit on its target
 * (AMMO_TARGET): [w1c, w20 - or 4 with flag 0x200], and a second hit [w24,
 * w28] with flag 0x20000000; no target with flag 0x200 runs
 * weapon_detonation_effects. Flag 4 then adds a style 3 explosion 0.1 back
 * along its heading.
 *
 * The locals are laid out as the original's frame (one block, addressed by
 * the original's stack offsets), since explosion_spawn copies from it. */
#include "ammo.h"
#include "attach.h"
#include "creature.h"
#include "system.h"
#include "collision.h"

/* the block of locals: sp+16 .. sp+400 of the original, in 16-byte slots */
/* Stays here: only lays out this function's 16-byte stack slots (the frame the explosion call reads). */
typedef struct Slot16 { float f[4]; } Slot16;
#define VEC(off)  ((RwV3d *)((char *)F + (off) - 16))
#define FL(off)   (*(float *)((char *)F + (off) - 16))
#define IN(off)   (*(int *)((char *)F + (off) - 16))
#define BY(off)   ((unsigned char *)F + (off) - 16)
#define SLOT(off) (F[((off) - 16) / 16])

#define NORMALISE(s) \
    __asm__ __volatile__( \
        "lqc2 $vf5, %0\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, %0" \
        : "+m"(s))

/* a 4-byte colour copied as a word (the original: lwl / lwr, swl / swr) */
#define copy4(to, from) (*(unsigned int *)(to) = *(unsigned int *)(from))

#define V3COPY(to, from) do { (to)->x = (from)->x; (to)->y = (from)->y; (to)->z = (from)->z; } while (0)

/* the tint's three bytes at sp+112 (red, green, blue order of the word's
 * bytes 2, 1, 0) and their doubled, saturated twins at sp+128 */
#define TINT_COLOURS() \
    do { \
        unsigned int b0 = r->tint & 0xff, b1 = (r->tint >> 8) & 0xff, b2 = (r->tint >> 16) & 0xff; \
        unsigned int d0, d1, d2; \
        BY(113)[0] = b1; \
        BY(112)[0] = b2; \
        BY(114)[0] = b0; \
        BY(115)[0] = 0; \
        d0 = b0 < 127 ? b0 << 1 : 255; \
        BY(130)[0] = d0; \
        d1 = BY(113)[0] < 127 ? BY(113)[0] << 1 : 255; \
        BY(129)[0] = d1; \
        d2 = BY(112)[0] < 127 ? BY(112)[0] << 1 : 255; \
        BY(128)[0] = d2; \
        BY(131)[0] = 128; \
    } while (0)

void ammo_detonate(Actor *actor, AmmoRecord *record)
{
    Slot16 F[24] __attribute__((aligned(16)));
    RwV3d *p;
    float radius;
    unsigned int flags;
    /* The original's callee-saved registers at the explosion_spawn call (it copies
     * them from the stack): s0 the actor met / the target, s1 untouched until the
     * target or the loop, s2 the record, s3 the actor, s4 the position, s5 a constant. */
    register Actor *t asm("$16");
    register Slot16 *q asm("$17");
    register AmmoRecord *r asm("$18") = record;
    register Actor *a asm("$19") = actor;
    register RwV3d *pos asm("$20");
    register unsigned int flag_second asm("$21") = 0x20000000;

    pos = VEC(16);
    __asm__ __volatile__("move %0, %1" : "=r"(t) : "r"(pos));   /* the original's s0 holds sp+16 here too; callees spill it, and actor_init copies that stack (verified) */
    p = a->attach ? actor_target_position(a->attach) : &a->pos;
    VEC(16)->x = p->x; VEC(16)->y = p->y; VEC(16)->z = p->z;
    V3COPY(VEC(32), &r->velocity);
    FL(52) = 0.10000000149011612f;
    FL(68) = 0.5f;
    IN(84) = r->w20;
    IN(48) = 0; IN(56) = 0; IN(64) = 0; IN(72) = 0;
    radius = r->f2c;
    flags = r->flags;
    IN(88) = 0;
    if (flags & flag_second) {
        IN(100) = r->w28;
        IN(96) = r->w24;
    }
    copy4(BY(112), ammo_blast_colour_a);
    copy4(BY(128), ammo_blast_colour_b);

    if (!(0.0f < radius) || (flags & 0x200)) {
        /* a direct hit */
        t = AMMO_TARGET(a);
        if (t) {
            IN(80) = r->w1c;
            if (flags & 0x200)
                IN(84) = 4;
            q = (Slot16 *)VEC(80);
            actor_send_message(t, a, MSG_HIT, (int)q, 0);
            flags = r->flags;
            if (flags & flag_second) {
                IN(84) = r->w28;
                IN(80) = r->w24;
                actor_send_message(t, a, MSG_HIT, (int)q, 0);
                flags = r->flags;
            }
        } else if (flags & 0x200) {
            weapon_detonation_effects(a);
            flags = r->flags;
        }
        if (flags & 4) {
            RwV3d *f;

            f = a->attach ? (RwV3d *)((char *)path_point_position(a->attach) + 0x20) : &a->forward;
            V3COPY(VEC(176), f);
            VEC(144)->x = pos->x - VEC(176)->x * 0.10000000149011612f;
            VEC(144)->y = pos->y - VEC(176)->y * 0.10000000149011612f;
            VEC(144)->z = pos->z - VEC(176)->z * 0.10000000149011612f;
            V3COPY(VEC(160), VEC(32));
            NORMALISE(SLOT(160));
            V3COPY(VEC(32), VEC(160));
            TINT_COLOURS();
            FL(52) = 0.0f;
            V3COPY(VEC(160), VEC(144));
            V3COPY(VEC(176), VEC(48));
            V3COPY(VEC(192), VEC(64));
            V3COPY(VEC(208), VEC(32));
            copy4(BY(224), BY(112));
            copy4(BY(240), BY(128));
            explosion_spawn(0.75f, 0.5f, 0.5f, VEC(160), 3, VEC(176), VEC(192),
                            *(unsigned int *)BY(224), *(unsigned int *)BY(240), VEC(208), 0, 0);
        }
        return;
    }

    /* an area blast */
    a->flags |= 0x80;
    flags = r->flags;
    if (flags & 4) {
        RwV3d *f;

        TINT_COLOURS();
        f = a->attach ? (RwV3d *)((char *)path_point_position(a->attach) + 0x20) : &a->forward;
        FL(52) = 0.0f;
        V3COPY(VEC(176), f);
        {
            float x = pos->x - VEC(176)->x * 0.10000000149011612f;
            float y = pos->y - VEC(176)->y * 0.10000000149011612f;
            float z = pos->z - VEC(176)->z * 0.10000000149011612f;

            VEC(160)->x = x; VEC(160)->y = y; VEC(160)->z = z;
            V3COPY(VEC(176), VEC(48));
            V3COPY(VEC(192), VEC(64));
            V3COPY(VEC(208), VEC(32));
            VEC(144)->x = x; VEC(144)->y = y; VEC(144)->z = z;
        }
        copy4(BY(256), BY(112));
        copy4(BY(272), BY(128));
        explosion_spawn(r->f2c, 1.5f, 2.0f, VEC(160), 3, VEC(176), VEC(192),
                        *(unsigned int *)BY(256), *(unsigned int *)BY(272), VEC(208), 0, 0);
    } else if (r->type == 124) {
        float f30;

        p = a->attach ? actor_target_position(a->attach) : &a->pos;
        V3COPY(VEC(144), p);
        f30 = r->f30;
        FL(164) = 1.0f; IN(160) = 0; IN(168) = 0;
        FL(180) = 0.3333333432674408f; IN(176) = 0; IN(184) = 0;
        FL(196) = 0.10000000149011612f; IN(192) = 0; IN(200) = 0;
        copy4(BY(208), ammo_blast24_colour_a);
        copy4(BY(224), ammo_blast24_colour_b);
        p = a->attach ? actor_target_position(a->attach) : &a->pos;
        FL(288) = p->x;
        FL(292) = p->y;
        FL(304) = p->x; FL(308) = p->y - 0.5f; FL(312) = p->z;
        FL(296) = p->z;
        FL(292) = p->y - 0.5f;
        V3COPY(VEC(320), VEC(176));
        V3COPY(VEC(336), VEC(192));
        V3COPY(VEC(352), VEC(160));
        copy4(BY(368), BY(208));
        copy4(BY(384), BY(224));
        explosion_spawn(f30, 2.25f, 5.5f, VEC(304), 4, VEC(320), VEC(336),
                        *(unsigned int *)BY(368), *(unsigned int *)BY(384), VEC(352), 0, 0);
    } else if (!(flags & 0x8000)) {
        p = a->attach ? actor_target_position(a->attach) : &a->pos;
        FL(144) = p->x;
        FL(148) = p->y;
        FL(152) = p->z;
        V3COPY(VEC(160), VEC(48));
        V3COPY(VEC(176), VEC(64));
        V3COPY(VEC(192), VEC(32));
        copy4(BY(208), BY(112));
        copy4(BY(224), BY(128));
        explosion_spawn(r->f30, 0.333f, 1.0f, VEC(144), 0, VEC(160), VEC(176),
                        *(unsigned int *)BY(208), *(unsigned int *)BY(224), VEC(192), 0, 0);
    }

    {
        register ActorQuery *query asm("$20") = (ActorQuery *)VEC(144);
        register RwV3d *centre asm("$21");

        actor_query_init_ret(query, 0, VEC(16), radius, 360.0f);
        centre = VEC(16);
        actor_query_set_filter(query, 167);
        actor_query_set_options(query, 1);
        while ((t = actor_query_iterate(query)) != 0) {
        float dist, inner;
        q = &SLOT(288);   /* the original keeps this slot's address in s1 */

        p = t->attach ? actor_target_position(t->attach) : &t->pos;
        FL(240) = p->x;
        FL(244) = p->y;
        FL(248) = p->z;
        actor_body_point_at_height(VEC(256), t, VEC(16));
        V3COPY(VEC(240), VEC(256));
        if (t->model != 641 && !collision_line_clear(VEC(240), VEC(16)))
            continue;
        FL(264) = centre->z;
        FL(272) = FL(240); FL(276) = FL(244); FL(280) = FL(248);
        q->f[0] = centre->x; FL(256) = centre->x; FL(260) = centre->y;
        q->f[1] = centre->y;
        q->f[2] = FL(264);
        FL(304) = FL(272); FL(308) = FL(276); FL(312) = FL(280);
        __asm__ __volatile__(
            "lqc2 $vf4, %1\n\t"
            "lqc2 $vf5, %2\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $8, $vi22\n\t"
            "mtc1 $8, %0"
            : "=f"(dist) : "m"(*q), "m"(SLOT(304)) : "$8");
        inner = r->f30;
        if (dist <= inner) {
            IN(80) = r->w1c;
            /* not flag_second: its register ($21) is `centre` in this loop */
            if (r->flags & 0x20000000)
                actor_send_message(t, a, MSG_HIT, (int)VEC(96), 0);
        } else if (dist <= radius) {
            IN(80) = fptoui((float)r->w1c - (dist - inner) * (float)r->w34);
        } else {
            IN(80) = 0;
        }
        if (IN(80) > 0)
            actor_send_message(t, a, MSG_HIT, (int)VEC(80), 0);
    }
    }
}
