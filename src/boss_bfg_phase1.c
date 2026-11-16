/* boss_bfg_phase1 0x10cdf0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since each VU0 block
 * reaches its frame slot in the register the original uses (the distance's cfc2 result is tied to the t pointer
 * and the slot is read through v0/v1, the length slot pointers are pinned to v0 in state 19 and a1 in state 39,
 * the normalize slot to v0), the state 19 frame test keeps 17 in one register (a named clip constant), the axis
 * copy's three loads are held before the negations by an empty volatile asm, and last_pos is stored through a
 * pointer).
 * Phase 1 of the BFG boss, run each update by boss_bfg_behaviour: a state machine on Creature.boss_phase (the data
 * block's word +0xf0; jump table at 0x3f5830, 40 entries, states 0, 16 to 19, 21 to 24, 28, 38 and 39). It always
 * returns 1 (verified). The BFG weapon actor is the pointer at data block +0x74 and is told what to do by messages
 * (141, 87, 73, 74, 1, 140 here); the shield (boss_shield) is asked message 114 (inferred: "is it still up").
 * When the update ends with the "done" flag set (health under 0.667 of the armour's count, or the attack picker
 * found nothing) it tells the world message 140 {2}, deletes the shield and goes idle in state 0 (verified).
 *  0   target = the player; tells the weapon 141, then runs state 16.
 *  16  health below 0.667 of its full count: done. Shield down: moves toward the target (run, speed 100), idle, 17;
 *      shield up: 21.
 *  17  shield down: turns to the target, then tells the weapon 87 (charge), state 18.
 *  18  asks the weapon (73); when it answers: clip 153, state 19.
 *  19  on clip frame 17: tells the weapon 1 (fire) and picks the turn side (+1 or -1) from the target's direction
 *      against the boss's right axis; after frame 17: asks the weapon (74); when it answers: state 16, clip 1;
 *      else rotates by the side times a rate from the player's armour word +8 over the distance (inferred: sweeps
 *      the aim across).
 *  21  boss_bfg_phase1_attack picks a new target (0 or no shield: done), state 22.
 *  22  like 16, with speed 2, state 23.
 *  23  near the player (target to player under 4): state 38; else turns to the target, state 21 or 24.
 *  24  waits for the shield to answer 7, state 28; done while the target answers.
 *  28  moves toward the target (walk, speed 5); then state 0.
 *  38  turns to the player; then clip 141, state 39.
 *  39  turns to the player; on the event frame hits him (message 10 {2, 12, 0}) when the target is within 4; else
 *      asks him 113 and, within 4, pushes him back; state 23 when the clip is done. */
#include "creature_update.h"
#include "cone.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "anim.h"
#include "maths.h"

OWN(0x40f5b8, Actor *boss_shield);
OWN(0x40f5b0, Actor *boss_bfg_target);
OWN(0x40f5bc, float boss_bfg_side);

/* The original's locals are one 0xe0-byte frame (sp -= 224): 16-byte vector slots, then the words of the messages
 * (verified: the offsets of the disassembly). */
#define V(off) ((RwV3d *)((char *)frame + (off)))

/* maths.h's vu0_distance with the by-value copies (s0, s1) in frame slots, then both operands in one aligned array t, the
 * second four floats on (verified: the original stores both through one base register). */
static __inline__ float distance_slots(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    register float *pa asm("$2");   /* nudge: the original reaches t and t+4 through v0 and v1 (verified: lqc2 0(v0),
                                       lqc2 0(v1)) and the reloads of the copied words need the pin (vu0a study) */
    float *tb = t + 4;
    float r;
    int q;   /* the root's bits on their way to the FPU, tied to t's register (the original's cfc2 v0: v0 is the
                freed t base there) */

    pa = t;
    s0->x = frame_a->x; s0->y = frame_a->y; s0->z = frame_a->z;
    s1->x = frame_b->x; s1->y = frame_b->y; s1->z = frame_b->z;
    pa[0] = s0->x; pa[1] = s0->y; pa[2] = s0->z;
    pa[4] = s1->x; pa[5] = s1->y; pa[6] = s1->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(q) : "1"(pa), "r"(tb) : "memory");
    return r;
}

/* The same distance, for state 39: there the original's a->x load lands in f0 (in states 19 and 23 it is f3 or
 * f0 of another block's allocation), so this site pins the value; everything else is as above. */
