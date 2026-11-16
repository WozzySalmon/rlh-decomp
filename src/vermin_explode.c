/* vermin_explode 0x141f08: a vermin (or a type 0x3d actor) goes off. It spawns an explosion (type 0x3d: a big one
 * of damage 400, near 7, falloff 20, radius 5; otherwise size `scale`, radius 2 x scale, falloff 5, the vermin's
 * bounding radius as the blast's size), sets flag 0x80 and sends hit message 10 (hit type 4) to every actor of
 * filter 3 within the radius that has a clear line (height clamped into the actor's): the full damage within the
 * near distance, less (distance - near) x falloff beyond it, nothing at or under 0. (verified from the
 * disassembly)
 *
 * explosion_spawn's actor copies 256 bytes of explosion_spawn's own frame, which holds the callee-saved registers
 * this function has at the call: they are pinned to the original's (s0 and s8 the damage, s3 the vermin, s5 / s6 /
 * s7 addresses in this frame; s1, s2, s4 and, in the type 0x3d case, s6 are the caller's, untouched), and the locals
 * are laid out as the original's frame (one block, addressed by the original's stack offsets). */
#include "vermin.h"
#include "creature.h"
#include "collision.h"
#include "maths.h"
#include "system.h"

/* Stays here: only lays out this function's 16-byte stack slots (sp+16 .. sp+0x130 of the original). */
typedef struct Slot16 { float f[4]; } Slot16;
#define VEC(off)  ((RwV3d *)((char *)F + (off) - 16))
#define FL(off)   (*(float *)((char *)F + (off) - 16))
#define IN(off)   (*(int *)((char *)F + (off) - 16))
#define BY(off)   ((unsigned char *)F + (off) - 16)
#define V3COPY(to, from) do { (to)->x = (from)->x; (to)->y = (from)->y; (to)->z = (from)->z; } while (0)
#define copy4(to, from) (*(unsigned int *)(to) = *(unsigned int *)(from))

void vermin_explode(float scale, Actor *vermin, int damage)
{
    Slot16 F[18] __attribute__((aligned(16)));
    RwV3d *p;
    Actor *other;
    float full;
    register int s0 asm("$16") = damage;
    register Actor *self asm("$19") = vermin;
    register int dmg asm("$30") = damage;
    register RwV3d *s5 asm("$21");
    register RwV3d *s7 asm("$23");
    register float near asm("$f21") = scale;
    register float falloff asm("$f22") = 5.0f;
    register float radius asm("$f20") = scale + scale;

    s7 = VEC(16);
    p = self->attach ? actor_target_position(self->attach) : &self->pos;
    V3COPY(s7, p);
    if (self->type == 0x3d) {
        register RwV3d *s2 asm("$18");

        radius = falloff;
        s2 = VEC(48);
        IN(32) = 0; IN(36) = 0; IN(40) = 0;
        IN(48) = 0; FL(52) = 0.1f; IN(56) = 0;
        IN(64) = 0; FL(68) = 0.5f; IN(72) = 0;
        copy4(BY(80), vermin_big_blast_colour_a);
        copy4(BY(96), vermin_big_blast_colour_b);
        near = 7.0f;
        falloff = 20.0f;
        dmg = 0x190;
        p = self->attach ? actor_target_position(self->attach) : &self->pos;
        s5 = VEC(144);
        FL(112) = p->x; FL(116) = p->y; FL(120) = p->z;
        V3COPY(VEC(128), VEC(48));
        V3COPY(VEC(144), VEC(64));
        V3COPY(VEC(160), VEC(32));
        copy4(BY(176), BY(80));
        copy4(BY(192), BY(96));
        explosion_spawn(near, 0.33333334f, 1.0f, VEC(112), 0, VEC(128), s5,
                        *(unsigned int *)BY(176), *(unsigned int *)BY(192), VEC(160), 0, 0);
    } else {
        register RwV3d *s6 asm("$22");

        s6 = VEC(32);
        IN(32) = 0; FL(36) = 1.0f;
        FL(52) = 0.33333334f; FL(68) = 0.1f;
        IN(40) = 0; IN(48) = 0; IN(56) = 0; IN(64) = 0; IN(72) = 0;
        copy4(BY(80), vermin_blast_colour_a);
        copy4(BY(96), vermin_blast_colour_b);
        p = self->attach ? actor_target_position(self->attach) : &self->pos;
        s5 = VEC(144);
        FL(112) = p->x; FL(116) = p->y;
        FL(120) = p->z;
        V3COPY(VEC(208), VEC(64));
        V3COPY(VEC(224), VEC(32));
        FL(128) = FL(112); FL(132) = p->y - 0.5f; FL(136) = FL(120);
        V3COPY(VEC(144), VEC(48));
        V3COPY(VEC(160), VEC(208));
        V3COPY(VEC(176), VEC(224));
        copy4(BY(240), BY(80));
        copy4(BY(256), BY(96));
        explosion_spawn(self->bounding_radius, 2.25f, 5.5f, VEC(128), 4, VEC(144), VEC(160),
                        *(unsigned int *)BY(240), *(unsigned int *)BY(256), VEC(176), 0, 0);
        asm volatile("" : : "r"(s6));
    }
    self->flags |= 0x80;
    IN(36) = 4;
    IN(40) = 0;
    {
        register ActorQuery *s2q asm("$18") = (ActorQuery *)VEC(48);

        actor_query_set_options(actor_query_init_ret(s2q, 0, s7, radius, 360.0f), 1);
        actor_query_set_filter(s2q, 3);
        full = (float)dmg;
        while ((other = actor_query_iterate(s2q)) != 0) {
            if (other == self)
                continue;
            p = other->attach ? actor_target_position(other->attach) : &other->pos;
            V3COPY(s5, p);
            if (s5->y < s7->y) {
                float top = s5->y + other->height;

                if (top < s7->y)
                    s5->y = top;
                else
                    s5->y = s7->y;
            }
            if (collision_line_clear(s5, s7)) {
                float d = vu0_distance(s7, s5);

                if (d <= near)
                    IN(32) = dmg;
                else
                    IN(32) = (int)(unsigned int)(full - (d - near) * falloff);
                if (IN(32) > 0)
                    actor_send_message(other, self, MSG_HIT, (int)VEC(32), 0);
            }
        }
    }
    asm volatile("" : : "r"(s0));
}
