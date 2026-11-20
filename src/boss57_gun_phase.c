/* boss57_gun_phase 0x109040: UNCHECKED (match_check.py: NO MATCH, 219 words differ, ours 281 words, original 285;
 * the first vector is reached through other registers where the original uses v0 or copies it to a0, and the
 * floats and stack slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match, its
 * register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the switch's bodies in the
 * original's order (13 last, 15 repeating its two lines), the data block's base in a local, the VU0 distance as a
 * file-local inline over one pinned float[8], the original's locals reused across the cases (far_point is case
 * 11's dead copy and case 12's muzzle position, a is case 18's first vector, its second far point and case 12's
 * direction), two position pointers (the original keeps them in v0 and v1) and down left uninitialised (the
 * original has no store to it before the call).
 * Boss 0x57's gun phase, a state machine on
 * Creature.boss_phase (verified: jump table at 0x3f5790, phases 11 to 18;
 * other values do nothing).
 * 18: picks a far point from the player (boss_far_point_from_target, set level
 *     with the boss; the boss's own far point when it is within 2.5), stores
 *     it in boss57_gun_goal, idles, and falls into 16.
 * 16: turns towards the goal, then 17.   17: runs to the goal (radius 2.0),
 *     then flags boss57_state_flag and goes to 14.
 * 14: with the flag clear: idles, root scale 1.0, makes the player its target,
 *     picks a wait of 0.5 to 0.75 s and goes to 11; with it set: turns to the player.
 * 11: turns to the player; when it faces him counts the wait down by 1/30
 *     and, once it is over and the player (message 0x71) is not down, plays
 *     clip 93 and goes to 12.
 * 12: on clip frame 48 fires the boss's weapon from the muzzle at the player,
 *     else turns to the player at the armour's rate; when the clip is done
 *     plays clips 1 and 113 and goes to 13.
 * 13, 15: 15 plays clip 100 first; when the clip is done, 18.
 * The switch's bodies are in the original's order, so 13 is last and 15 repeats
 * its two lines: GCC merges the two ends into the one block the original has.
 * The original's locals are one set reused across the cases (far_point is case
 * 11's copy and case 12's muzzle position, `a` is case 18's first vector, its
 * second far point and case 12's direction), and it keeps the two position
 * pointers in separate variables (v0 and v1). */
#include "creature_update.h"
#include "path.h"
#include "rand.h"
#include "weapon.h"

OWN(0x40f588, float boss57_gun_timer);
OWN(0x40f58c, int boss57_gun_started);

/* The VU0 distance as this file inlines it (verified: the words are the original's, the same shape as
 * scriptent_update_common): one 16-byte-aligned float[8] with the second point at v[4..6], filled through a
 * pointer pinned to the register the original's stores use. */
static __inline__ float boss57_gun_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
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

void boss57_gun_phase(Creature *creature)
{
    Actor *self = (Actor *)creature;
    int *block = &creature->template_model;     /* the data block at +0x168; its word 60 is boss_phase */
    RwV3d boss_pos, player_pos, far_point, a, b, *p, *q;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = q->x; player_pos.y = q->y; player_pos.z = q->z;
    if (!boss57_gun_started)
        boss57_gun_started = 1;

    switch (block[60]) {
    case 15:
        if (creature->anim->clip != 100) {
            actor_start_clip(self, 100, 18);
            return;
        }
        /* the clip is done: the same two lines as case 13 (the joint tail is one block in the original) */
        if (actor_clip_done(self))
            block[60] = 18;
        return;
    case 18:
        {
            float distance;

            boss_far_point_from_target(&far_point, controlled_actor);
            far_point.y = boss_pos.y;   /* the point is level with the boss */
            a.x = boss_pos.x; a.y = boss_pos.y; a.z = boss_pos.z;
            b.x = far_point.x; b.y = far_point.y; b.z = far_point.z;
            distance = boss57_gun_distance(&a, &b);
            if (distance < 2.5f) {
                boss_far_point_from_target(&a, self);
                far_point.x = a.x; far_point.y = a.y; far_point.z = a.z;
            }
            boss57_gun_goal.x = far_point.x;
            block[60] = 16;
            boss57_gun_goal.y = far_point.y;
            boss57_gun_goal.z = far_point.z;
            actor_start_idle(self);
        }
        /* fall into 16 */
    case 16:
        if (!actor_turn_toward_point(self, &boss57_gun_goal, 0))
            return;
        block[60] = 17;
        actor_start_idle(self);
        return;
    case 17:
        if (!path_step_run(self, (PathNode *)&boss57_gun_goal, 2.0f))
            return;
        boss57_state_flag = 1;
        block[60] = 14;
        actor_start_idle(self);
        return;
    case 14:
        if (!boss57_state_flag) {
            actor_start_idle(self);
            creature->anim->root_scale = 1.0f;
            block[60] = 11;
            creature->target = controlled_actor;
            boss57_gun_timer = rand_float_range(0.5f, 0.75f);
        } else {
            actor_turn_toward_point(self, &player_pos, 0);
        }
        return;
    case 11:
        {
            int down;   /* the original leaves it unset: message 113 fills it, and it is read after that call */

            /* the original's own dead copy (never read: case 12 overwrites the point before its use) */
            far_point.x = player_pos.x; far_point.z = player_pos.z; far_point.y = boss_pos.y;
            if (actor_turn_toward_point(self, &player_pos, 0))
                actor_start_idle(self);
            boss57_gun_timer = boss57_gun_timer - 0.033333335f;
            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            if (boss57_gun_timer <= 0.0f && !down) {
                actor_start_clip(self, 93, 18);
                block[60] = 12;
            }
            return;
        }
    case 12:
        if (actor_clip_frame(self) == 48) {
            boss57_muzzle_position(creature, 0, &far_point);
            a.x = player_pos.x - far_point.x;
            a.y = player_pos.y - far_point.y;
            a.z = player_pos.z - far_point.z;
            weapon_hitscan((Weapon *)boss57_weapon, &far_point, &a, controlled_actor, 0);
        } else {
            actor_turn_at_rate(self, &player_pos, 0, creature->armor->field_10);
        }
        if (actor_clip_done(self)) {
            actor_start_clip(self, 1, 17);
            actor_start_clip(self, 113, 18);
            block[60] = 13;
        }
        return;
    case 13:
        if (actor_clip_done(self))
            block[60] = 18;
        return;
    default:
        return;
    }
}
