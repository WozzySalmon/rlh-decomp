/* boss_bfg_phase2 0x10d9f0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since a two-statement
 * empty-asm dependency makes the aim-at copy's z load wait for the y store, the distance copies' root goes to the
 * register of their first operand, the hit block is plain frame ints, last_pos is stored through a pointer, the
 * length copy's pointer is pinned to a1, and state 0's health floor is computed before the stores).
 * Phase 2 of the BFG boss, run each update by boss_bfg_behaviour: a state machine on Creature.boss_phase (the data
 * block's word +0xf0; jump table at 0x3f58d0, 40 entries, states 0, 16, 17, 22, 25, 26, 27, 38 and 39). It always
 * returns 1 (verified). The BFG weapon actor is the pointer at data block +0x74 and is told what to do by messages
 * (141, 1, 10 and 113 here). Each update two timers count down by 1/30 and the boss's and the player's
 * positions are copied to the frame (verified). When the update ends with the boss's health under 0.333 of the
 * armour's count it tells the world message 140 {3}, goes idle and restarts at state 0 (verified).
 *  0   clears flag 0x1000000, target = the player, move timer 5 s, phase timer 30 s, health floor = health - 1500,
 *      aim mode 1 or 2 by the sign of rand_bell(), tells the weapon 141, then runs state 16.
 *  16  moves toward the target (run, speed 30). When the phase timer has run out or the health is not above the
 *      floor: state 25. When the move timer has run out: idle, state 17 and the move target is the target's
 *      position (or, with the target out of sight, the point round the nearest target, boss_bfg_aim_at).
 *      Else turns toward the target (idle first when the clip is 41).
 *  17  turns to the move target; then aim mode 2: clip 91, state 26, repeats = the weapon's data word 25; else
 *      clip 54, state 27, repeats = its word 11.
 *  26  clip 91 repeats; when done and out of repeats: target = player, state 16, move timer 5 s; on the event
 *      frame the weapon is told 1; near the player (under 4): state 38; else turns to the target.
 *  27  clip 54: on the event frame tells the weapon 1 and counts the repeats down (at 0: clip 1, then the same
 *      target/state/timer block that ends state 26, one block in the original); near the player: state 38.
 *  38  turns to the player; then clip 141, state 39.
 *  39  turns to the player; on the event frame hits him (message 10 {2, 12, 0}) when within 4; else asks him 113
 *      and, within 4, pushes him back; state 22 (run timer 2 s) or 17 when the clip is done.
 *  22  moves toward the target (walk) for the run timer, then state 17.
 *  25  clip 229 (flag 0x1000000, health floor again, phase timer 10 s), turning toward the target; when the phase
 *      timer runs out: state 0. */
#include "creature_update.h"
#include "cone.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "anim.h"
#include "rand.h"
#include "maths.h"

OWN(0x40f5b0, Actor *boss_bfg_target);
OWN(0x40f56c, Actor *boss_nearest_target);
OWN(0x40f5c0, float boss_bfg2_move_timer);
OWN(0x40f5c4, float boss_bfg2_phase_timer);
OWN(0x40f5c8, float boss_bfg2_run_timer);
OWN(0x40f5cc, int boss_bfg2_repeats);
OWN(0x40f5d0, int boss_bfg2_health_floor);
OWN(0x411134, int boss_bfg2_aim_mode);

/* The original's locals are one 0xa0-byte frame of 16-byte vector slots (verified: the offsets of the
 * disassembly). */
#define V(off) ((RwV3d *)((char *)frame + (off)))
#define COPY_POS(off, a) { RwV3d *q_; \
    if ((a)->attach) q_ = actor_target_position((a)->attach); else q_ = &(a)->pos; \
    V(off)->x = q_->x; V(off)->y = q_->y; V(off)->z = q_->z; }
#define MOVE_TARGET(a) (*(RwV3d *)((char *)(a) + (int)&((Creature *)0)->move_target))   /* Creature.move_target (verified) */
#define SET_MOVE_TARGET(src) { RwV3d *mt_; p = (src); \
    mt_ = &MOVE_TARGET(self); mt_->x = p->x; mt_->y = p->y; mt_->z = p->z; }
/* The original calls actor_send_message as a function returning nothing (verified: a reply word is read into
 * v0 right after the call, which GCC does only for a void callee); the cast keeps the one prototype. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)
#define POSITION_OF(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* maths.h's vu0_distance with the by-value copies (s0, s1) in frame slots, then both operands in one aligned
 * array t, the second four floats on (verified: the original stores both through one base register). */
static __inline__ float distance_slots(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    float *tb = t + 4;
    float r;
    int q;   /* the root's bits on their way to the FPU: an output tied to t ("1"(t)), so cfc2 writes into t's own
                register as the original does (a separate early-clobber output took another register; a read-write
                operand on t made GCC 2.9's reload fail in the normal build when the header text above it changed,
                2026-11-09) */

    s0->x = frame_a->x; s0->y = frame_a->y; s0->z = frame_a->z;
    s1->x = frame_b->x; s1->y = frame_b->y; s1->z = frame_b->z;
    t[0] = s0->x; t[1] = s0->y; t[2] = s0->z;
    t[4] = s1->x; t[5] = s1->y; t[6] = s1->z;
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
        : "=f"(r), "=r"(q) : "1"(t), "r"(tb) : "memory");
    return r;
}

