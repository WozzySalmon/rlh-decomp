/* boss_bfg_phase3 0x10e520: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since state 33's
 * distance keeps its second lqc2 pointer in s3 (a pin in the file), so the else arm builds its own addiu s1,sp,64
 * then addiu s3,sp,80 at the arm's head (an empty asm holds them ahead of the copies' loads), its last load lands
 * in $f1 (a pin), and the mode-3 arm loads x and y into two locals ahead of its stores).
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
#define COPY_POS(off, a) { RwV3d *q_; if ((a)->attach) q_ = actor_target_position((a)->attach); else q_ = &(a)->pos; V(off)->x = q_->x; V(off)->y = q_->y; V(off)->z = q_->z; }
#define MOVE_TARGET(a) ACTOR_FIELD(a, RwV3d, 0x280)   /* Creature.move_target (verified) */
#define SET_MOVE_TARGET(src) { RwV3d *mt_; p = (src); mt_ = &MOVE_TARGET(self); mt_->x = p->x; mt_->y = p->y; mt_->z = p->z; }
/* The original calls actor_send_message as a function returning nothing (verified: a reply word is read into v0 right after
 * the call, which GCC does only for a void callee); the cast keeps the one prototype. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)
#define POSITION_OF(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* maths.h's vu0_distance with the by-value copies (s0, s1) in frame slots, then both operands in one aligned array t, the
 * second four floats on (as boss_bfg_phase1 and boss_bfg_phase2 have it). */
static __inline__ float distance_slots(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    float *tb = t + 4;
    float r;
    int q;   /* the root's bits on their way to the FPU: an output tied to t ("1"(t)), so cfc2 writes into t's own
                register as the original does */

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

/* State 33's distance: there the original fills the aligned array and reaches it again through s1 (the weapon block's
 * register, free in this state's block), reads the second operand through s3, and the cfc2 result takes a register of its
 * own (v0). */
static __inline__ float distance_slots_state33(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    /* nudge: the original's stores and its first lqc2 operand reach the array through s1, its second through s3; tb in a
     * register of its own also keeps the else arm below building its two segment ends itself, instead of reloading this
     * one's value there (where it would come before the first, in the wrong order) */
    register float *pa asm("$17");
    register float *tb asm("$19") = t + 4;
    float r;
    int q;

    pa = t;
    s0->x = frame_a->x; s0->y = frame_a->y; s0->z = frame_a->z;
    s1->x = frame_b->x; s1->y = frame_b->y; s1->z = frame_b->z;
    pa[0] = s0->x; pa[1] = s0->y; pa[2] = s0->z;
    pa[4] = s1->x; pa[5] = s1->y; pa[6] = s1->z;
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
        : "=f"(r), "=&r"(q) : "r"(pa), "r"(tb) : "memory");
    return r;
}

