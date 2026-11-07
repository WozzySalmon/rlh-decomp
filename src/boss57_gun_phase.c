/* boss57_gun_phase 0x109040: boss 0x57's gun phase, a state machine on
 * Creature.boss_phase (verified: jump table at 0x3f5790, phases 11 to 18;
 * other values do nothing).
 * 18: picks a far point from the player (boss_far_point_from_target, set level
 *     with the boss; the boss's own far point when it is within 2.5), stores
 *     it in boss57_gun_goal and turns towards it, then 17.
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
 * 13, 15: 15 plays clip 100 first; when the clip is done, 18. */
#include "creature_update.h"
#include "path.h"
#include "rand.h"
#include "weapon.h"

void boss57_gun_phase(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *player = controlled_actor;
    RwV3d boss_pos, player_pos, *p;
    RwV3d far_point, tmp, from, to;
    int down;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;
    if (!boss57_gun_started)
        boss57_gun_started = 1;

    switch (creature->boss_phase) {
    case 15:
        if (creature->anim->clip != 100) {
            actor_start_clip(self, 100, 18);
            return;
        }
        /* fall to the wait for the clip */
    case 13:
        if (actor_clip_done(self))
            creature->boss_phase = 18;
        return;
    case 18:
        boss_far_point_from_target(&far_point, controlled_actor);
        far_point.y = boss_pos.y;       /* the point is level with the boss */
        if (vu0_distance(&boss_pos, &far_point) < 2.5f) {
            boss_far_point_from_target(&tmp, self);
            far_point.x = tmp.x; far_point.y = tmp.y; far_point.z = tmp.z;
        }
        boss57_gun_goal.x = far_point.x;
        creature->boss_phase = 16;
        boss57_gun_goal.y = far_point.y;
        boss57_gun_goal.z = far_point.z;
        actor_start_idle(self);
        /* fall into 16 */
    case 16:
        if (!actor_turn_toward_point(self, &boss57_gun_goal, 0))
            return;
        creature->boss_phase = 17;
        actor_start_idle(self);
        return;
    case 17:
        if (!path_step_run(self, (PathNode *)&boss57_gun_goal, 2.0f))
            return;
        boss57_state_flag = 1;
        creature->boss_phase = 14;
        actor_start_idle(self);
        return;
    case 14:
        if (!boss57_state_flag) {
            actor_start_idle(self);
            creature->anim->root_scale = 1.0f;
            creature->boss_phase = 11;
            creature->target = controlled_actor;
            boss57_gun_timer = rand_float_range(0.5f, 0.75f);
        } else {
            actor_turn_toward_point(self, &player_pos, 0);
        }
        return;
    case 11:
        if (actor_turn_toward_point(self, &player_pos, 0))
            actor_start_idle(self);
        boss57_gun_timer = boss57_gun_timer - 0.033333335f;
        down = 0;
        actor_send_message(controlled_actor, self, 113, (int)&down, 0);
        if (boss57_gun_timer <= 0.0f && !down) {
            actor_start_clip(self, 93, 18);
            creature->boss_phase = 12;
        }
        return;
    case 12:
        if (actor_clip_frame(self) == 48) {
            boss57_muzzle_position(creature, 0, &from);
            to.x = player_pos.x - from.x;
            to.y = player_pos.y - from.y;
            to.z = player_pos.z - from.z;
            weapon_hitscan((Weapon *)boss57_weapon, &from, &to, controlled_actor, 0);
        } else {
            actor_turn_at_rate(self, &player_pos, 0, creature->armor->field_10);
        }
        if (actor_clip_done(self)) {
            actor_start_clip(self, 1, 17);
            actor_start_clip(self, 113, 18);
            creature->boss_phase = 13;
        }
        return;
    default:
        return;
    }
}