static __inline__ float distance_slots_f0(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    register float *pa asm("$2");   /* nudge: the original reaches t and t+4 through v0 and v1 (verified: lqc2 0(v0),
                                       lqc2 0(v1)) and the reloads of the copied words need the pin (vu0a study) */
    float *tb = t + 4;
    float r;
    register float ax asm("$f0");   /* nudge: the a->x value, in the register the original loads it into here */
    int q;   /* the root's bits on their way to the FPU, tied to t's register (the original's cfc2 v0: v0 is the
                freed t base there) */

    pa = t;
    ax = frame_a->x;
    s0->x = ax; s0->y = frame_a->y; s0->z = frame_a->z;
    s1->x = frame_b->x; s1->y = frame_b->y; s1->z = frame_b->z;
    pa[0] = ax; pa[1] = s0->y; pa[2] = s0->z;
    pa[4] = s1->x; pa[5] = s1->y; pa[6] = s1->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(q) : "1"(pa), "r"(tb) : "memory");
    return r;
}

/* maths.h's vu0_vec3_length with the point copied into the aligned slot t: the first store folds to sp, the
 * other two go through the slot's address (verified: swc1 (sp), 4(reg), 8(reg) with the z source reloaded). The
 * original reaches that address through a different register in each place it uses the block, so each place has its
 * own copy pinned: v0 in state 19 (this one, whose cfc2 then reuses v0), a1 in state 39 (the next). A plain pointer
 * local folds all three stores to sp offsets. */
static __inline__ float length_slots_v0(RwV3d *v, RwV3d *t)
{
    float r;
    int q;   /* the root's bits on their way to the FPU: a separate output, so cfc2 gets v0 (the original's) */
    register RwV3d *tt asm("$2");   /* nudge: the slot's address, in the register the original keeps it in */

    tt = t;
    tt->x = v->x; tt->y = v->y; tt->z = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(q) : "1"(tt) : "memory");
    return r;
}

/* The state 39 copy of the length above: the slot's address is in a1 there, and the cfc2 result in v0 (a1 is a
 * separate output, not tied to the slot pointer). */
static __inline__ float length_slots_a1(RwV3d *v, RwV3d *t)
{
    float r;
    int q;   /* the root's bits on their way to the FPU: a separate output, so cfc2 gets v0 (the original's) */
    register RwV3d *tt asm("$5");   /* nudge: the slot's address, in the register the original keeps it in */

    tt = t;
    tt->x = v->x; tt->y = v->y; tt->z = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=&r"(q) : "r"(tt) : "memory");
    return r;
}

/* v normalized through the aligned slot t (copied there, scaled on VU0, copied back) */
static __inline__ void normalize_slots(RwV3d *v, RwV3d *t)
{
    register RwV3d *tt asm("$2");   /* nudge: a pinned pointer, or the stores and the read-back fold to sp offsets
                                       (verified: the original stores 64(sp) then 4(v0)/8(v0) and reads 64(sp) then
                                       4(v0)/8(v0), with v0 the slot's address) */

    tt = t;
    tt->x = v->x; tt->y = v->y; tt->z = v->z;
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
        : : "r"(tt) : "memory");
    v->x = tt->x; v->y = tt->y; v->z = tt->z;
}

