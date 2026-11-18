/* boss5c_attack 0x10f2d0: UNCHECKED (match_check.py: NO MATCH, 30 words differ, ours 480 words, original 480; the
 * phase-3 component loads and products sit in other float registers, the z sum in $f20 where the original has $f0,
 * and its END.x scratch store goes through $f0 instead of straight from the x sum; the trace block puts the BOSS.y
 * store before the a1/a2 argument moves and delays START.z).
 * The strike of boss 0x5c, run each update by boss5c_update in phases 3 and 4
 * (the port's note, inferred). Works out the flat unit direction to the
 * player and the boss's own forward axis (read through its attach record's
 * matrix when it has one), and asks the player message 113 (answer in a
 * local). Its aim is the forward axis, or in phase 3 the forward axis x 15
 * plus the direction to the player; flattened (y = 0) and made a unit vector
 * on VU0. Its reach is the armour record's word +8 (x 1.5 outside phase 3)
 * plus the body radius. It traces a ray 0.5 above the boss along the aim:
 * on a world hit it stops a radius short of the hit and reflects the aim in
 * the surface; else a segment query (limit 2.0, mode 26) for an actor other
 * than the player turns the aim round, and the boss moves one reach along it.
 * It then follows the player's position (last_pos), sets the body there, faces
 * along the aim (matrix_from_direction, flags2 0x40000) and, if the player's
 * answer was 0: within 2.0 of the player hits it twice (message 10: {1, 12, 0}
 * then the armour's word +0xa4 x 100 + 0.5 as damage), raises
 * boss5c_timer to 1.5 at least and goes to phase 4; in phase 3 within 3.0 and
 * facing the player (dot > 0.99) sets phase 4 and boss5c_timer to
 * 4.5 / (1.5 x reach x 30) (inferred). */
#include "creature_update.h"
#include "camera_actor.h"
#include "collision.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "body.h"
#include "maths.h"

/* The original's locals are one 0x110-byte frame in 16-byte slots, reused by it for different things (verified: the
 * offsets in the disassembly); V(offset) is the vector at a slot offset, the way ammo_detonate.c does. The answer
 * is a separate int at +0x100, after the frame's 56 floats. */
#define V(off) ((RwV3d *)((char *)frame + (off)))
#define BOSS V(0x00)         /* the boss's position, then moved along the aim */
#define PLAYER V(0x10)       /* the player's position */
#define TOWARD V(0x20)       /* the flat unit direction to the player */
#define FORWARD V(0x30)      /* the boss's forward axis; the first unit vector's scratch slot is here too */
#define AIM V(0x40)          /* the aim, a flat unit vector */
#define END V(0x50)          /* the end of the trace; the aim's unit vector's scratch is here too */
#define SCALED V(0x60)       /* the aim x a length; the world hit's point */
#define HIT_NORMAL V(0x70)   /* the world hit's normal */
#define START V(0x80)        /* the trace's start; the new facing's matrix is here (0x80 to 0xc0) */
#define END2 V(0x90)
#define AT3 V(0xa0)
#define AIM_COPY V(0xb0)

/* camera_vu0_normalize's instructions on a vector copied through an aligned scratch slot reached by a register,
 * and back (verified: the original does it). A macro, so the slot pointer is a variable of its own (a pointer
 * parameter is folded into every access and the register-based y and z stores of the original are lost). A plain
 * compound block, not do/while(0): a loop label here 8-aligns the else arm and adds a pad word. */
#define UNIT_VECTOR(vec, slot)                          \
    {                                                   \
        RwV3d *t = (slot);                              \
        t->x = (vec)->x;                                \
        t->y = (vec)->y;                                \
        t->z = (vec)->z;                                \
        __asm__ __volatile__(                           \
            "lqc2 $vf5, 0(%0)\n\t"                       \
            "vmul.xyz $vf4, $vf5, $vf5\n\t"             \
            "vaddy.x $vf4, $vf4, $vf4\n\t"              \
            "vaddz.x $vf4, $vf4, $vf4\n\t"              \
            "vrsqrt Q, $vf0w, $vf4x\n\t"                \
            "vwaitq\n\t"                                \
            "vmulq.xyz $vf5, $vf5, Q\n\t"               \
            "vnop\n\t"                                  \
            "sqc2 $vf5, 0(%0)\n\t"                      \
            : : "r"(t) : "memory");                     \
        (vec)->x = t->x;                                \
        (vec)->y = t->y;                                \
        (vec)->z = t->z;                                \
    }

