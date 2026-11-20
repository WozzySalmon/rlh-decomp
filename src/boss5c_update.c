/* boss5c_update 0x10fa50: UNCHECKED (match_check.py: NO MATCH, 142 words differ, ours 323 words, original 327; the
 * block is filled through other registers where the original uses v0, and the new idle state is not kept in a0
 * across its two stores; 2026-11-20: was a forced match, its two register pins dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the phases work from the creature's data block (word 60 is boss_phase),
 * the four globals it reaches gp-relative are OWN, the two positions' pointers are separate locals (the second one
 * gives the original's jump over its else block), the cases break to one shared return 1, case 7 stores flags2
 * before flags, the VU0 distance is the file's own inline over one aligned float[8] filled through a pinned
 * pointer from the operands' element-wise copies, and a nudge pins the new state CREATURE_STATE_IDLE in a0.
 * per-update behaviour of boss 0x5c, run by
 * creature_update with the boss stage. A creature with flag 2 (hidden)
 * restarts the machine. Returns 0 while the state has CREATURE_STATE_DEAD_MASK (dying,
 * after setting animation rate and root scale to 1.0) and for stages other
 * than 1. Phases of Creature.boss_phase (verified: jump table at 0x3f5a10):
 *  0  turns to the player; then clip 100, phase 1.
 *  1  when the clip is done: clip 95, wait 0.5 s, flags2 bit 4 (shown), 2.
 *  2  turns to the player while the wait runs; then waits 5 to 10 s,
 *     boss5c_mark, phase 3.
 *  3, 4  counts the wait down calling boss5c_attack each update; then clip
 *     11, a 5 s pause, root scale 0, flags2 bit 4 cleared, phase 5.
 *  5  counts the pause down; then idle, CREATURE_STATE_IDLE, root scale 1.0, no hits
 *     counted, phase 6.
 *  6  returns 0 until three attacks (CREATURE_STATE_MELEE ended) have been seen;
 *     then phase 0 when the player is more than 7.5 away, else clip 1,
 *     the glow timer cleared, phase 7.
 *  7  tint rising, flag 0x80000, flags2 bit 4, 2 s, phase 8.
 *  8  keeps 7.5 away from the player for the 2 s, then clip 1, flags
 *     undone, phase 9.
 *  9  clears the flags and the tint, phase 0.
 * Returns 1 when it handled the update. */
#include "creature_update.h"
#include "path.h"
#include "rand.h"

OWN(0x411148, int boss5c_hits);              /* boss.h names it */
OWN(0x41114c, float boss5c_glow_timer);      /* boss.h names it */
OWN(0x411150, float boss5c_pause_timer);     /* boss.h names it */
OWN(0x411154, int boss5c_last_state);        /* boss.h names it */

/* The VU0 distance as this file inlines it (verified: the words are the original's): one 16-byte-aligned float[8]
 * (the second operand at v[4..6]), filled through a pinned pointer so the operands' element-wise copies in the
 * frame are read back out of their slots, the first store frame-relative and the rest based off the vector's
 * address (4(v0), 16(v0), 20(v0), 24(v0)); the root's bits come back through v0. */
static __inline__ float boss5c_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    v[0] = a->x;
    pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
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
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

int boss5c_update(Creature *creature, int stage)
{
    Actor *self = (Actor *)creature;
    int *block = &creature->template_model;  /* the data block at +0x168; its word 60 is boss_phase */
    RwV3d boss_pos, player_pos, *p, *q;
    RwV3d arg_a, arg_b;         /* the distance's two operands, copied as its by-value parameters were */
    int state;
    int idle_state;

    if (creature->flags & 2) {
        boss5c_hits = 0;
        boss5c_glow_timer = 0.0f;
        boss5c_timer = 0.0f;
        boss5c_pause_timer = 0.0f;
        block[60] = 0;
    }
    state = creature->state;
    if (state & CREATURE_STATE_DEAD_MASK) {
        creature->anim->rate = 1.0f;
        creature->anim->root_scale = 1.0f;
        return 0;
    }
    if (stage != 1)
        return 0;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = q->x; player_pos.y = q->y; player_pos.z = q->z;

    switch (block[60]) {
    case 0:
        if (actor_turn_toward_point(self, &player_pos, 0)) {
            actor_start_clip(self, 100, 18);
            block[60] = 1;
        }
        return 1;
    case 1:
        if (actor_clip_done(self)) {
            actor_start_clip(self, 95, 17);
            block[60] = 2;
            boss5c_timer = 0.5f;
            creature->flags2 |= 4;
        }
        break;
    case 2:
        if (boss5c_timer > 0.0f) {
            boss5c_timer = boss5c_timer - 0.033333335f;
            actor_turn_at_rate(self, &player_pos, 0, creature->armor->field_10);
            return 1;
        }
        boss5c_timer = rand_float_range(5.0f, 10.0f);
        block[60] = 3;
        boss5c_mark(creature);
        return 1;
    case 3:
    case 4:
        if (boss5c_timer > 0.0f) {
            boss5c_timer = boss5c_timer - 0.033333335f;
            boss5c_attack(creature);
            return 1;
        }
        actor_start_clip(self, 11, 17);
        block[60] = 5;
        boss5c_pause_timer = 5.0f;
        creature->anim->root_scale = 0.0f;
        creature->flags2 &= ~4u;
        break;
    case 5:
        if (boss5c_pause_timer > 0.0f) {
            boss5c_pause_timer = boss5c_pause_timer - 0.033333335f;
            break;
        }
        actor_start_idle(self);
        block[60] = 6;
        idle_state = CREATURE_STATE_IDLE;
        creature->state = idle_state;
        creature->anim->root_scale = 1.0f;
        boss5c_last_state = idle_state;
        boss5c_hits = 0;
        break;
    case 6:
        state = creature->state;
        if (boss5c_last_state == CREATURE_STATE_MELEE && state != boss5c_last_state) {
            boss5c_hits = boss5c_hits + 1;
            if (boss5c_hits >= 3) {
                arg_a.x = player_pos.x; arg_a.y = player_pos.y; arg_a.z = player_pos.z;
                arg_b.x = boss_pos.x; arg_b.y = boss_pos.y; arg_b.z = boss_pos.z;
                if (7.5f < boss5c_distance(&arg_a, &arg_b)) {
                    block[60] = 0;
                    break;
                }
                block[60] = 7;
                actor_start_clip(self, 1, 17);
                boss5c_glow_timer = 0.0f;
                break;
            }
        }
        boss5c_last_state = state;
        return 0;
    case 7:
        ACTOR_TINT_RISING(self) = 1;
        creature->flags2 |= 4;
        creature->flags |= 0x80000;
        block[60] = 8;
        boss5c_glow_timer = 2.0f;
        break;
    case 8:
        actor_keep_away(self, &player_pos, 7.5f);
        if (boss5c_glow_timer <= 0.0f) {
            actor_start_clip(self, 1, 17);
            block[60] = 9;
            boss5c_glow_timer = 2.0f;
            creature->flags2 &= ~4u;
            creature->flags &= ~0x80000u;
            break;
        }
        boss5c_glow_timer = boss5c_glow_timer - 0.033333335f;
        break;
    case 9:
        creature->flags2 &= ~4u;
        creature->flags &= ~0x80000u;
        ACTOR_TINT_RISING(self) = 0;
        block[60] = 0;
        break;
    }
    return 1;
}
