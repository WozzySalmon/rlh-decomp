/* boss_bfg_phase3 0x10e520: UNCHECKED (match_check.py: NO MATCH, 573 words differ, ours 713 words, original 718; the state machine, the 0x80-byte frame with its 16-byte slots, the switch's jump table and each state's code are all the original's, and so are the two separate reply words (frame +0x70 and +0x74); what differs is the scheduling and the register of the temporaries: the original's inlined position choice lands in a register of its own per site (v0, a0, v1) and keeps a redundant copy at the join, where ours reuses one temporary, and its VU0 distance reloads four of the six copied floats from their slots where ours forwards the registers (four words a site)).
 * Phase 3 of the BFG boss, run each update by boss_bfg_behaviour: a state
 * machine on Creature.boss_phase (the data block's word +0xf0; jump table
 * at 0x3f5970, 40 entries, states 0, 16, 17, 22, 26 and 32 to 39). It always
 * returns 1 (verified). The boss_bfg_timer counts down by 1/30 each update;
 * the BFG weapon actor is the pointer at data block +0x74, and is told what
 * to do by messages (1 and 141 here). Roles are inferred from the clips and
 * messages.
 *  0   start: state 32, 2 s, the tint rises, flag 0x80000.
 *  32  after the wait: clip 226, state 33.
 *  33  while the clip runs: tint stops rising; when done: flags undone,
 *      state 17, aims at the player; with the player in line of sight and
 *      closer than 30 it moves to him (mode 2), else to a point round the
 *      nearest target (boss_bfg_aim_at, mode 3); message 141 to the weapon.
 *  17  turns to the point; then clip 91 (mode 2) or 92, state 26 or 34, with
 *      the weapon's repeat count.
 *  26  fire clip 91: repeats; at 0 state 36; the event frame messages the
 *      weapon (1); near the player (under 4) state 38, else turns to the target.
 *  34  clip 92 likewise, then state 35 and clip 124.
 *  35  asks the weapon (74); when it answers: state 36.
 *  36  after the wait: clip 224, state 37, flags2 bit 4, flag 0x80000.
 *  37  clip runs; then state 16 and 8 s.
 *  16  moves toward the target; then idle and state 32.
 *  38  turns to the player; then clip 141, state 39.
 *  39  turns to the player; on the event frame hits him (message 10 {2, 12,
 *      0}) when within 4; else asks him message 113 and, within 4, pushes
 *      him back from the boss; else state 22 or 17 when the clip is done.
 *  22  runs toward the target for boss_bfg_run_timer, then state 17. */
#include "creature_update.h"
#include "cone.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "anim.h"
#include "maths.h"

OWN(0x411138, float boss_bfg_timer);
OWN(0x41113c, float boss_bfg_run_timer);
OWN(0x411140, int boss_bfg_move_mode);
OWN(0x411144, int boss_bfg_clip_repeats);
OWN(0x40f5b0, Actor *boss_bfg_target);
OWN(0x40f56c, Actor *boss_nearest_target);

/* The original's locals are one 0x80-byte frame of 16-byte slots, reused for different things (verified: the offsets of
 * the disassembly); V(offset) is the vector at a slot, as ammo_detonate.c does. */
#define V(off) ((RwV3d *)((char *)frame + (off)))
#define BOSS V(0x00)      /* the boss's position */
#define PLAYER V(0x10)    /* the player's position */

/* maths.h's vu0_distance with the by-value copies (s0, s1) in frame slots, then both operands in one aligned array t, the
 * second four floats on (as boss_bfg_phase1 has it). */
