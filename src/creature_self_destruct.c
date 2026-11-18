/* creature_self_destruct 0x11cba0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the two
 * BlastData words written in actor_create's data argument make the allocator hold a0 and a1 over the stores, so 99
 * goes to a3 and the section to a1 as in the original).
 * The creature blows up. Turns off its gravity and tells its target (message 0x4a); takes the next of 16 fade
 * records (the old user of that slot is let go), sized by its pose's height x 1.5;
 * makes the blast actor (kind 0x19) at its position and matrix; the floor below (10 units) goes into the record; plays sound 243;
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
/* Named views of the original's 368-byte frame. F stays the frame's storage; these
 * casts only name the fields this function touches. */
typedef struct {
    RwV3d pmin; float pad_min;
    RwV3d pmax; float pad_max;
    RwV3d pos; float pad_pos;
    Mat8 matrix;
    BlastData data; char pad_data[12];
    RwV3d floor_at; float pad_floor;
    RwV3d v1; float pad_v1;
    RwV3d v2; float pad_v2;
    Col4 colour; char pad_colour[12];
    Col4 faded_colour; char pad_faded_colour[12];
    RwV3d src_pos; float pad_src_pos;
    RwV3d blast_pos; float pad_blast_pos;
    RwV3d v1_copy; float pad_v1_copy;
    RwV3d v2_copy; float pad_v2_copy;
    RwV3d v3_copy; float pad_v3_copy;
    Col4 colour_copy; char pad_colour_copy[12];
    Col4 faded_copy; char pad_faded_copy[12];
} Frame;
#define NAMED ((Frame *)F)
#define FL(off)   (*(float *)((char *)F + (off) - 16))
#define IN(off)   (*(int *)((char *)F + (off) - 16))
#define VEC(off)  ((RwV3d *)((char *)F + (off) - 16))
#define MAT(off)  ((Mat8 *)((char *)F + (off) - 16))
#define BY(off)   ((unsigned char *)F + (off) - 16)
#define COL(off)  ((Col4 *)((char *)F + (off) - 16))
/* The 52-byte actor_create data block starts at F + 112. */
#define BDATA ((BlastData *)((char *)F + 112))
#define copy4(to, from) (*(unsigned int *)(to) = *(unsigned int *)(from))
#define V3COPY(to, from) do { (to)->x = (from)->x; (to)->y = (from)->y; (to)->z = (from)->z; } while (0)
/* d is creature's data block (+0x168); get the creature back from it to name its fields. */
#define ACTOR_OF(d) ((Creature *)((char *)(d) - 0x168))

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
    ACTOR_OF(d)->partner = (int *)&creature_blast_slots[creature_blast_next];
    anim_pose_bounds(creature->anim, &NAMED->pmin, &NAMED->pmax);
    height = (NAMED->pmax.y - NAMED->pmin.y) * 1.5f;
    src = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    NAMED->pos.x = src->x;
    NAMED->pos.y = src->y;
    NAMED->pos.z = src->z;
    actor_joint_world_position((Actor *)creature, 1094, &NAMED->pos);
    m = creature->attach ? (Mat8 *)path_point_position(creature->attach) : (Mat8 *)&creature->back_axis;
    NAMED->matrix = *m;
    memset((char *)BDATA, 0, 52);
    zero = 0.0f;
    one = 1.0f;
    tenth = 0.1f;
    sec = ACTOR_WORLD_SECTION(ACTOR_OF(d));
    BDATA->word_14 = 0x131234;
    cnt255 = 255;
    BDATA->word_18 = cnt255;
    *(float *)&BDATA->word_2c = 0.00166666671f;
    cnt99 = 99;
    BDATA->word_1c = zero;
    BDATA->word_20 = tenth;
    BDATA->word_24 = 0;
    BDATA->word_28 = one;
    BDATA->word_30 = one;
    /* The section and 99 are set in actor_create's data argument: the original's
     * register allocation keeps them out of a0 and a1 across the call. */
    blast = actor_create(0x19, 99, &NAMED->pos, (RwMatrix *)&NAMED->matrix,
                         (BDATA->section = sec, BDATA->word_0c = cnt99, (char *)BDATA), 0, 0);
    fade = (DeadFade *)ACTOR_OF(d)->partner;
    radius = ACTOR_FIELD(creature, float, 0x130);
    at = &NAMED->floor_at;
    fade->rate = 0.015f;
    fade->depth = height;
    fade->progress = zero;
    *(void **)&fade->active = (void *)creature;   /* nudge: the original holds this store until after the float loads */
    blast->flags &= ~8;
    NAMED->floor_at.x = NAMED->pos.x;
    NAMED->floor_at.y = NAMED->pos.y;
    NAMED->floor_at.z = NAMED->pos.z;
    fade->base_y = collision_floor_height_below(at, 0, 10.0f);
    fade->actor = blast;
    actor_play_sound(243, (Actor *)creature, 0, zero, zero, 0);
    ACTOR_FIELD(blast, float, 0x190) = radius;
    slot = ACTOR_OF(d)->death_effect;
    creature_blast_next = (creature_blast_next + 1) % 16;
    if (slot) {
        fade->rate = fade->rate + fade->rate;
        ((int (*)(Actor *, int, RwV3d *, int, int, float))effect_start)(
            (Actor *)creature, slot, &NAMED->pos, 0, 0, zero);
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
        NAMED->floor_at.x = zero; at->y = one; NAMED->floor_at.z = zero;
        NAMED->v1.x = zero; NAMED->v1.y = 0.33333334f; NAMED->v1.z = zero;
        NAMED->v2.x = zero; NAMED->v2.y = tenth; NAMED->v2.z = zero;
        mid_colour = 0x28; high_colour = 0xc0;
        NAMED->colour.b[2] = mid_colour; NAMED->colour.b[3] = high_colour;
        NAMED->colour.b[1] = 5; NAMED->colour.b[0] = 5;
        NAMED->faded_colour = NAMED->colour;
        NAMED->faded_colour.b[3] = 0x80;
        src2 = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        px = src2->x;
        *(volatile float *)&NAMED->src_pos.x = px;   /* nudge: the original stores these before the other copies */
        ax = NAMED->v1.x;
        py = src2->y;
        *(volatile float *)&NAMED->src_pos.y = py;
        ay = NAMED->v1.y; az = NAMED->v1.z; pz = src2->z;
        bx = NAMED->v2.x; by = NAMED->v2.y; bz = NAMED->v2.z;
        cx = NAMED->floor_at.x; cy = NAMED->floor_at.y; cz = NAMED->floor_at.z;
        NAMED->src_pos.z = pz;
        NAMED->src_pos.y = py - 0.5f;
        NAMED->blast_pos.x = px;
        NAMED->blast_pos.y = py - 0.5f;
        NAMED->blast_pos.z = pz;
        NAMED->v1_copy.x = ax; NAMED->v1_copy.y = ay; NAMED->v1_copy.z = az;
        NAMED->v2_copy.x = bx; NAMED->v2_copy.y = by; NAMED->v2_copy.z = bz;
        NAMED->v3_copy.x = cx; NAMED->v3_copy.y = cy; NAMED->v3_copy.z = cz;
        NAMED->colour_copy = NAMED->colour;
        NAMED->faded_copy = NAMED->faded_colour;
        ((ExplosionSpawn4)explosion_spawn)(radius, 2.25f, 5.5f, &NAMED->blast_pos, 4, &NAMED->v1_copy, &NAMED->v2_copy,
                                           *(Colour4 *)(char *)&NAMED->colour_copy, *(Colour4 *)(char *)&NAMED->faded_copy, &NAMED->v3_copy, 0, 0);
    }
}
