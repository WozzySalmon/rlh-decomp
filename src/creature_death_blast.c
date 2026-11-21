/* creature_death_blast 0x11f028: a creature of a blast type dies in an explosion (verified from the
 * disassembly; roles inferred). With an effect id in field_1ac it starts that effect, else spawns an
 * explosion at its centre (types 41, 56, 57: big, sound 294-296; types 35, 28: small, 0.5 below the
 * body, sound 297-299). Sets actor flag 0x80, then sends message 10 (a hit of type 4) to every actor of
 * filter 0xa7 in the radius with a clear line: full damage within the inner radius, less beyond it,
 * none past the radius. Health goes to 0. A type listed in none of those leaves the radii and the
 * damage as the caller's registers had them (open: the original reads f20-f22 and s5 unset).
 *
 * The locals are laid out as the original's frame (one block, by the original's stack offsets) since
 * explosion_spawn and the hit messages reach actor_init, which copies the stack above its caller.
 * 2026-11-20: its empty asm (it clobbered the saved registers, to give the original's frame) dropped by the
 * owner's rule of 2026-11-19; match_check.py: NO MATCH, 412 words differ (413 with the empty asm); swap_check.py
 * SAME without it.
 */
#include "creature.h"
#include "attach.h"
#include "collision.h"
#include "system.h"
#include "rand.h"

typedef struct Slot16 { float f[4]; } Slot16;
#define VEC(off)  ((RwV3d *)((char *)F + (off) - 16))
#define FL(off)   (*(float *)((char *)F + (off) - 16))
#define IN(off)   (*(int *)((char *)F + (off) - 16))
#define BY(off)   ((unsigned char *)F + (off) - 16)
#define SLOT(off) (F[((off) - 16) / 16])
#define copy4(to, from) (*(unsigned int *)(to) = *(unsigned int *)(from))
#define V3COPY(to, from) do { (to)->x = (from)->x; (to)->y = (from)->y; (to)->z = (from)->z; } while (0)

void creature_death_blast(Creature *creature)
{
    Slot16 F[18] __attribute__((aligned(16)));   /* sp+16 .. sp+303 */
    Actor *self = (Actor *)creature;
    RwV3d *p;
    ActorQuery *query = (ActorQuery *)VEC(48);
    Actor *t;
    float inner, radius, falloff, dist;
    int damage, type;

    /* the callee-saved registers the original leaves unset on an unlisted type */
    __asm__ __volatile__("mov.s %0, $f20" : "=f"(inner));
    __asm__ __volatile__("mov.s %0, $f21" : "=f"(radius));
    __asm__ __volatile__("mov.s %0, $f22" : "=f"(falloff));
    __asm__ __volatile__("move %0, $21" : "=r"(damage));

    actor_send_message(self, self, MSG_AIM_POINT, (int)VEC(16), 0);
    if (creature->field_1ac) {
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        effect_start(self, creature->field_1ac, p, 0, 0.0f, 0);
    }
    type = creature->type;
    if (type == 41 || type == 57 || type == 56) {
        if (type == 41) {
            radius = inner = 5.0f;
            falloff = 20.0f;
            damage = (int)(creature->gun_damage_scale * 600.0f);
        } else {
            radius = 2.5f;
            inner = 1.5f;
            falloff = 5.0f;
            damage = (int)(creature->gun_damage_scale * 20.0f);
        }
        if (creature->field_1ac == 0) {
            FL(68) = 0.10000000149011612f;
            FL(84) = 0.5f;
            IN(32) = 0; IN(36) = 0; IN(64) = 0; IN(72) = 0; IN(80) = 0; IN(88) = 0; IN(40) = 0;
            copy4(BY(96), creature_blast_colour_a);
            copy4(BY(112), creature_blast_colour_b);
            V3COPY(VEC(128), VEC(16));
            V3COPY(VEC(144), VEC(64));
            V3COPY(VEC(160), VEC(80));
            V3COPY(VEC(176), VEC(32));
            copy4(BY(192), BY(96));
            copy4(BY(208), BY(112));
            explosion_spawn(inner, 0.333f, 1.0f, VEC(128), 0, VEC(144), VEC(160),
                            *(unsigned int *)BY(192), *(unsigned int *)BY(208), VEC(176), 0, 0);
        }
        actor_play_sound(rand_int_range(294, 296), self, 0, 0.0f, 0.0f, 0);
    } else if (type == 35 || type == 28) {
        radius = 2.5f;
        inner = 1.5f;
        falloff = 5.0f;
        damage = (int)(creature->gun_damage_scale * 20.0f);
        if (creature->field_1ac == 0) {
            FL(36) = 1.0f;
            FL(52) = 0.3333333432674408f;
            FL(68) = 0.10000000149011612f;
            IN(32) = 0; IN(40) = 0; IN(48) = 0; IN(56) = 0; IN(64) = 0; IN(72) = 0;
            copy4(BY(80), creature_blast_colour_c);
            copy4(BY(96), creature_blast_colour_d);
            p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
            FL(112) = p->x;
            FL(116) = p->y;
            V3COPY(VEC(224), VEC(32));
            FL(116) = p->y - 0.5f;
            FL(120) = p->z;
            FL(128) = p->x;
            FL(132) = FL(116);
            FL(136) = p->z;
            V3COPY(VEC(144), VEC(48));
            V3COPY(VEC(160), VEC(64));
            V3COPY(VEC(176), VEC(224));
            copy4(BY(240), BY(80));
            copy4(BY(256), BY(96));
            explosion_spawn(1.5f, 2.25f, 5.5f, VEC(128), 4, VEC(144), VEC(160),
                            *(unsigned int *)BY(240), *(unsigned int *)BY(256), VEC(176), 0, 0);
        }
        actor_play_sound(rand_int_range(297, 299), self, 0, 0.0f, 0.0f, 0);
    }
    IN(36) = 4;
    creature->flags |= 0x80;
    IN(40) = 0;
    actor_query_init_ret(query, 0, VEC(16), radius, 360.0f);
    actor_query_set_filter(query, 167);
    actor_query_set_options(query, 1);
    while ((t = actor_query_iterate(query)) != 0) {
        if (t == self)
            continue;
        p = t->attach ? actor_target_position(t->attach) : &t->pos;
        FL(144) = p->x;
        FL(148) = p->y;
        FL(152) = p->z;
        if (p->y < FL(20)) {
            float y2 = p->y + ACTOR_FIELD(t, float, 0x144);

            if (y2 < FL(20))
                FL(148) = y2;
            else
                FL(148) = FL(20);
        }
        if (!collision_line_clear(VEC(144), VEC(16)))
            continue;
        FL(168) = FL(24);
        FL(176) = FL(144); FL(180) = FL(148); FL(184) = FL(152);
        FL(272) = FL(16); FL(160) = FL(16);
        FL(164) = FL(20); FL(276) = FL(20);
        FL(280) = FL(168);
        FL(288) = FL(176); FL(292) = FL(180); FL(296) = FL(184);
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
            : "=f"(dist) : "m"(SLOT(272)), "m"(SLOT(288)) : "$8");
        if (dist < radius) {
            if (dist <= inner)
                IN(32) = damage;
            else
                IN(32) = fptoui((float)damage - (dist - inner) * falloff);
            if (IN(32) > 0)
                actor_send_message(t, self, MSG_HIT, (int)VEC(32), 0);
        }
    }
    creature->health = 0;
}
