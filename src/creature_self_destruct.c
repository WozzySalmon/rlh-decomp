/* creature_self_destruct 0x11cba0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the two BlastData words written in actor_create's data argument make the allocator hold a0 and a1 over the stores, so 99 goes to a3 and the section to a1 as in the original).
 * The creature blows up. Turns off its
 * gravity and tells its target (message 0x4a); takes the next of 16 fade
 * records (the old user of that slot is let go), sized by its pose's
 * height x 1.5; makes the blast actor (kind 0x19) at its position and
 * matrix; the floor below (10 units) goes into the record; plays sound 243;
 * then, with an effect id in death_effect, starts that effect (the fade
 * rate doubled), else spawns an explosion half a unit below it. */
#include "creature.h"
#include "maths.h"
#include "collision.h"

OWN(0x40f67c, int creature_blast_next);   /* creature.h names it */

typedef struct Slot16 { float f[4]; } Slot16;
typedef struct { unsigned char c[4]; } Colour4;
typedef void (*ExplosionSpawn4)(float, float, float, RwV3d *, int, RwV3d *, RwV3d *,
                                Colour4, Colour4, RwV3d *, Actor *, int);
typedef struct Col4 { unsigned char b[4]; } Col4;   /* alignment 1: a 4-byte struct copy is lwl/lwr */
typedef struct Mat8 { long align8[0]; RwMatrix matrix; } Mat8;   /* RwMatrix as 8-aligned: the copy is ld/sd */
#define FL(off)   (*(float *)((char *)F + (off) - 16))
#define IN(off)   (*(int *)((char *)F + (off) - 16))
#define VEC(off)  ((RwV3d *)((char *)F + (off) - 16))
#define MAT(off)  ((Mat8 *)((char *)F + (off) - 16))
#define BY(off)   ((unsigned char *)F + (off) - 16)
#define COL(off)  ((Col4 *)((char *)F + (off) - 16))
#define copy4(to, from) (*(unsigned int *)(to) = *(unsigned int *)(from))
#define V3COPY(to, from) do { (to)->x = (from)->x; (to)->y = (from)->y; (to)->z = (from)->z; } while (0)
#define D(type, off) (*(type *)(d + (off)))