static __inline__ RwV3d *position_of(Actor *a)
{
    RwV3d *q;

    if (a->attach)
        q = actor_target_position(a->attach);
    else
        q = &a->pos;
    return q;
}
/* The original calls actor_send_message as a function returning nothing (verified: a reply word is read into v0 right after the
 * call, which GCC does only for a void callee); the cast keeps the one prototype. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)
#define POSITION_OF(a) position_of(a)
#define COPY_POS(off, a) { RwV3d *q_; if ((a)->attach) q_ = actor_target_position((a)->attach); else q_ = &(a)->pos; V(off)->x = q_->x; V(off)->y = q_->y; V(off)->z = q_->z; }

int boss_bfg_phase1(Creature *creature)
{
    Actor *self = (Actor *)creature;
    char *block = ACTOR_DATA(creature);
    int shield_up, m_weapon, m_ready, m_fired, m_target_up, m_target_up2, m_ask, m_push, m_done;
    float frame[28] __attribute__((aligned(16)));
    RwV3d *p;
    int done;
    float dist;

    shield_up = 0;
    if (boss_shield) {
        send_message(boss_shield, self, 114, (int)&shield_up, 0);
    } else {
        shield_up = 1;
    }
    done = 0;
    m_weapon = 0;
    switch (*(unsigned int *)(block + 0xf0)) {
    case 0: {
        Actor *weapon = *(Actor **)(block + 0x74);

        *(int *)(block + 0xf0) = 16;
        boss_bfg_target = controlled_actor;
        send_message(weapon, self, 141, (int)&m_weapon, 0);
        }
        /* fall through */
    case 16:
        if ((float)ACTOR_HEALTH(self) < (float)*(unsigned int *)(block + 0x18) * 0.667f) {
            done = 1;
            break;
        }
        if (shield_up == 0) {
            if (!boss_move_toward_target(creature, 1, 1, 0, 100.0f, boss_bfg_target))
                break;
            actor_start_idle(self);
            *(int *)(block + 0xf0) = 17;
        } else {
            *(int *)(block + 0xf0) = 21;
        }
        break;
    case 17:
        if (shield_up == 0) {
            if (!actor_turn_toward_point(self, POSITION_OF(boss_bfg_target), 0))
                break;
            *(int *)(block + 0xf0) = 18;
            send_message(*(Actor **)(block + 0x74), self, 87, 0, 0);
        } else {
            *(int *)(block + 0xf0) = 21;
        }
        break;
    case 18:
        send_message(*(Actor **)(block + 0x74), self, 73, (int)&m_ready, 0);
        if (m_ready == 0)
            break;
        actor_start_clip(self, 153, 17);
        *(int *)(block + 0xf0) = 19;
        break;
    case 19: {
        int frame_no = actor_clip_frame(self);
        float ny;
        int clip = 17;   /* the original keeps 17 in one register for both tests (li v1,17 / bne v0,v1 /
                            slt v0,v1,v0), which a constant written twice does not give */

        if (frame_no == clip) {
            send_message(*(Actor **)(block + 0x74), self, 1, 0, 0);
            COPY_POS(0, self);
            COPY_POS(16, boss_bfg_target);
            V(32)->x = V(16)->x - V(0)->x;
            V(32)->y = 0.0f;
            V(32)->z = V(16)->z - V(0)->z;
            if (self->attach) {
                register float nz asm("$f0"), nx asm("$f1"), py asm("$f2");   /* nudge: the original's three loads
                        land in f0 (z), f1 (x) and f2 (y) and are all negated before the stores */

                p = (RwV3d *)path_point_position(self->attach);
                nz = p->z; nx = p->x; py = p->y;
                __asm__ __volatile__("" : : "f"(py));   /* nudge: with py live before it, the three loads come
                                                           before the three negations, as the original's do */
                V(48)->z = -nz;
                V(48)->x = -nx;
                ny = -py;
            } else {
                RwV3d *r = &self->right;
                V(48)->x = -r->x;
                ny = -r->y;
                V(48)->z = -r->z;
            }
            V(48)->y = ny;
            __asm__ __volatile__("" ::: "memory");   /* nudge: the original stores y before the normalize copy loads */
            normalize_slots(V(32), V(64));
            if (V(32)->x * V(48)->x + V(32)->y * V(48)->y + V(32)->z * V(48)->z > 0.0f)
                boss_bfg_side = -1.0f;
            else
                boss_bfg_side = 1.0f;
        } else if (clip < frame_no) {
            send_message(*(Actor **)(block + 0x74), self, 74, (int)&m_fired, 0);
            if (m_fired != 0) {
                *(int *)(block + 0xf0) = 16;
                actor_start_clip(self, 1, 17);
            } else {
                COPY_POS(0, self);
                COPY_POS(16, boss_bfg_target);
                V(32)->x = V(16)->x - V(0)->x;
                V(32)->y = V(16)->y - V(0)->y;
                V(32)->z = V(16)->z - V(0)->z;
                dist = length_slots_v0(V(32), V(48));
                actor_rotate_y(self, (int)(boss_bfg_side * (ACTOR_ARMOR(controlled_actor)->field_08 * 0.9f) / dist * 2048.0f / 6.2831855f));
            }
        }
        break;
    }
    case 21: {
        Actor *t = boss_bfg_phase1_attack(creature);

        if (t == 0 || boss_shield == 0) {
            done = 1;
            break;
        }
        boss_bfg_target = t;
        *(int *)(block + 0xf0) = 22;
        break;
    }
    case 22:
        if ((float)ACTOR_HEALTH(self) < (float)*(unsigned int *)(block + 0x18) * 0.667f) {
            done = 1;
            break;
        }
        m_target_up = 0;
        send_message(boss_bfg_target, self, 114, (int)&m_target_up, 0);
        if (m_target_up == 0) {
            if (!boss_move_toward_target(creature, 1, 1, 0, 2.0f, boss_bfg_target))
                break;
            actor_start_idle(self);
            *(int *)(block + 0xf0) = 23;
        } else {
            *(int *)(block + 0xf0) = 21;
        }
        break;
    case 23:
        COPY_POS(0, boss_bfg_target);
        COPY_POS(16, self);
        COPY_POS(32, controlled_actor);
        if (({ float *t_ = (float *)V(80); distance_slots(V(0), V(32), V(48), V(64), t_); }) < 4.0f) {
            *(int *)(block + 0xf0) = 38;
            break;
        }
        if (!actor_turn_toward_point(self, POSITION_OF(boss_bfg_target), 0))
            break;
        m_target_up2 = 0;
        send_message(boss_bfg_target, self, 114, (int)&m_target_up2, 0);
        if (m_target_up2 == 0) {
            actor_start_idle(self);
            *(int *)(block + 0xf0) = 24;
        } else {
            *(int *)(block + 0xf0) = 21;
        }
        break;
    case 24:
        m_ask = 7;
        send_message(boss_shield, self, 114, (int)&m_ask, 0);
        if (m_ask == 0)
            *(int *)(block + 0xf0) = 28;
        m_ask = 0;
        send_message(boss_bfg_target, self, 114, (int)&m_ask, 0);
        done = m_ask != 0;
        break;
    case 28:
        if (boss_move_toward_target(creature, 0, 1, 0, 5.0f, boss_bfg_target))
            *(int *)(block + 0xf0) = 0;
        break;
    case 38:
        if (actor_turn_toward_point(self, POSITION_OF(controlled_actor), 0)) {
            *(int *)(block + 0xf0) = 39;
            actor_start_clip(self, 141, 18);
        }
        break;
    case 39:
        COPY_POS(0, self);
        COPY_POS(16, controlled_actor);
        actor_turn_toward_point(self, V(16), 0);
        if (actor_clip_on_event_frame(self)) {
            COPY_POS(32, boss_bfg_target);
            if (({ float *t_ = (float *)V(80); distance_slots_f0(V(32), V(16), V(48), V(64), t_); }) < 4.0f) {
                ((int *)V(48))[0] = 2;
                ((int *)V(48))[1] = 12;
                ((int *)V(48))[2] = 0;
                send_message(controlled_actor, self, 10, (int)V(48), 0);
            }
        } else {
            send_message(controlled_actor, self, 113, (int)&m_push, 0);
            if (m_push != 0) {
                COPY_POS(32, boss_bfg_target);
                V(48)->x = V(16)->x - V(32)->x;
                V(48)->y = V(16)->y - V(32)->y;
                V(48)->z = V(16)->z - V(32)->z;
                dist = length_slots_a1(V(48), V(64));
                if (dist < 4.0f) {
                    float scale = ACTOR_ARMOR(self)->field_08 / dist;

                    V(48)->x = V(48)->x * scale;
                    V(48)->y = V(48)->y * scale;
                    V(48)->z = V(48)->z * scale;
                    V(64)->x = V(16)->x + V(48)->x;
                    V(64)->y = V(16)->y + V(48)->y;
                    V(64)->z = V(16)->z + V(48)->z;
                    { RwV3d *lp = &controlled_actor->last_pos; lp->x = V(16)->x; lp->y = V(16)->y; lp->z = V(16)->z; }
                    actor_set_body_position(controlled_actor, V(64));
                    controlled_actor->flags2 |= 0x40000;
                    break;
                }
            }
            if (actor_clip_done(self))
                *(int *)(block + 0xf0) = 23;
        }
        break;
    }
    if (done) {
        m_done = 2;
        send_message(self, 0, 140, (int)&m_done, 0);
        if (boss_shield) {
            ACTOR_FIELD(boss_shield, int, 0x1a0) = 0;
            actor_delete(boss_shield);
            boss_shield = 0;
        }
        actor_start_idle(self);
        *(int *)(block + 0xf0) = 0;
    }
    return 1;
}