/* the length of the vector at v, copied to the aligned slot t (no fourth word) */
static __inline__ float length_slots(RwV3d *v, RwV3d *t)
{
    float r;
    int q;
    /* nudge: t in a1 as the original keeps it (the original's stores and its lqc2 reach the slot through a1) */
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

int boss_bfg_phase3(Creature *creature)
{
    /* nudge: the original keeps the actor in s0 and its data block in s2 from the prologue on */
    register Actor *self asm("$16") = (Actor *)creature;
    register char *block asm("$18") = ACTOR_DATA(self);
    char *weapon_block;
    float frame[32] __attribute__((aligned(16)));
    RwV3d *p;
    float timer, dist;

    timer = boss_bfg_timer - 0.033333335f;
    boss_bfg_timer = timer;
    weapon_block = *(char **)(block + 0x74) + 0x168;
    switch (*(unsigned int *)(block + 0xf0)) {
    case 0:
        *(int *)(block + 0xf0) = 32;
        timer = 2.0f;
        boss_bfg_timer = timer;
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
            COPY_POS(0x00, self);
            COPY_POS(0x10, controlled_actor);
            if (line_of_sight(self, controlled_actor, 0, 0) &&
                ({ distance_slots_state33(V(0x00), V(0x10), V(0x20), V(0x30), (float *)V(0x40)); }) < 30.0f) {
                { RwV3d *mt_;
                  /* nudge: this arm's position pointer is a0 in the original (the beql's delay slot builds it, and the
                   * call's result is copied into it); it is set after the call, so a caller-saved pin is safe here */
                  register RwV3d *q_ asm("$4");
                  if (boss_bfg_target->attach) q_ = actor_target_position(boss_bfg_target->attach);
                  else q_ = &boss_bfg_target->pos;
                  mt_ = &MOVE_TARGET(self);
                  mt_->x = q_->x; mt_->y = q_->y;
                  /* nudge: the original keeps this arm's last store to itself (cc1 cross-jumps the two arms'
                   * identical "store z" tails, leaving the function two words short); the empty asm emits nothing */
                  boss_bfg_move_mode = 2;
                  __asm__ __volatile__("" ::: "memory");
                  /* nudge: the original's last load of this arm lands in $f1, not in the $f0 the two before it use; it
                   * is loaded just above its store with no call between, so a caller-saved pin is safe here */
                  { register float fz_ asm("$f1"); fz_ = q_->z; mt_->z = fz_; } }
            } else {
                /* the two segment ends, whose addresses the original builds at the head of this arm (they live across
                 * the two copies' calls, so the allocator keeps them in s1 and s3) */
                RwV3d *from = V(0x40), *to = V(0x50);
                /* nudge: the original builds both addresses before the copies' loads start (addiu s1,sp,64 then
                 * addiu s3,sp,80); the empty asm holds them there and emits nothing */
                __asm__ __volatile__("" ::: "memory");
                COPY_POS(0x40, boss_nearest_target);
                COPY_POS(0x50, controlled_actor);
                boss_bfg_aim_at(V(0x60), (Creature *)self, from, to, *(float *)((char *)boss_nearest_target + 0x17c) + 0.1f);
                /* the original loads x and y together before its stores (x into $f1, y into $f0) and its mode store
                 * between y and z; the two locals keep the loads in that shape */
                { float fx_ = V(0x60)->x, fy_ = V(0x60)->y;
                  RwV3d *mt_ = &MOVE_TARGET(self);
                  mt_->x = fx_; mt_->y = fy_;
                  boss_bfg_move_mode = 3;
                  mt_->z = V(0x60)->z; }
            }
            send_message(*(Actor **)(block + 0x74), self, 141, (int)&boss_bfg_move_mode, 0);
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
                timer = 3.0f;
                boss_bfg_timer = timer;
                *(int *)(block + 0xf0) = 36;
                boss_bfg_target = controlled_actor;
                actor_start_clip(self, 1, 17);
            }
        } else if (actor_clip_on_event_frame(self)) {
            send_message(*(Actor **)(block + 0x74), self, 1, 0, 0);
        } else {
            COPY_POS(0x00, self);
            COPY_POS(0x10, controlled_actor);
            if (({ float *t_ = (float *)V(0x40); distance_slots(V(0x00), V(0x10), V(0x20), V(0x30), t_); }) < 4.0f) {
                *(int *)(block + 0xf0) = 38;
            } else {
                actor_turn_toward_point(self, POSITION_OF(boss_bfg_target), 0);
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
            send_message(*(Actor **)(block + 0x74), self, 1, 0, 0);
        }
        break;
    case 35:
        send_message(*(Actor **)(block + 0x74), self, 74, (int)((char *)frame + 0x70), 0);
        if (*(int *)((char *)frame + 0x70)) {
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
            timer = 8.0f;
            boss_bfg_timer = timer;
        }
        break;
    case 16:
        if (boss_move_toward_target((Creature *)self, boss_bfg_move_mode == 3, 1, 0, 30.0f, boss_bfg_target)) {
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
        COPY_POS(0x00, controlled_actor);
        if (actor_turn_toward_point(self, BOSS, 0)) {
            *(int *)(block + 0xf0) = 39;
            actor_start_clip(self, 141, 18);
        }
        break;
    case 39:
        COPY_POS(0x00, self);
        COPY_POS(0x10, controlled_actor);
        actor_turn_toward_point(self, PLAYER, 0);
        if (actor_clip_on_event_frame(self)) {
            if (({ float *t_ = (float *)V(0x40); distance_slots(V(0x00), V(0x10), V(0x20), V(0x30), t_); }) < 4.0f) {
                ((int *)frame)[8] = 2;
                ((int *)frame)[9] = 12;
                ((int *)frame)[10] = 0;
                send_message(controlled_actor, self, 10, (int)((char *)frame + 0x20), 0);
            }
        } else {
            send_message(controlled_actor, self, 113, (int)((char *)frame + 0x74), 0);
            if (*(int *)((char *)frame + 0x74)) {
                V(0x20)->x = V(0x10)->x - V(0x00)->x;
                V(0x20)->y = V(0x10)->y - V(0x00)->y;
                V(0x20)->z = V(0x10)->z - V(0x00)->z;
                dist = length_slots(V(0x20), V(0x30));
                if (dist < 4.0f) {
                    float scale = ACTOR_ARMOR(self)->field_08 / dist;

                    V(0x20)->x = V(0x20)->x * scale;
                    V(0x20)->y = V(0x20)->y * scale;
                    V(0x20)->z = V(0x20)->z * scale;
                    V(0x30)->x = V(0x10)->x + V(0x20)->x;
                    V(0x30)->y = V(0x10)->y + V(0x20)->y;
                    V(0x30)->z = V(0x10)->z + V(0x20)->z;
                    { RwV3d *lp = &controlled_actor->last_pos; lp->x = V(0x10)->x; lp->y = V(0x10)->y; lp->z = V(0x10)->z; }
                    actor_set_body_position(controlled_actor, V(0x30));
                    controlled_actor->flags2 |= 0x40000;
                    break;
                }
                if (actor_clip_done(self)) {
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
        } else if (boss_move_toward_target((Creature *)self, 0, 1, 0, 30.0f, boss_bfg_target)) {
            *(int *)(block + 0xf0) = 17;
        } else {
            boss_bfg_run_timer = boss_bfg_run_timer - 0.033333335f;
        }
        break;
    }
    return 1;
}