static __inline__ float distance_slots(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    float *tb = t + 4;
    float r;
    int q;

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
#define DISTANCE() distance_slots(BOSS, PLAYER, V(0x20), V(0x30), (float *)V(0x40))

/* the length of the vector at v, copied to the aligned slot t (no fourth word) */
static __inline__ float length_slots(RwV3d *v, RwV3d *t)
{
    float r;
    int q;   /* the root's bits on their way to the FPU */

    t->x = v->x; t->y = v->y; t->z = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=&r"(q) : "r"(t) : "memory");
    return r;
}

#define MOVE_TARGET(a) ACTOR_FIELD(a, RwV3d, 0x280)   /* Creature.move_target (verified) */

/* the position an actor is drawn at: its target position when attached, else its own */
static __inline__ RwV3d *position_of(Actor *a)
{
    RwV3d *q;

    if (a->attach) q = actor_target_position(a->attach);
    else q = &a->pos;
    return q;
}
#define POSITION_OF(a) position_of(a)

int boss_bfg_phase3(Creature *creature)
{
    Actor *self = (Actor *)creature;
    char *block = (char *)creature + 0x168;
    /* The weapon's data block, pinned to $17: the original keeps it in s1, and with the pin the data block itself takes
     * s2, so both of the original's prologue loads come out through it (lw a0,240(s2), lw v0,116(s2); verified in the
     * disassembly). Unpinned, the two swap registers. */
    register char *weapon_block asm("$17") = *(char **)(block + 0x74) + 0x168;
    float frame[32] __attribute__((aligned(16)));
    RwV3d *p;
    float timer, dist;

    timer = boss_bfg_timer - 0.033333335f;
    boss_bfg_timer = timer;
    switch (*(unsigned int *)(block + 0xf0)) {
    case 0:
        *(int *)(block + 0xf0) = 32;
        boss_bfg_timer = 2.0f;
        ACTOR_TINT_RISING(self) = 1;
        self->flags |= 0x80000;
        break;
    case 32:
        if (timer <= 0.0f) {
            actor_start_clip(self, 226, 18);
            *(int *)(block + 0xf0) = 33;
        }
        break;
    case 33:
        if (!actor_clip_done(self)) {
            ACTOR_TINT_RISING(self) = 0;
            actor_clip_frame(self);
            anim_clip_length(self->anim);
        } else {
            self->flags2 &= ~4;
            self->flags &= ~0x80000;
            ACTOR_TINT_RISING(self) = 0;
            *(int *)(block + 0xf0) = 17;
            boss_bfg_target = controlled_actor;
            p = POSITION_OF(self);
            BOSS->x = p->x;
            BOSS->y = p->y;
            BOSS->z = p->z;
            p = POSITION_OF(controlled_actor);
            PLAYER->x = p->x;
            PLAYER->y = p->y;
            PLAYER->z = p->z;
            if (line_of_sight(self, controlled_actor, 0, 0) && DISTANCE() < 30.0f) {
                p = POSITION_OF(boss_bfg_target);
                MOVE_TARGET(self).x = p->x;
                MOVE_TARGET(self).y = p->y;
                MOVE_TARGET(self).z = p->z;
                boss_bfg_move_mode = 2;
            } else {
                p = POSITION_OF(boss_nearest_target);
                V(0x40)->x = p->x;
                V(0x40)->y = p->y;
                V(0x40)->z = p->z;
                p = POSITION_OF(controlled_actor);
                V(0x50)->x = p->x;
                V(0x50)->y = p->y;
                V(0x50)->z = p->z;
                boss_bfg_aim_at(V(0x60), creature, V(0x40), V(0x50), *(float *)((char *)boss_nearest_target + 0x17c) + 0.1f);
                MOVE_TARGET(self).x = V(0x60)->x;
                MOVE_TARGET(self).y = V(0x60)->y;
                MOVE_TARGET(self).z = V(0x60)->z;
                boss_bfg_move_mode = 3;
            }
            actor_send_message(*(Actor **)(block + 0x74), self, 141, (int)&boss_bfg_move_mode, 0);
        }
        break;
    case 17:
        if (actor_turn_toward_point(self, &MOVE_TARGET(self), 0)) {
            if (boss_bfg_move_mode == 2) {
                *(int *)(block + 0xf0) = 26;
                actor_start_clip(self, 91, 18);
                boss_bfg_clip_repeats = *(int *)(weapon_block + 100);
            } else {
                *(int *)(block + 0xf0) = 34;
                actor_start_clip(self, 92, 18);
                boss_bfg_clip_repeats = *(int *)(weapon_block + 128);
            }
        }
        break;
    case 26:
        if (actor_clip_done(self)) {
            if (--boss_bfg_clip_repeats != 0) {
                actor_start_clip(self, 91, 18);
            } else {
                boss_bfg_timer = 3.0f;
                *(int *)(block + 0xf0) = 36;
                boss_bfg_target = controlled_actor;
                actor_start_clip(self, 1, 17);
            }
        } else if (actor_clip_on_event_frame(self)) {
            actor_send_message(*(Actor **)(block + 0x74), self, 1, 0, 0);
        } else {
            p = POSITION_OF(self);
            BOSS->x = p->x;
            BOSS->y = p->y;
            BOSS->z = p->z;
            p = POSITION_OF(controlled_actor);
            PLAYER->x = p->x;
            PLAYER->y = p->y;
            PLAYER->z = p->z;
            if (DISTANCE() < 4.0f) {
                *(int *)(block + 0xf0) = 38;
            } else {
                p = POSITION_OF(boss_bfg_target);
                actor_turn_toward_point(self, p, 0);
            }
        }
        break;
    case 34:
        if (actor_clip_done(self)) {
            if (--boss_bfg_clip_repeats > 0) {
                actor_start_clip(self, 92, 18);
            } else {
                *(int *)(block + 0xf0) = 35;
                actor_start_clip(self, 124, 17);
            }
        } else if (actor_clip_on_event_frame(self)) {
            actor_send_message(*(Actor **)(block + 0x74), self, 1, 0, 0);
        }
        break;
    case 35:
        actor_send_message(*(Actor **)(block + 0x74), self, 74, (int)V(0x70), 0);
        if (*(int *)V(0x70)) {
            boss_bfg_timer = 0.0f;
            *(int *)(block + 0xf0) = 36;
        }
        break;
    case 36:
        if (timer <= 0.0f) {
            actor_start_clip(self, 224, 18);
            *(int *)(block + 0xf0) = 37;
            self->flags2 |= 4;
            self->flags |= 0x80000;
        }
        break;
    case 37:
        if (!actor_clip_done(self)) {
            actor_clip_frame(self);
            anim_clip_length(self->anim);
            ACTOR_TINT_RISING(self) = 1;
        } else {
            *(int *)(block + 0xf0) = 16;
            boss_bfg_timer = 8.0f;
        }
        break;
    case 16:
        if (boss_move_toward_target(creature, boss_bfg_move_mode == 3, 1, 0, 30.0f, boss_bfg_target)) {
            if (boss_bfg_timer < 5.0f) {
                boss_bfg_timer = 0.0f;
                actor_start_idle(self);
                *(int *)(block + 0xf0) = 32;
            } else if (boss_bfg_move_mode != 3) {
                actor_start_idle(self);
            }
        } else if (boss_bfg_timer <= 0.0f) {
            actor_start_idle(self);
            *(int *)(block + 0xf0) = 32;
        }
        break;
    case 38:
        p = POSITION_OF(controlled_actor);
        BOSS->x = p->x;
        BOSS->y = p->y;
        BOSS->z = p->z;
        if (actor_turn_toward_point(self, BOSS, 0)) {
            *(int *)(block + 0xf0) = 39;
            actor_start_clip(self, 141, 18);
        }
        break;
    case 39:
        p = POSITION_OF(self);
        BOSS->x = p->x;
        BOSS->y = p->y;
        BOSS->z = p->z;
        p = POSITION_OF(controlled_actor);
        PLAYER->x = p->x;
        PLAYER->y = p->y;
        PLAYER->z = p->z;
        actor_turn_toward_point(self, PLAYER, 0);
        if (actor_clip_on_event_frame(self)) {
            if (DISTANCE() < 4.0f) {
                *(int *)((char *)frame + 0x20) = 2;
                *(int *)((char *)frame + 0x24) = 12;
                *(int *)((char *)frame + 0x28) = 0;
                actor_send_message(controlled_actor, self, 10, (int)V(0x20), 0);
            }
        } else {
            actor_send_message(controlled_actor, self, 113, (int)((int *)((char *)frame + 0x74)), 0);
            if (*(int *)((char *)frame + 0x74)) {
                V(0x20)->x = PLAYER->x - BOSS->x;
                V(0x20)->y = PLAYER->y - BOSS->y;
                V(0x20)->z = PLAYER->z - BOSS->z;
                dist = length_slots(V(0x20), V(0x30));
                if (dist < 4.0f) {
                    float scale = creature->armor->field_08 / dist;

                    V(0x20)->x = V(0x20)->x * scale;
                    V(0x20)->y = V(0x20)->y * scale;
                    V(0x20)->z = V(0x20)->z * scale;
                    V(0x30)->x = PLAYER->x + V(0x20)->x;
                    V(0x30)->y = PLAYER->y + V(0x20)->y;
                    V(0x30)->z = PLAYER->z + V(0x20)->z;
                    controlled_actor->last_pos.x = PLAYER->x;
                    controlled_actor->last_pos.y = PLAYER->y;
                    controlled_actor->last_pos.z = PLAYER->z;
                    actor_set_body_position(controlled_actor, V(0x30));
                    controlled_actor->flags2 |= 0x40000;
                } else if (actor_clip_done(self)) {
                    *(int *)(block + 0xf0) = 22;
                    boss_bfg_run_timer = 2.0f;
                }
            } else if (actor_clip_done(self)) {
                *(int *)(block + 0xf0) = 17;
            }
        }
        break;
    case 22:
        if (boss_bfg_run_timer <= 0.0f) {
            *(int *)(block + 0xf0) = 17;
        } else if (boss_move_toward_target(creature, 0, 1, 0, 30.0f, boss_bfg_target)) {
            *(int *)(block + 0xf0) = 17;
        } else {
            boss_bfg_run_timer = boss_bfg_run_timer - 0.033333335f;
        }
        break;
    }
    return 1;
}
