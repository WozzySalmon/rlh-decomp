/* boss57_melee_phase 0x108558: boss 0x57's melee phase, a state machine on
 * Creature.boss_phase (verified: jump table at 0x3f5750, phases 1 to 15;
 * 4 and others do nothing). The player "being down" is message 0x71.
 *   1  turns to a point level with itself, then plays clip 146 (a leap up)
 *      with the root scale set from the clip's travel, gravity and
 *      collision off, phase 2.
 *   2  on the clip's event frame shakes the ground (boss57_slam_shake);
 *      while the clip runs lifts itself to the player's height; when done
 *      restores scale, collision and gravity, clears the attack count and
 *      goes to 6 if the player is down, else 3.
 *   3  charges (boss57_charge); once close, clip 291 and phase 5.
 *   5  the run attack; when the upper clip is done, phase 8 (after an
 *      attack or with the player down) or clip 113 and phase 13.
 *   6  closes in on the player at twice its scale (mode 1, then 0), then
 *      clip 94 and phase 7; back to 3 once the player is up.
 *   7  on clip frames 14 and 54 hits the player (message 10, damage gun
 *      damage scale x 60 + 0.5, type 2) when he is within twice its scale
 *      and in a 45 degree cone ahead on the ground plane; when the clip is
 *      done, phase 8.
 *   8  picks a far point from the player, works out the leap's speed, 9.
 *   9  runs to the point's x, z; on arrival turns, clip 148 (a leap), 10;
 *      on the way, while flags2 bit 0x100000 is set, it also slides back along
 *      its right axis 0.05 a step.
 *   10 when the clip is done, clip 229 and phase 14.
 *   14 once boss57_state_flag is clear: idle, target the player, wait 0.5
 *      to 0.75 s, phase 11.
 *   11 faces the player, counts the wait down, then clip 93, phase 12.
 *   12 as the gun phase's: fires the weapon on frame 48; when the clip is
 *      done the volley count rises: under 3 back to 11 with a new wait,
 *      else phase 1.
 *   13, 15 wait for the clip (15 plays clip 100 first), then phase 3. */
#include "creature_update.h"
#include "path.h"
#include "rand.h"
#include "weapon.h"
#include "body.h"
#include "player.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f574, int boss57_melee_attacks);
OWN(0x40f578, int boss57_melee_volleys);
OWN(0x40f57c, float boss57_melee_leap_ratio);
OWN(0x40f580, float boss57_melee_timer);
OWN(0x40f584, int boss57_melee_started);

