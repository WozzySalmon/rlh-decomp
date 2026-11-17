/* boss58_phase_attack 0x10a560: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since pinning the VU0 copy pointers and scratch registers and dropping the distance_via barrier give the original store order).
 * Boss 0x58's attack phase (mode 3), run each update by boss58_update; returns 0 while the state has
 * CREATURE_STATE_DEAD_MASK
 * (dying: animation rate and root scale set to 1.0) and 1 otherwise. Each update the three timer globals move: the
 * wait timer boss58_point_x counts down by 1/30, boss58_point_y up, boss58_point_z down (verified; roles inferred).
 * It sets the state to CREATURE_STATE_BOSS58_ATTACK. When the wait timer runs out outside phase 4 it goes idle and either moves from
 * phase 2 to 3 (flags2 bit 4 cleared) or restarts at phase 0 with a 10 s wait (verified).
 * Phases (Creature.boss_phase, verified: jump table at 0x3f57d0, 0 to 5; 5 does nothing):
 *  0  plays clip 113, goes to 1, sets boss58_point_z to 1.15 and boss58_shots to 0.
 *  1  turns toward the player until the clip is done; then plays clip 95, starts an effect (the effect container's
 *     data word +0x1c) one unit above itself and stores its handle at +0x264 (inferred: a charge-up effect), goes to 2,
 *     clears boss58_point_y and waits 7 to 9 s.
 *  2  animation rate = 1 + boss58_phase_value(); keeps the effect's matrix on itself; once the rate is 1.99 or more
 *     and boss58_point_z is not above 0 it fires (boss58_fire) and adds 0.15 to that timer. Within 5 of the player
 *     and at that rate: message 113 asks the player's state; if not down and within 2.5 it sends the player message 10
 *     twice ({3,12,0} then {80,0,0}) and raises the wait to 4 s; if down (and alive) it pushes the player's body
 *     along the flat direction to it by the armour's word +8 (inferred: drags him). Below rate 1.5 it turns to the player.
 *  3  stops the effect; plays clip 88 with its root scale set to (distance - 2 + 0.25) / (scale x clip 88's travel
 *     length), at most 4.5, and goes to 4 (verified).
 *  4  on clip frame 12 and within 2.0 of the player and facing him (view cone 100) sends him message 10 {100,2,0};
 *     when the clip is done plays clip 11, goes to 5 and waits 1 to 2 s (verified).
 * The locals are one 144-byte frame of 16-byte slots, reused by the cases (verified: offsets). */
#include "creature_update.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "rand.h"
#include "effect.h"
#include "item.h"
#include "light.h"
#include "renderware.h"
#include "maths.h"

OWN(0x40f590, float boss58_point_x);
OWN(0x40f594, float boss58_point_y);
OWN(0x40f598, float boss58_point_z);
OWN(0x40f5a0, int boss58_shots);

/* The original calls actor_send_message as a function returning nothing (verified: the reply word after each of
 * the three calls is read into v0, which GCC only does for a void callee; the header has it returning int). */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

/* The original's locals are one frame of 16-byte slots, reused for different things (verified: the offsets in the
 * disassembly); V(offset) is the vector at a slot offset. */
#define V(off) ((RwV3d *)((char *)frame + (off)))
#define BOSS V(0x00)         /* the boss's position */
#define PLAYER V(0x10)       /* the player's position */
#define DIR V(0x20)          /* the effect's point; the flat direction to the player; the message of case 4 (inferred) */
#define MATRIX ((RwMatrix *)((char *)frame + 0x30))   /* the effect's matrix (case 2) */
#define MSG V(0x70)          /* a message's three words */

/* The length of a vector copied into a scratch slot reached by a register, taken on VU0 (verified: the original
 * does it). The original's last component is read back from the frame after the first stores (verified: its copy
 * loads it again instead of reusing the register), so the copy goes through the pinned pointer pa; the pin writes
 * no instruction. */
static __inline__ float length_via(RwV3d *a, RwV3d *t)
{
    register float *pa asm("$17");   /* nudge: the original fills the scratch slot through a register */
    float r;

    pa = (float *)t;
    pa[0] = a->x;
    pa[1] = a->y;
    pa[2] = a->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa) : "$2", "memory");
    return r;
}

