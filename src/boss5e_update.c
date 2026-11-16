/* boss5e_update 0x10bfd8: per-update behaviour of boss 0x5e, run by
 * creature_update with the boss stage; stages other than 1 return 0.
 * The first update records the boss's owner (Actor.owner) and position,
 * starts clip 229 and CREATURE_STATE_FLEE. Returns 0 while the state has
 * CREATURE_STATE_DEAD_MASK (dying). Phases of Creature.boss_phase (verified):
 *  0  tells the owner message 114, turns to the player (boss5e_turn_to_path);
 *     if the owner left its payload nonzero: phase 1, tells itself message
 *     63 with the player, AI flag 1 set, countdown 1.
 *  1  waits for CREATURE_STATE_MELEE (an attack) to end; when the countdown is
 *     over: phase 2, CREATURE_STATE_RUN_PATH. (Returns 0 until then.)
 *  2  runs back to the recorded position (radius 2.0); there: idle,
 *     CREATURE_STATE_TURN_TO_POINT, phase 3. On the way, when within 2.0 of the player: if the
 *     player (message 0x71) is not down and in front (dot with the unit
 *     direction above 0.7071) hits him twice (damage 1 type 12; damage 25
 *     type 0); if he is down and alive pushes him sideways by the armour
 *     record's +0x08 along the negated right axis (towards the side the
 *     direction leans to) and sets his flags2 0x40000.
 *  3  turns to the player; then phase 0, CREATURE_STATE_FLEE, clip 229, tells
 *     the owner message 1.
 * Returns 1 when it handled the update. */
#include "creature_update.h"
#include "path.h"
#include "player.h"

int boss5e_update(Creature *creature, int stage)
{
    Actor *self = (Actor *)creature;
    Actor *player;
    RwV3d boss_pos, player_pos, *p;
    RwV3d dir, fwd, push, from;
    CreatureHit hit;
    float len, dot, mag;
    int tmp, state, phase;

    if (stage != 1)
        return 0;
    if (!boss5e_started) {
        boss5e_owner = self->owner;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        boss5e_start_pos.x = p->x;
        boss5e_started = 1;
        boss5e_start_pos.y = p->y;
        creature->boss_phase = 0;
        creature->state = CREATURE_STATE_FLEE;
        boss5e_start_pos.z = p->z;
        actor_start_clip(self, 229, 17);
    }
    if (creature->state & CREATURE_STATE_DEAD_MASK)
        return 0;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    player = controlled_actor;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;

    phase = creature->boss_phase;
    if (phase == 1) {
        /* waits for the end of an attack (CREATURE_STATE_MELEE) */
        state = creature->state;
        if (boss5e_last_state == CREATURE_STATE_MELEE && state != boss5e_last_state) {
            boss5e_countdown = boss5e_countdown - 1;
            if (boss5e_countdown <= 0) {
                creature->boss_phase = 2;
                creature->state = CREATURE_STATE_RUN_PATH;
                boss5e_last_state = CREATURE_STATE_RUN_PATH;
                return 1;
            }
        }
        boss5e_last_state = state;
        return 0;
    }
    if (phase == 0) {
        tmp = 1;
        actor_send_message(boss5e_owner, self, MSG_QUERY_STATE, (int)&tmp, 0);
        boss5e_turn_to_path(creature, &player_pos, 0);
        if (tmp) {
            creature->boss_phase = 1;
            actor_send_message(self, self, 63, (int)controlled_actor, 0);
            creature->ai_flags |= 1;
            boss5e_countdown = 1;
        }
        return 1;
    }
    if (phase == 2) {
        if (path_step_run(self, (PathNode *)&boss5e_start_pos, 2.0f)) {
            actor_start_idle(self);
            creature->state = CREATURE_STATE_TURN_TO_POINT;
            creature->boss_phase = 3;
            return 1;
        }
        dir.x = player_pos.x - boss_pos.x;
        dir.y = player_pos.y - boss_pos.y;
        dir.z = player_pos.z - boss_pos.z;
        len = vu0_sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        if (!(len < 2.0f))
            return 1;
        tmp = 0;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&tmp, 0);
        dir.x = dir.x / len;
        dir.y = dir.y / len;
        dir.z = dir.z / len;
        if (!tmp) {
            if (creature->attach)
                p = &path_point_position(creature->attach)->at;
            else
                p = &self->forward;
            fwd.x = p->x; fwd.y = p->y; fwd.z = p->z;
            dot = fwd.x * dir.x + fwd.y * dir.y + fwd.z * dir.z;
            if (0.7071f < dot) {
                hit.damage = 1;
                hit.type = 12;
                hit.joint = 0;
                actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0);
                hit.damage = 25;
                hit.type = 0;
                hit.joint = 0;
                actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0);
            }
            return 1;
        }
        player = controlled_actor;
        if (ACTOR_HEALTH(player) <= 0)
            return 1;
        if (creature->attach) {
            RwMatrix *m = path_point_position(creature->attach);

            fwd.x = -m->right.x;
            fwd.y = -m->right.y;
            fwd.z = -m->right.z;
        } else {
            fwd.x = -creature->back_axis.x;
            fwd.y = -creature->back_axis.y;
            fwd.z = -creature->back_axis.z;
        }
        from.x = player_pos.x; from.y = player_pos.y; from.z = player_pos.z;
        dot = fwd.x * dir.x + fwd.y * dir.y + fwd.z * dir.z;
        if (dot < 0.0f)
            mag = -creature->armor->field_08;
        else
            mag = creature->armor->field_08;
        push.x = mag * fwd.x;
        push.y = mag * fwd.y;
        push.z = mag * fwd.z;
        player_pos.x = player_pos.x + push.x;
        player_pos.y = player_pos.y + push.y;
        player_pos.z = player_pos.z + push.z;
        player->last_pos.x = from.x;
        player->last_pos.y = from.y;
        player->last_pos.z = from.z;
        actor_set_body_position(player, &player_pos);
        controlled_actor->flags2 |= 0x40000;
        return 1;
    }
    if (phase == 3) {
        if (!boss5e_turn_to_path(creature, &player_pos, 0))
            return 1;
        creature->boss_phase = 0;
        creature->state = CREATURE_STATE_FLEE;
        actor_start_clip(self, 229, 17);
        actor_send_message(boss5e_owner, self, MSG_START, 0, 0);
        return 1;
    }
    return 0;
}