void boss57_melee_phase(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *player = controlled_actor;
    RwV3d boss_pos, player_pos, *p;
    RwV3d a, b, c;
    int down;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;
    if (!boss57_melee_started)
        boss57_melee_started = 1;

    switch (creature->boss_phase) {
    case 15:
        if (creature->anim->clip != 100) {
            actor_start_clip(self, 100, 18);
            return;
        }
        /* fall to the wait for the clip */
    case 13:
        if (actor_clip_done(self))
            creature->boss_phase = 3;
        return;
    case 1:
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        a.x = p->x;
        a.y = p->y;
        a.z = p->z;
        if (a.z < 198.0f)
            a.z = a.z + 1.0f;
        else
            a.z = a.z - 1.0f;
        if (!actor_turn_toward_point(self, &a, 0))
            return;
        b.x = player_pos.x - boss_pos.x;       /* dead in the original too */
        b.y = player_pos.y - boss_pos.y;
        b.z = player_pos.z - boss_pos.z;
        actor_start_clip(self, 146, 2);
        creature->boss_phase = 2;
        {
            float r = b.y / boss57_clip146_offset.z;

            creature->anim->root_scale = r < 0.0f ? -r : r;
        }
        actor_disable_gravity(self);
        body_disable_collision(self);
        return;
    case 2:
        if (actor_clip_on_event_frame(self)) {
            boss57_slam_shake(self, &boss_pos, &player_pos, 3.0f, 3.0f, 0.05f, 20.0f);
            return;
        }
        if (!actor_clip_done(self)) {
            if (boss_pos.y < player_pos.y) {
                boss_pos.y = player_pos.y;
                self->last_pos.x = boss_pos.x;
                self->last_pos.y = player_pos.y;
                self->last_pos.z = boss_pos.z;
                actor_set_body_position(self, &boss_pos);
                creature->flags2 |= 0x40000;
            }
            return;
        }
        creature->flags2 &= ~4u;
        creature->anim->root_scale = 1.0f;
        body_enable_collision(self);
        actor_enable_gravity(self);
        down = 0;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        creature->boss_phase = down ? 6 : 3;
        boss57_melee_attacks = 0;
        return;
    case 3:
        if (!boss57_charge(creature))
            return;
        creature->boss_phase = 5;
        actor_start_clip(self, 291, 2);
        boss57_melee_attacks = boss57_melee_attacks + 1;
        return;
    case 5:
        boss57_run_attack(creature);
        if (!actor_upper_done(self))
            return;
        down = 0;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        if (boss57_melee_attacks > 0 || down) {
            creature->boss_phase = 8;
        } else {
            actor_start_clip(self, 113, 18);
            creature->boss_phase = 13;
        }
        return;
    case 6: {
        float reach = creature->model_scale + creature->model_scale;

        down = 0;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        if (!down)
            creature->boss_phase = 3;
        if (!actor_close_in_on_target(self, controlled_actor, reach, 0.0f, 1))
            return;
        if (!actor_close_in_on_target(self, controlled_actor, reach, 0.0f, 0))
            return;
        creature->boss_phase = 7;
        actor_start_clip(self, 94, 18);
        return;
    }
    case 7: {
        int frame = actor_clip_frame(self);

        if (frame == 14 || frame == 54) {
            RwV3d from, to, fwd, dir, tmp;
            RwMatrix *m;
            CreatureHit hit;
            float len, range, dot;
            int in_reach;

            p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
            from.x = p->x; from.y = p->y; from.z = p->z;
            p = player->attach ? actor_target_position(player->attach) : &player->pos;
            to.x = p->x; to.y = p->y; to.z = p->z;
            dir.x = to.x - from.x;
            dir.y = to.y - from.y;
            dir.z = to.z - from.z;
            if (creature->attach) {
                m = path_point_position(creature->attach);
                p = &m->at;
            } else {
                p = &self->forward;
            }
            fwd.x = p->x; fwd.y = p->y; fwd.z = p->z;
            dir.y = 0.0f;                       /* the ground plane */
            tmp.x = dir.x; tmp.y = dir.y; tmp.z = dir.z;
            range = creature->model_scale + creature->model_scale;
            len = vu0_sqrt(tmp.x * tmp.x + tmp.y * tmp.y + tmp.z * tmp.z);
            dir.x = dir.x / len;
            dir.y = dir.y / len;
            dir.z = dir.z / len;
            dot = fwd.x * dir.x + fwd.y * dir.y + fwd.z * dir.z;
            in_reach = 0;
            if (len < range && 0.707f < dot)
                in_reach = 1;
            if (in_reach) {
                hit.damage = (int)(creature->gun_damage_scale * 60.0f + 0.5f);
                hit.type = 2;
                hit.joint = 0;
                actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0);
            }
        }
        if (actor_clip_done(self))
            creature->boss_phase = 8;
        return;
    }
    case 8:
        boss_far_point_from_target(&a, controlled_actor);
        boss57_melee_leap_ratio = (boss57_clip148_offset.y < 0.0f ? -boss57_clip148_offset.y : boss57_clip148_offset.y)
                                  * ((a.y - player_pos.y) / boss57_clip148_offset.z);
        boss57_melee_goal.x = a.x;
        boss57_melee_goal.z = a.z;
        boss57_melee_goal.y = a.y;
        creature->boss_phase = 9;
        return;
    case 9:
        a.x = boss57_melee_goal.x;
        a.y = boss57_melee_goal.y;
        a.z = boss57_melee_goal.z;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        c.x = p->x; c.y = p->y; c.z = p->z;     /* dead in the original too */
        a.y = boss_pos.y;
        if (path_step_run(self, (PathNode *)&a, boss57_melee_leap_ratio)) {
            if (!actor_turn_toward_point(self, &a, 0))
                return;
            creature->anim->root_scale = (boss57_melee_goal.y - boss_pos.y) / boss57_clip148_offset.z;
            creature->boss_phase = 10;
            actor_start_clip(self, 148, 18);
            actor_disable_gravity(self);
            body_disable_collision(self);
            creature->flags2 |= 4;
            return;
        }
        if (!(creature->flags2 & 0x100000))
            return;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        a.x = p->x; a.y = p->y; a.z = p->z;
        if (creature->attach) {
            RwMatrix *m = path_point_position(creature->attach);

            b.x = -m->right.x;
            b.y = -m->right.y;
            b.z = -m->right.z;
        } else {
            b.x = -creature->back_axis.x;
            b.y = -creature->back_axis.y;
            b.z = -creature->back_axis.z;
        }
        a.x = a.x + b.x * 0.05f;
        a.y = a.y + b.y * 0.05f;
        a.z = a.z + b.z * 0.05f;
        actor_set_body_position(self, &a);
        return;
    case 10:
        if (!actor_clip_done(self))
            return;
        actor_start_clip(self, 229, 17);
        creature->boss_phase = 14;
        boss57_state_flag = 1;
        return;
    case 14:
        if (boss57_state_flag)
            return;
        actor_start_idle(self);
        creature->boss_phase = 11;
        creature->anim->root_scale = 1.0f;
        creature->target = controlled_actor;
        boss57_melee_volleys = 0;
        boss57_melee_timer = rand_float_range(0.5f, 0.75f);
        return;
    case 11:
        if (actor_turn_toward_point(self, &player_pos, 0))
            actor_start_idle(self);
        boss57_melee_timer = boss57_melee_timer - 0.033333335f;
        down = 0;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        if (boss57_melee_timer <= 0.0f && !down) {
            actor_start_clip(self, 93, 18);
            creature->boss_phase = 12;
        }
        return;
    case 12:
        if (actor_clip_frame(self) == 48) {
            boss57_muzzle_position(creature, 0, &a);
            b.x = player_pos.x - a.x;
            b.y = player_pos.y - a.y;
            b.z = player_pos.z - a.z;
            weapon_hitscan((Weapon *)boss57_weapon, &a, &b, controlled_actor, 0);
        } else {
            actor_turn_at_rate(self, &player_pos, 0, creature->armor->field_10);
        }
        if (!actor_clip_done(self))
            return;
        actor_start_clip(self, 1, 17);
        boss57_melee_volleys = boss57_melee_volleys + 1;
        if (boss57_melee_volleys < 3) {
            boss57_melee_timer = rand_float_range(0.5f, 0.75f);
            creature->boss_phase = 11;
        } else {
            creature->boss_phase = 1;
        }
        return;
    default:
        return;
    }
}