/* maths.h's vu0_distance with the two caller slots and the inline's own aligned pair, reached by a register.
 * The second copy is kept as stores and reloads, the way the original fills its 16-byte-aligned pair. */
static __inline__ float distance_via(RwV3d *a, RwV3d *b, RwV3d *ta, RwV3d *tb)
{
    float r;
    float v[8] __attribute__((aligned(16)));
    /* nudge: the original stores the second scratch vector through $3. */
    register float *vp asm("$3");
    vp = v;

    ta->x = a->x;
    ta->y = a->y;
    ta->z = a->z;
    tb->x = b->x;
    tb->y = b->y;
    tb->z = b->z;
    vp[0] = ta->x;
    vp[1] = ta->y;
    vp[2] = ta->z;
    vp[4] = tb->x;
    vp[5] = tb->y;
    vp[6] = tb->z;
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
        : "=f"(r) : "r"(vp), "r"(vp + 4) : "$2", "memory");
    return r;
}

/* The original copies each matrix row word by word through two pointers (an inline helper: it keeps the loads and
 * stores of one row together). */
static __inline__ void copy_row(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void boss5c_attack(Creature *creature)
{
    Actor *self = (Actor *)creature;
    char *block;
    float frame[56] __attribute__((aligned(16)));
    int answer;
    RwV3d *p, *q, *pb, *pp, *pl;
    float reach, radius, dist;
    Actor *found;

    pb = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    BOSS->x = pb->x;
    BOSS->y = pb->y;
    BOSS->z = pb->z;
    /* The ternary is kept in a local: the original copies the call's answer into one pointer in the join
     * and adds 144 to that pointer in the else arm (verified in the disassembly). */
    { RwV3d *ppv;
    ppv = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    pp = ppv; }
    block = ACTOR_DATA(creature);

    PLAYER->x = pp->x;
    PLAYER->y = pp->y;
    PLAYER->z = pp->z;
    /* The two components are read into locals before the subtractions, as the original does. */
    { float bx; float bz;
    bx = BOSS->x;
    bz = BOSS->z;
    TOWARD->z = PLAYER->z - bz;
    TOWARD->y = 0.0f;
    TOWARD->x = PLAYER->x - bx; }
    UNIT_VECTOR(TOWARD, FORWARD);
    if (creature->attach) {
        RwV3d *pt;
        p = &self->forward;
        q = path_point_position(creature->attach);
        pt = (RwV3d *)((char *)q + 32);
        FORWARD->x = pt->x;
        FORWARD->y = pt->y;
        FORWARD->z = pt->z;
    } else {
        p = &self->forward;
        FORWARD->x = p->x;
        FORWARD->y = p->y;
        FORWARD->z = p->z;
    }
    actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&answer, 0);
    if (*(int *)(block + 0xf0) == 3) {
        /* The original's components run x, y, z, in that order, for the products and for the sums (verified: the
         * loads and adds at 0x10f464-0x10f494). Only the order changes here; each component ends with the same value. */
        float sx;
        float sy;
        float sz;
        float ex;
        float ey;
        float ez;
        asm volatile("" : : "f"(ez)); /* nudge: one more reference changes ez register allocation */
        AIM->y = 0.0f;
        sx = FORWARD->x * 15.0f;
        sy = FORWARD->y * 15.0f;
        sz = FORWARD->z * 15.0f;
        SCALED->x = sx;
        SCALED->y = sy;
        SCALED->z = sz;
        ex = SCALED->x + TOWARD->x;
        ey = SCALED->y + TOWARD->y;
        ez = SCALED->z + TOWARD->z;
        END->x = ex;
        END->y = ey;
        END->z = ez;
        AIM->x = ex;
        AIM->z = ez;
        asm("" : "=f"(ex) : "0"(ex)); /* nudge: a second set of ex keeps the scratch END.x store */
        UNIT_VECTOR(AIM, END);
        reach = creature->armor->field_08;
    } else {
        AIM->x = FORWARD->x;
        AIM->y = 0.0f;
        AIM->z = FORWARD->z;
        UNIT_VECTOR(AIM, END);
        reach = creature->armor->field_08 * 1.5f;
    }
    {
        /* nudge: the original's float registers in the trace-setup block. */
        register float total asm("$f4");
        register float by asm("$f3");
        register float ax asm("$f5");
        register float ay asm("$f6");
        float az;
        register float half asm("$f0"); /* nudge: the 0.5 constant is in f0 */
        float bx;
        float bz;
        radius = body_radius(self);
        total = reach + radius;
        half = 0.5f;
        by = BOSS->y + half;
        START->x = BOSS->x;
        START->y = by;
        START->z = BOSS->z;
        ax = AIM->x;
        ay = AIM->y;
        az = AIM->z;
        SCALED->x = total * ax;
        SCALED->y = total * ay;
        SCALED->z = total * az;
        bx = BOSS->x;
        bz = BOSS->z;
        END->x = bx + SCALED->x;
        END->y = by + SCALED->y;
        END->z = bz + SCALED->z;
        END2->x = END->x;
        END2->y = END->y;
        END2->z = END->z;
        BOSS->y = by;
    }
    if (collision_trace_ray_surface(START, END2, V(0x60), HIT_NORMAL, 0, 0, 0, -1)) {
        END2->x = radius * AIM->x;
        END2->y = radius * AIM->y;
        END2->z = radius * AIM->z;
        START->x = SCALED->x - END2->x;
        START->y = SCALED->y - END2->y;
        START->z = SCALED->z - END2->z;
        AT3->x = HIT_NORMAL->x;
        AT3->y = HIT_NORMAL->y;
        AT3->z = HIT_NORMAL->z;
        AIM_COPY->x = AIM->x;
        AIM_COPY->y = AIM->y;
        AIM_COPY->z = AIM->z;
        vec3_reflect(END2, AT3, AIM_COPY);
        AIM->x = END2->x;
        AIM->y = END2->y;
        AIM->z = END2->z;
    } else {
        found = actor_segment_query(2.0f, self, BOSS, END, START, 26);
        if (found && found != controlled_actor) {
            float nx = -AIM->x;
            float ny = -AIM->y;
            float nz = -AIM->z;
            AIM->x = nx;
            asm("" : "=m"(AIM->x) : "0"(AIM->x));
            AIM->y = ny;
            asm("" : "=m"(AIM->y) : "0"(AIM->y));
            AIM->z = nz;
            asm("" : "=m"(AIM->z) : "0"(AIM->z));
            /* Dead (END2 is overwritten below), but the original copies the turned aim there too. */
            END2->x = nx;
            END2->y = ny;
            END2->z = nz;
        }
        END2->x = reach * AIM->x;
        END2->y = reach * AIM->y;
        END2->z = reach * AIM->z;
        BOSS->x = BOSS->x + END2->x;
        BOSS->y = BOSS->y + END2->y;
        BOSS->z = BOSS->z + END2->z;
    }
    pl = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    self->last_pos.x = pl->x;
    { RwV3d *lp = &self->last_pos;
    lp->y = pl->y;
    lp->z = pl->z; }
    BOSS->y = self->last_pos.y;
    actor_set_body_position(self, BOSS);
    self->flags2 |= 0x40000;
    matrix_from_direction((RwMatrix *)START, AIM);
    /* The original copies each row word by word: its x as the actor's own field, y and z off a pointer to the row
     * (inferred: 0x10f7e0-0x10f834, one load per word, and the forward row uses the else arm's pointer). */
    copy_row(&self->right, START);
    copy_row(&self->up, V(0x90));
    p = &self->forward;
    copy_row(p, V(0xa0));
    dist = distance_via(BOSS, PLAYER, V(0xc0), V(0xd0));
    asm volatile("" ::: "memory"); /* nudge: the fence puts the answer load in v0 */
    if (answer)
        return;
    if (dist < 2.0f) {
        int *hit = (int *)&frame[48];

        *(int *)&frame[48] = 1;
        *(int *)&frame[49] = 12;
        *(int *)&frame[50] = 0;
        actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
        *(int *)&frame[48] = (int)(*(float *)(block + 0xa4) * 100.0f + 0.5f);
        *(int *)&frame[49] = 0;
        *(int *)&frame[50] = 0;
        actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
        if (boss5c_timer < 1.5f)
            boss5c_timer = 1.5f;
        *(int *)(block + 0xf0) = 4;
    } else if (*(int *)(block + 0xf0) == 3 && dist < 3.0f) {
        if (TOWARD->x * FORWARD->x + TOWARD->y * FORWARD->y + TOWARD->z * FORWARD->z > 0.99f) {
            *(int *)(block + 0xf0) = 4;
            boss5c_timer = 4.5f / (reach * 1.5f * 30.0f);
        }
    }
}
