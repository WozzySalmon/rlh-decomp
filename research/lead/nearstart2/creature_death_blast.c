/* creature_death_blast 0x11f028: a creature of a blast type dies in an explosion (verified from the
 * disassembly; roles inferred). With an effect id in field_1ac it starts that effect, else spawns an
 * explosion at its centre (types 41, 56, 57: big, sound 294-296; types 35, 28: small, 0.5 below the
 * body, sound 297-299). Sets actor flag 0x80, then sends message 10 (a hit of type 4) to every actor of
 * filter 0xa7 in the radius with a clear line: full damage within the inner radius, less beyond it,
 * none past the radius. Health goes to 0. A type listed in none of those leaves the radii and the
 * damage in the registers the caller left them in (verified: the bounds tests read $f20-$f22 and the
 * damage word $21 without writing them on that path).
 *
 * The locals are laid out as the original's frame (one block, by the original's stack offsets) since
 * explosion_spawn and the hit messages reach actor_init, which copies the stack above its caller. */
#include "creature.h"
#include "attach.h"
#include "collision.h"
#include "system.h"
#include "rand.h"

typedef struct Slot16 { float f[4]; } Slot16 __attribute__((aligned(16)));
typedef struct Colour4 { unsigned char c[4]; } Colour4;
#define VEC(off)  ((RwV3d *)((char *)F + (off) - 16))
#define FL(off)   (*(float *)((char *)F + (off) - 16))
#define IN(off)   (*(int *)((char *)F + (off) - 16))
#define BY(off)   ((unsigned char *)F + (off) - 16)
#define KD(type, off) (*(type *)(d + (off)))   /* creature.h's field off the kind's record base */
#define C4(off)   (*(Colour4 *)((char *)F + (off) - 16))
#define V8        ((float *)((char *)F + 272 - 16))
#define SLOT(off) (F[((off) - 16) / 16])
#define V3COPY(to, from) do { (to)->x = (from)->x; (to)->y = (from)->y; (to)->z = (from)->z; } while (0)

/* explosion_spawn is declared with the colours as words (its own matched C stores them as words), but its
 * callers pass them as a 4-byte record by value (verified: both arms mask each with a 64-bit 0xffffffff),
 * so the call goes through a function type whose colour parameters are that record. */
typedef void (*ExplosionSpawnRGBA)(float radius, float f13, float f14, RwV3d *pos, int a1, RwV3d *v1,
                                   RwV3d *v2, Colour4 colour_a, Colour4 colour_b, RwV3d *v3,
                                   Actor *source, int joint);

/* The VU0 distance as this file inlines it (the batch r615/r785 shape): one 16-byte-aligned float[8] at
 * sp+272 whose second point is at v[4..6], the words filled through a pointer pinned to s1 (the register the
 * original's stores use, which also stops the caller's copies being forwarded), and the root's bits through
 * v0. */
static __inline__ float blast_distance(float *a, float *b)
{
    float r;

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
        : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
    return r;
}

void creature_death_blast(Creature *creature)
{
    Slot16 F[18] __attribute__((aligned(16)));   /* sp+16 .. sp+303 */
    Actor *self = (Actor *)creature;
    char *d = ACTOR_DATA(self);          /* the kind's own record: the original builds this base once */
    RwV3d *p;
    ActorQuery *query;
    Actor *t;
    float inner, radius, falloff, dist;
    int damage, type;
    register float *pa asm("$17");   /* nudge: the original fills the VU0 block through s1 */

    actor_send_message(self, self, 0x7e, (int)VEC(16), 0);
    if (KD(int, 0x44)) {            /* field_1ac */
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        effect_start(self, KD(int, 0x44), 0.0f, p, 0, 0);
    }
    type = creature->type;
    if (type == 41 || type == 57 || type == 56) {
        if (type == 41) {
            radius = inner = 5.0f;
            falloff = 20.0f;
            damage = (int)(KD(float, 0xa4) * 600.0f);   /* gun_damage_scale */
        } else {
            radius = 2.5f;
            inner = 1.5f;
            falloff = 5.0f;
            damage = (int)(KD(float, 0xa4) * 20.0f);
        }
        if (KD(int, 0x44) == 0) {
            FL(68) = 0.10000000149011612f;
            FL(84) = 0.5f;
            IN(32) = 0; IN(36) = 0; IN(64) = 0; IN(72) = 0; IN(80) = 0; IN(88) = 0; IN(40) = 0;
            C4(96) = *(Colour4 *)creature_blast_colour_a;
            C4(112) = *(Colour4 *)creature_blast_colour_b;
            V3COPY(VEC(128), VEC(16));
            V3COPY(VEC(144), VEC(64));
            V3COPY(VEC(160), VEC(80));
            V3COPY(VEC(176), VEC(32));
            C4(192) = C4(96);
            C4(208) = C4(112);
            ((ExplosionSpawnRGBA)explosion_spawn)(inner, 0.333f, 1.0f, VEC(128), 0, VEC(144), VEC(160),
                                                  C4(192), C4(208), VEC(176), 0, 0);
        }
        actor_play_sound(rand_int_range(294, 296), self, 0, 0.0f, 0.0f, 0);
    } else if (type == 35 || type == 28) {
        radius = 2.5f;
        inner = 1.5f;
        falloff = 5.0f;
        damage = (int)(KD(float, 0xa4) * 20.0f);
        if (KD(int, 0x44) == 0) {
            FL(36) = 1.0f;
            FL(52) = 0.3333333432674408f;
            FL(68) = 0.10000000149011612f;
            IN(32) = 0; IN(40) = 0; IN(48) = 0; IN(56) = 0; IN(64) = 0; IN(72) = 0;
            C4(80) = *(Colour4 *)creature_blast_colour_c;
            C4(96) = *(Colour4 *)creature_blast_colour_d;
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
            *(Slot16 *)BY(176) = SLOT(224);   /* the original copies this one as 16 bytes (ld/sd) */
            C4(240) = C4(80);
            C4(256) = C4(96);
            ((ExplosionSpawnRGBA)explosion_spawn)(1.5f, 2.25f, 5.5f, VEC(128), 4, VEC(144), VEC(160),
                                                  C4(240), C4(256), VEC(176), 0, 0);
        }
        actor_play_sound(rand_int_range(297, 299), self, 0, 0.0f, 0.0f, 0);
    }
    IN(36) = 4;
    creature->flags |= 0x80;
    IN(40) = 0;
    query = (ActorQuery *)VEC(48);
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
        pa = V8;
        pa[0] = FL(16); FL(160) = FL(16);
        FL(164) = FL(20); pa[1] = FL(20);
        pa[2] = FL(168);
        pa[4] = FL(176); pa[5] = FL(180); pa[6] = FL(184);
        dist = blast_distance(pa, (float *)((char *)F + 272));
        if (dist < radius) {
            if (dist <= inner)
                IN(32) = damage;
            else
                IN(32) = fptoui((float)damage - (dist - inner) * falloff);
            if (IN(32) > 0)
                actor_send_message(t, self, 10, (int)VEC(32), 0);
        }
    }
    creature->health = 0;
    __asm__ __volatile__("" : "+m"(F) : : "s0", "s1", "s2", "s3", "s4", "s5", "$f20", "$f21", "$f22");
}