static __inline__ float length_slots(RwV3d *v, RwV3d *t)
{
    float r;
    int q;
    /* nudge: t in a1 as the original keeps it (a plain pointer folds into sp+80, and then the stores and the
     * reload of z differ) */
    register RwV3d *tt asm("$5") = t;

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

#define self ((Actor *)creature)
int boss_bfg_phase2(Creature *creature)
{
    char *block = ACTOR_DATA(creature);
    char *weapon_block;
    float frame[40] __attribute__((aligned(16)));
    RwV3d *p;
    float dist;

#define C_FIELD(type, name) (*(type *)((char *)block + (int)&((Creature *)0)->name - 0x168))
#define W_FIELD(name)       (*(int *)((char *)weapon_block + (int)&((Weapon *)0)->name - 0x168))

    boss_bfg2_move_timer = boss_bfg2_move_timer - 0.033333335f;
    boss_bfg2_phase_timer = boss_bfg2_phase_timer - 0.033333335f;
    weapon_block = C_FIELD(char *, weapon) + 0x168;
    COPY_POS(0, self);
    COPY_POS(16, controlled_actor);
    switch (C_FIELD(unsigned int, boss_phase)) {
    case 0:
        self->flags &= 0xfeffffff;
        C_FIELD(int, boss_phase) = 16;
        {
        int fl = ACTOR_HEALTH(self) - 1500;
        boss_bfg_target = controlled_actor;
        boss_bfg2_move_timer = 5.0f;
        boss_bfg2_phase_timer = 30.0f;
        boss_bfg2_health_floor = fl;
        }
        boss_bfg2_aim_mode = rand_bell() < 0.0f ? 1 : 2;
        send_message(C_FIELD(Actor *, weapon), self, 141, (int)&boss_bfg2_aim_mode, 0);
        /* fall through */
    case 16:
        if (boss_move_toward_target(creature, 1, 1, 0, 30.0f, boss_bfg_target)) {
            if (boss_bfg2_phase_timer <= 0.0f || !(boss_bfg2_health_floor < ACTOR_HEALTH(self))) {
                C_FIELD(int, boss_phase) = 25;
                break;
            }
            if (boss_bfg2_move_timer <= 0.0f) {
                actor_start_idle(self);
                C_FIELD(int, boss_phase) = 17;
                SET_MOVE_TARGET(POSITION_OF(boss_bfg_target));
            } else {
                if (self->anim->clip == 41)
                    actor_start_idle(self);
                actor_turn_toward_point(self, POSITION_OF(boss_bfg_target), 0);
            }
        } else if (boss_bfg2_move_timer <= 0.0f) {
            actor_start_idle(self);
            C_FIELD(int, boss_phase) = 17;
            if (line_of_sight(self, boss_bfg_target, 0, 0)) {
                SET_MOVE_TARGET(POSITION_OF(boss_bfg_target));
            } else {
                COPY_POS(32, boss_nearest_target);
                COPY_POS(48, controlled_actor);
                boss_bfg_aim_at(V(64), creature, V(32), V(48),
                                *(float *)((char *)boss_nearest_target + (int)&((Creature *)0)->field_17c) + 0.1f);
                /* nudge: the two empty asm statements make the z load wait for the y store (a plain x, y, z
                 * copy hoists the z load above the stores, and GCC then drops the end test's health load out
                 * of this block); they emit no instruction. Each output is tied to its input, and the first
                 * also keeps the y store as an input, so the z load re-reads the stored word. */
                { RwV3d *mt_ = &MOVE_TARGET(self); mt_->x = frame[16]; mt_->y = frame[17];
                  __asm__("" : "=m"(frame[18]) : "0"(frame[18]), "m"(mt_->y));
                  __asm__("" : "=m"(frame[18]) : "0"(frame[18]));
                  mt_->z = frame[18]; }
            }
        } else if (boss_bfg2_phase_timer <= 0.0f || !(boss_bfg2_health_floor < ACTOR_HEALTH(self))) {
            C_FIELD(int, boss_phase) = 25;
        }
        break;
    case 17:
        if (actor_turn_toward_point(self, &MOVE_TARGET(self), 0)) {
            if (boss_bfg2_aim_mode == 2) {
                C_FIELD(int, boss_phase) = 26;
                actor_start_clip(self, 91, 18);
                boss_bfg2_repeats = W_FIELD(alt_lock_range);
            } else {
                C_FIELD(int, boss_phase) = 27;
                actor_start_clip(self, 54, 17);
                boss_bfg2_repeats = W_FIELD(damage);
            }
        }
        break;
    case 26:
        if (actor_clip_done(self)) {
            if (--boss_bfg2_repeats != 0) {
                actor_start_clip(self, 91, 18);
            } else {
                C_FIELD(int, boss_phase) = 16;
                boss_bfg2_move_timer = 5.0f;
                boss_bfg_target = controlled_actor;
            }
        } else if (actor_clip_on_event_frame(self)) {
            send_message(C_FIELD(Actor *, weapon), self, MSG_START, 0, 0);
        } else if (({ float *t_ = (float *)V(80); distance_slots(V(0), V(16), V(32), V(48), t_); }) < 4.0f) {
            C_FIELD(int, boss_phase) = 38;
        } else {
            actor_turn_toward_point(self, POSITION_OF(boss_bfg_target), 0);
        }
        break;
    case 27:
        if (actor_clip_on_event_frame(self)) {
            boss_bfg2_repeats = boss_bfg2_repeats - 1;
            send_message(C_FIELD(Actor *, weapon), self, MSG_START, 0, 0);
            if (boss_bfg2_repeats <= 0) {
                actor_start_clip(self, 1, 17);
                /* state 26's three lines again: GCC merges the two ends into the original's one block */
                C_FIELD(int, boss_phase) = 16;
                boss_bfg2_move_timer = 5.0f;
                boss_bfg_target = controlled_actor;
            }
        } else if (({ float *t_ = (float *)V(64); distance_slots(V(0), V(16), V(32), V(48), t_); }) < 4.0f) {
            C_FIELD(int, boss_phase) = 38;
        }
        break;
    case 38:
        if (actor_turn_toward_point(self, V(16), 0)) {
            C_FIELD(int, boss_phase) = 39;
            actor_start_clip(self, 141, 18);
        }
        break;
    case 39:
        COPY_POS(32, self);
        COPY_POS(48, controlled_actor);
        actor_turn_toward_point(self, V(48), 0);
        if (actor_clip_on_event_frame(self)) {
            if (({ float *t_ = (float *)V(112); distance_slots(V(32), V(48), V(64), V(80), t_); }) < 4.0f) {
                ((int *)frame)[16] = 2;
                ((int *)frame)[17] = 12;
                ((int *)frame)[18] = 0;
                send_message(controlled_actor, self, MSG_HIT, (int)((char *)frame + 64), 0);
            }
        } else {
            send_message(controlled_actor, self, MSG_IS_DOWN, (int)((char *)frame + 144), 0);
            if (*(int *)((char *)frame + 144) != 0) {
                V(64)->x = V(48)->x - V(32)->x;
                V(64)->y = V(48)->y - V(32)->y;
                V(64)->z = V(48)->z - V(32)->z;
                dist = length_slots(V(64), V(80));
                if (dist < 4.0f) {
                    float scale = ACTOR_ARMOR(self)->field_08 / dist;

                    V(64)->x = V(64)->x * scale;
                    V(64)->y = V(64)->y * scale;
                    V(64)->z = V(64)->z * scale;
                    V(80)->x = V(48)->x + V(64)->x;
                    V(80)->y = V(48)->y + V(64)->y;
                    V(80)->z = V(48)->z + V(64)->z;
                    { RwV3d *lp = &controlled_actor->last_pos;
                      lp->x = V(48)->x; lp->y = V(48)->y; lp->z = V(48)->z; }
                    actor_set_body_position(controlled_actor, V(80));
                    controlled_actor->flags2 |= 0x40000;
                    break;
                }
                if (actor_clip_done(self)) {
                    C_FIELD(int, boss_phase) = 22;
                    boss_bfg2_run_timer = 2.0f;
                }
            } else if (actor_clip_done(self)) {
                C_FIELD(int, boss_phase) = 17;
            }
        }
        break;
    case 22:
        if (boss_bfg2_run_timer <= 0.0f) {
            C_FIELD(int, boss_phase) = 17;
        } else if (boss_move_toward_target(creature, 0, 1, 0, 30.0f, boss_bfg_target)) {
            C_FIELD(int, boss_phase) = 17;
        } else {
            boss_bfg2_run_timer = boss_bfg2_run_timer - 0.033333335f;
        }
        break;
    case 25:
        if (self->anim->clip != 229) {
            self->flags |= 0x1000000;
            actor_start_clip(self, 229, 17);
            boss_bfg2_health_floor = ACTOR_HEALTH(self) - 1500;
            boss_bfg2_phase_timer = 10.0f;
        } else {
            boss_bfg2_phase_timer = boss_bfg2_phase_timer - 0.033333335f;
            if (boss_bfg2_phase_timer <= 0.0f)
                C_FIELD(int, boss_phase) = 0;
        }
        actor_turn_toward_point(self, POSITION_OF(boss_bfg_target), 0);
        break;
    }
    if ((float)ACTOR_HEALTH(self) < (float)C_FIELD(unsigned int, field_180) * 0.333f) {
        *(int *)((char *)frame + 148) = 3;
        send_message(self, 0, 140, (int)((char *)frame + 148), 0);
        actor_start_idle(self);
        C_FIELD(int, boss_phase) = 0;
    }
    return 1;
}

#undef W_FIELD
#undef C_FIELD