/* vu0_distance with the two copies in one aligned array of eight floats, the second four floats on (verified: the
 * original stores both through one base register and the asm takes t and t + 4); the last component is read back
 * from the frame after the first stores into $f1 (verified: the original loads it again), so it goes through a
 * pinned local. The pin writes no instruction. */
static __inline__ float distance_via(RwV3d *a, RwV3d *b, float *t, float *u)
{
    float r;

    t[0] = a->x;
    t[1] = a->y;
    t[2] = a->z;
    t[4] = b->x;
    t[5] = b->y;
    { register float last asm("$f1");   /* nudge: the original reloads the copied z into $f1 */
      last = b->z;
      t[6] = last; }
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
        : "=f"(r), "=r"(t) : "1"(t), "r"(u) : "memory");
    return r;
}

int boss58_phase_attack(Creature *creature)
{
    Actor *self = (Actor *)creature;
    float frame[36] __attribute__((aligned(16)));
    RwV3d *p, *q, *pp;
    EffectContainer *container;
    int *effect_block;     /* case 1: the container's data block; case 2: the effect handle (one register in the original) */
    char *block = ACTOR_DATA(creature);
    float phase_value, dist, k;

    boss58_point_x = boss58_point_x - 0.033333335f;
    boss58_point_y = boss58_point_y + 0.033333335f;
    boss58_point_z = boss58_point_z - 0.033333335f;
    if (creature->state & CREATURE_STATE_DEAD_MASK) {
        creature->anim->rate = 1.0f;
        creature->anim->root_scale = 1.0f;
        return 0;
    }
    creature->state = CREATURE_STATE_BOSS58_ATTACK;
    if (boss58_point_x < 0.0f) {
        if (*(int *)(block + 0xf0) != 4) {
            actor_start_idle(self);
            if (*(int *)(block + 0xf0) == 2) {
                *(int *)(block + 0xf0) = 3;
                creature->flags2 &= ~4;
            } else {
                *(int *)(block + 0xf0) = 0;
                boss58_point_x = 10.0f;
            }
        }
    }
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    BOSS->x = p->x;
    BOSS->y = p->y;
    BOSS->z = p->z;
    pp = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    PLAYER->x = pp->x;
    PLAYER->y = pp->y;
    PLAYER->z = pp->z;

    switch (*(int *)(block + 0xf0)) {
    case 0:
        actor_start_clip(self, 113, 18);
        boss58_point_z = 1.15f;
        *(int *)(block + 0xf0) = 1;
        boss58_shots = 0;
        break;
    case 1:
        if (!actor_clip_done(self))
            goto turn;
        actor_start_clip(self, 95, 17);
        container = effect_container;
        effect_block = 0;
        if (container)
            effect_block = (int *)(ACTOR_DATA(container));
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        DIR->x = p->x;
        DIR->y = p->y;
        DIR->z = p->z;
        DIR->y = DIR->y + 1.0f;
        if (effect_block)
            *(int *)(block + 0xfc) = effect_start(self, effect_block[7], 0.0f, DIR, 1, 0);
        *(int *)(block + 0xf0) = 2;
        boss58_point_y = 0.0f;
        boss58_point_x = rand_float_range(7.0f, 9.0f);
        break;
    case 2:
        phase_value = boss58_phase_value() + 1.0f;
        effect_block = *(int **)(block + 0xfc);
        creature->anim->rate = phase_value;
        frame_set_matrix(creature->attach ? (RwMatrix *)path_point_position(creature->attach) : (RwMatrix *)&creature->back_axis, MATRIX);
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        MATRIX->pos = *p;
        MATRIX->pos.y = MATRIX->pos.y + 1.0f;
        RwMatrixUpdate(MATRIX);
        effect_set_matrix((int)effect_block, MATRIX);
        if (phase_value >= 1.99f && boss58_point_z <= 0.0f) {
            boss58_fire(creature);
            boss58_point_z = boss58_point_z + 0.15f;
        }
        DIR->x = PLAYER->x - BOSS->x;
        DIR->y = 0.0f;
        DIR->z = PLAYER->z - BOSS->z;
        dist = length_via(DIR, MSG);
        if (dist < 5.0f && phase_value >= 1.99f) {
            send_message(controlled_actor, self, MSG_IS_DOWN, (int)&frame[32], 0);
            if (*(int *)&frame[32] == 0) {
                if (dist < 2.5f) {
                    ((int *)MSG)[0] = 3;
                    ((int *)MSG)[1] = 12;
                    ((int *)MSG)[2] = 0;
                    send_message(controlled_actor, self, MSG_HIT, (int)MSG, 0);
                    ((int *)MSG)[0] = 80;
                    ((int *)MSG)[1] = 0;
                    ((int *)MSG)[2] = 0;
                    send_message(controlled_actor, self, MSG_HIT, (int)MSG, 0);
                    if (boss58_point_x < 4.0f)
                        boss58_point_x = 4.0f;
                }
            } else if (*(short *)((char *)controlled_actor + 0x26c) > 0) {
                k = creature->armor->field_08 / dist;
                DIR->x = DIR->x * k;
                DIR->y = DIR->y * k;
                DIR->z = DIR->z * k;
                PLAYER->x = PLAYER->x + DIR->x;
                PLAYER->y = PLAYER->y + DIR->y;
                PLAYER->z = PLAYER->z + DIR->z;
                q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
                p = &controlled_actor->last_pos;
                p->x = q->x;
                p->y = q->y;
                p->z = q->z;
                actor_set_body_position(controlled_actor, PLAYER);
                controlled_actor->flags2 |= 0x40000;
            }
        }
        if (phase_value < 1.5f) {
        turn:
            actor_turn_at_rate(self, PLAYER, 0, creature->armor->field_10);
        }
        return 1;
    case 3:
        effect_stop(*(int *)(block + 0xfc), 1);
        PLAYER->y = BOSS->y;
        V(0x20)->x = PLAYER->x;
        V(0x20)->y = PLAYER->y;
        V(0x20)->z = PLAYER->z;
        V(0x30)->x = BOSS->x;
        V(0x30)->y = BOSS->y;
        V(0x30)->z = BOSS->z;
        { float *t = (float *)V(0x40);
          dist = distance_via(V(0x20), V(0x30), t, t + 4); }
        /* The two ramp steps come out on this side of the clip-length call, which is where the original's
         * jal sits (verified: its jal lies between the -2.0 and the +0.25). */
        dist = dist - 2.0f;
        dist = dist + 0.25f;
        k = creature_clip_travel_length(creature->anim, 88);
        dist = dist / (creature->model_scale * k);
        if (dist > 4.5f)
            dist = 4.5f;
        actor_start_clip(self, 88, 18);
        creature->anim->rate = 1.0f;
        creature->anim->root_scale = dist;
        *(int *)(block + 0xf0) = 4;
        break;
    case 4:
        if (actor_clip_frame(self) == 12) {
            V(0x20)->x = BOSS->x;
            V(0x20)->y = BOSS->y;
            V(0x20)->z = BOSS->z;
            V(0x30)->x = PLAYER->x;
            V(0x30)->y = PLAYER->y;
            V(0x30)->z = PLAYER->z;
            { float *t = (float *)V(0x40);
              register float d4 asm("$f2");   /* nudge: the original compares case 4's distance in $f2 */
              d4 = distance_via(V(0x20), V(0x30), t, t + 4);
              if (d4 < 2.0f) {
                /* The read is spelled out with a barrier around it that writes no instruction: the original's
                 * assembler gives this read the one-word gp-relative form only in the branch's delay slot, and
                 * the load is the slot's filler once the barrier keeps the argument moves behind it (verified:
                 * with it the block reads lw a1,-28236(gp), move a0, lui/mtc1, jal, my word for word). */
                Actor *target = controlled_actor;
                register Actor *cone_self asm("$4");   /* nudge: the original moves a0 before the float constant */
                cone_self = self;
                __asm__ __volatile__("" ::: "memory");
                __asm__ __volatile__("" : : "r"(cone_self));
                if (actor_in_view_cone(100.0f, cone_self, target, 0)) {
                ((int *)DIR)[0] = 100;
                ((int *)DIR)[1] = 2;
                ((int *)DIR)[2] = 0;
                send_message(controlled_actor, self, MSG_HIT, (int)DIR, 0);
                }
              }
            }
        }
        if (actor_clip_done(self)) {
            *(int *)(block + 0xf0) = 5;
            actor_start_clip(self, 11, 1);
            boss58_point_x = rand_float_range(1.0f, 2.0f);
            creature->anim->root_scale = 1.0f;
        }
        break;
    case 5:
    default:
        break;
    }
    return 1;
}