void creature_self_destruct(Creature *creature)
{
    Slot16 F[23] __attribute__((aligned(16)));   /* the original's frame, sp+16 .. sp+383 */
    char *d = (char *)creature + 0x168;
    Creature *old;
    Actor *blast;
    DeadFade *fade;
    register RwV3d *src asm("$2");   /* nudge: the first source pointer is v0 */
    RwV3d *src2;
    Mat8 *m;
    register float zero __asm__("$f20");   /* nudge: the original holds 0.0 in $f20 throughout */
    register float one __asm__("$f21");   /* nudge: the original holds 1.0 in $f21 throughout */
    register float tenth __asm__("$f24");   /* nudge: the original holds 0.1 in $f24 throughout */
    RwV3d *at;
    float height, radius;
    int slot;
    int sec;
    int cnt99;
    register int cnt255 asm("$3");   /* nudge: original's 255 constant register */
    register int mid_colour asm("$2");    /* nudge: original's 0x28 byte constant register */
    register int high_colour asm("$3");   /* nudge: original's 0xc0 byte constant register */

    actor_disable_gravity((Actor *)creature);
    creature->held[4] = 0;
    if (creature->target)
        actor_send_message(creature->target, (Actor *)creature, 0x4a, 0, 0);
    old = (Creature *)creature_blast_slots[creature_blast_next].active;
    if (old) {
        old->partner = 0;
        old->flags &= ~0x1000000;
    }
    D(int *, 0xd4) = (int *)&creature_blast_slots[creature_blast_next];
    anim_pose_bounds(creature->anim, VEC(16), VEC(32));
    height = (FL(36) - FL(20)) * 1.5f;
    src = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    FL(48) = src->x;
    FL(52) = src->y;
    FL(56) = src->z;
    actor_joint_world_position((Actor *)creature, 1094, VEC(48));
    m = creature->attach ? (Mat8 *)path_point_position(creature->attach) : (Mat8 *)&creature->back_axis;
    *MAT(64) = *m;
    memset(BY(128), 0, 52);
    zero = 0.0f;
    one = 1.0f;
    tenth = 0.1f;
    sec = D(int, 4);
    IN(148) = 0x131234;
    cnt99 = 99;
    cnt255 = 255;
    IN(152) = cnt255;
    FL(172) = 0.00166666671f;
    FL(156) = zero;
    FL(160) = tenth;
    IN(164) = 0;
    FL(168) = one;
    FL(176) = one;
    /* The section word (+0x84) and the 99 (+0x8c) are the last two data words,
     * and they are written in the call's data argument rather than up with the
     * others: with the argument set-up ahead of them the allocator finds a0 and
     * a1 busy over the stores and keeps the 99 in a3 and the section in a1, as
     * the original does (inferred from -dl/-dg: written as plain statements, 99
     * takes a0, 2 words off; verified: this file matches, 295 words). */
    blast = actor_create(0x19, 99, VEC(48), (RwMatrix *)MAT(64),
                         (IN(132) = sec, IN(140) = cnt99, BY(128)), 0, 0);
    fade = (DeadFade *)D(int *, 0xd4);
    radius = ACTOR_FIELD(creature, float, 0x130);
    at = VEC(192);
    fade->rate = 0.015f;
    fade->depth = height;
    fade->progress = zero;
    *(void **)&fade->active = (void *)creature;   /* nudge: the original holds this store until after the float loads */
    blast->flags &= ~8;
    FL(192) = FL(48);
    FL(196) = FL(52);
    FL(200) = FL(56);
    fade->base_y = collision_floor_height_below(at, 0, 10.0f);
    fade->actor = blast;
    actor_play_sound(243, (Actor *)creature, 0, zero, zero, 0);
    ACTOR_FIELD(blast, float, 0x190) = radius;
    slot = D(int, 0x40);
    creature_blast_next = (creature_blast_next + 1) % 16;
    if (slot) {
        fade->rate = fade->rate + fade->rate;
        ((int (*)(Actor *, int, RwV3d *, int, int, float))effect_start)(
            (Actor *)creature, slot, VEC(48), 0, 0, zero);
    } else {
        register float px asm("$f9");   /* nudge: original's home for this copy */
        register float ax asm("$f11");   /* nudge: original's home for this copy */
        register float py asm("$f0");   /* nudge: original's home for this copy */
        register float ay asm("$f10");   /* nudge: original's home for this copy */
        register float az asm("$f8");   /* nudge: original's home for this copy */
        register float pz asm("$f7");   /* nudge: original's home for this copy */
        register float bx asm("$f1");   /* nudge: original's home for this copy */
        register float by asm("$f2");   /* nudge: original's home for this copy */
        register float bz asm("$f3");   /* nudge: original's home for this copy */
        register float cx asm("$f4");   /* nudge: original's home for this copy */
        register float cy asm("$f5");   /* nudge: original's home for this copy */
        register float cz asm("$f6");   /* nudge: original's home for this copy */
        FL(192) = zero; at->y = one; FL(200) = zero;
        FL(208) = zero; FL(212) = 0.33333334f; FL(216) = zero;
        FL(224) = zero; FL(228) = tenth; FL(232) = zero;
        mid_colour = 0x28; high_colour = 0xc0;
        COL(240)->b[2] = mid_colour; COL(240)->b[3] = high_colour;
        COL(240)->b[1] = 5; COL(240)->b[0] = 5;
        *COL(256) = *COL(240);
        COL(256)->b[3] = 0x80;
        src2 = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        px = src2->x;
        *(volatile float *)&FL(272) = px;   /* nudge: the original stores these before the other copies */
        ax = FL(208);
        py = src2->y;
        *(volatile float *)&FL(276) = py;
        ay = FL(212); az = FL(216); pz = src2->z;
        bx = FL(224); by = FL(228); bz = FL(232);
        cx = FL(192); cy = FL(196); cz = FL(200);
        FL(280) = pz;
        FL(276) = py - 0.5f;
        FL(288) = px;
        FL(292) = py - 0.5f;
        FL(296) = pz;
        FL(304) = ax; FL(308) = ay; FL(312) = az;
        FL(320) = bx; FL(324) = by; FL(328) = bz;
        FL(336) = cx; FL(340) = cy; FL(344) = cz;
        *COL(352) = *COL(240);
        *COL(368) = *COL(256);
        ((ExplosionSpawn4)explosion_spawn)(radius, 2.25f, 5.5f, VEC(288), 4, VEC(304), VEC(320),
                                           *(Colour4 *)BY(352), *(Colour4 *)BY(368), VEC(336), 0, 0);
    }
}
