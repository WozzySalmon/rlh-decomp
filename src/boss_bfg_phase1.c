/* boss_bfg_phase1 0x10cdf0: UNCHECKED (match_check.py: NO MATCH, 304 words differ (300 before its distance asm got a separate output register, 2026-11-09), ours 765 words, original 767; the states, calls, constants, frame layout and block order match, and so does most of the code; what differs is the scheduling of the loads of the other files' globals (the original hoists them above the stores of the position copies), the register of a few temporaries (reply words and cfc2 results go to v0 in the original), the negated-axis copy of state 19, and the order of the two operand stores of the VU0 distance).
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

/* The original's locals are one 0xa0-byte frame: 16-byte vector slots, then the words of the messages (verified:
 * the offsets of the disassembly). */
#define V(off) ((RwV3d *)((char *)frame + (off)))

/* maths.h's vu0_distance with the by-value copies (s0, s1) in frame slots, then both operands in one aligned array t, the
 * second four floats on (verified: the original stores both through one base register). */
static __inline__ float distance_slots(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    float *tb = t + 4;
    float r;
    int q;   /* the root's bits on their way to the FPU (a separate output: "+r" on t made GCC 2.9's reload fail
                in the normal build when the header text above it changed, 2026-11-09) */

    s0->x = frame_a->x; s0->y = frame_a->y; s0->z = frame_a->z;
    s1->x = frame_b->x; s1->y = frame_b->y; s1->z = frame_b->z;
    t[0] = s0->x; t[1] = s0->y; t[2] = s0->z;
    t[4] = s1->x; t[5] = s1->y; t[6] = s1->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%2)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=&r"(q) : "r"(t), "r"(tb) : "memory");
    return r;
}

static __inline__ float length_slots(RwV3d *v, RwV3d *t)
{
    float r;
    RwV3d *tt = t;

    t->x = v->x; t->y = v->y; t->z = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "+r"(tt) : : "memory");
    return r;
}

/* v normalized through the aligned slot t (copied there, scaled on VU0, copied back) */
static __inline__ void normalize_slots(RwV3d *v, RwV3d *t)
{
    t->x = v->x; t->y = v->y; t->z = v->z;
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
        : : "r"(t) : "memory");
    v->x = t->x; v->y = t->y; v->z = t->z;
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
    char *block = (char *)creature + 0x168;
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
    case 0:
        *(int *)(block + 0xf0) = 16;
        boss_bfg_target = controlled_actor;
        send_message(*(Actor **)(block + 0x74), self, 141, (int)&m_weapon, 0);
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

        if (frame_no == 17) {
            send_message(*(Actor **)(block + 0x74), self, 1, 0, 0);
            COPY_POS(0, self);
            COPY_POS(16, boss_bfg_target);
            V(32)->x = V(16)->x - V(0)->x;
            V(32)->y = 0.0f;
            V(32)->z = V(16)->z - V(0)->z;
            if (self->attach) {
                p = (RwV3d *)path_point_position(self->attach);
                V(48)->z = -p->z; V(48)->x = -p->x; V(48)->y = -p->y;
            } else {
                V(48)->x = -self->right.x; V(48)->z = -self->right.z; V(48)->y = -self->right.y;
            }
            normalize_slots(V(32), V(64));
            if (V(32)->x * V(48)->x + V(32)->y * V(48)->y + V(32)->z * V(48)->z > 0.0f)
                boss_bfg_side = -1.0f;
            else
                boss_bfg_side = 1.0f;
        } else if (frame_no > 17) {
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
                dist = length_slots(V(32), V(48));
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
            if (({ float *t_ = (float *)V(80); distance_slots(V(32), V(16), V(48), V(64), t_); }) < 4.0f) {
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
                dist = length_slots(V(48), V(64));
                if (dist < 4.0f) {
                    float scale = ACTOR_ARMOR(self)->field_08 / dist;

                    V(48)->x = V(48)->x * scale;
                    V(48)->y = V(48)->y * scale;
                    V(48)->z = V(48)->z * scale;
                    V(64)->x = V(16)->x + V(48)->x;
                    V(64)->y = V(16)->y + V(48)->y;
                    V(64)->z = V(16)->z + V(48)->z;
                    controlled_actor->last_pos.x = V(16)->x;
                    controlled_actor->last_pos.y = V(16)->y;
                    controlled_actor->last_pos.z = V(16)->z;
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
