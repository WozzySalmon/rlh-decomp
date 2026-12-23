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
#include "boss.h"

OWN(0x40f574, int boss57_melee_attacks);
OWN(0x40f578, int boss57_melee_volleys);
OWN(0x40f57c, float boss57_melee_leap_ratio);
OWN(0x40f580, float boss57_melee_timer);
OWN(0x40f584, int boss57_melee_started);

void boss57_melee_phase(Creature *creature)
{
    Actor *self = (Actor *)creature;
    int *block = &creature->template_model;     /* the data block at +0x168; its word 60 is boss_phase */
    float *d = (float *)block;                  /* the same block's floats: 41 is the gun damage scale */
    RwV3d boss_pos, player_pos, a, b, c, fwd, tmp;
    RwV3d *p, *q;
    RwMatrix *m;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = q->x; player_pos.y = q->y; player_pos.z = q->z;
    if (!boss57_melee_started)
        boss57_melee_started = 1;

    switch (block[60]) {
    case 15:
        if (creature->anim->clip != 100) {
            actor_start_clip(self, 100, 18);
            return;
        }
        /* fall to the wait for the clip (the original writes this body out twice, here and in case 13) */
        if (actor_clip_done(self))
            block[60] = 3;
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
        b.x = player_pos.x - boss_pos.x;
        b.y = player_pos.y - boss_pos.y;
        b.z = player_pos.z - boss_pos.z;
        actor_start_clip(self, 146, 2);
        block[60] = 2;
        creature->anim->root_scale = __builtin_fabsf(b.y / boss57_clip146_offset.z);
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
                RwV3d *lp = &self->last_pos;

                boss_pos.y = player_pos.y;
                lp->x = boss_pos.x;
                lp->y = player_pos.y;
                lp->z = boss_pos.z;
                actor_set_body_position(self, &boss_pos);
                creature->flags2 |= 0x40000;
            }
            return;
        }
        creature->flags2 &= ~4u;
        creature->anim->root_scale = 1.0f;
        body_enable_collision(self);
        actor_enable_gravity(self);
        {
            int down;   /* the original leaves it unset: message 0x71 fills it */

            actor_send_message(controlled_actor, self, 113, (int)&down, 0);
            if (down)
                block[60] = 6;
            else
                block[60] = 3;
        }
        boss57_melee_attacks = 0;
        return;
    case 3:
        if (!boss57_charge(creature))
            return;
        block[60] = 5;
        actor_start_clip(self, 291, 2);
        boss57_melee_attacks = boss57_melee_attacks + 1;
        return;
    case 5:
        boss57_run_attack(creature);
        if (!actor_upper_done(self))
            return;
        {
            int down;

            actor_send_message(controlled_actor, self, 113, (int)&down, 0);
            if (boss57_melee_attacks > 0 || down) {
                block[60] = 8;
            } else {
                actor_start_clip(self, 113, 18);
                block[60] = 13;
            }
        }
        return;
    case 13:
        if (actor_clip_done(self))
            block[60] = 3;
        return;
    case 6:
        {
            float reach = creature->model_scale + creature->model_scale;
            int down;

            actor_send_message(controlled_actor, self, 113, (int)&down, 0);
            if (!down)
                block[60] = 3;
            if (!actor_close_in_on_target(self, controlled_actor, reach, 0.0f, 1))
                return;
            if (!actor_close_in_on_target(self, controlled_actor, reach, 0.0f, 0))
                return;
            block[60] = 7;
            actor_start_clip(self, 94, 18);
            return;
        }
    case 7:
        {
            int frame = actor_clip_frame(self);

            if (frame == 14 || frame == 54) {
                register float fx asm("$f1");   /* nudge: the original loads the forward's x into $f1 in each arm */
                float len, range, dot;
                int in_reach;

                p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
                a.x = p->x; a.y = p->y; a.z = p->z;
                p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
                b.x = p->x; b.y = p->y; b.z = p->z;
                c.x = b.x - a.x;
                c.y = b.y - a.y;
                c.z = b.z - a.z;
                if (creature->attach) {
                    p = &path_point_position(creature->attach)->at;
                    fx = p->x;
                } else {
                    p = &self->forward;
                    fx = p->x;
                }
                fwd.x = fx;
                fwd.y = p->y; fwd.z = p->z;
                asm volatile("" ::: "memory");   /* nudge: keeps the forward's three stores together, as the original has them */
                c.y = 0.0f;                     /* the ground plane */
                tmp.x = c.x; tmp.y = c.y; tmp.z = c.z;
                range = creature->model_scale + creature->model_scale;
                len = boss_vu0_length_in_place(&tmp);
                c.x = c.x / len;
                c.y = c.y / len;
                c.z = c.z / len;
                dot = fwd.x * c.x + fwd.y * c.y + fwd.z * c.z;
                in_reach = 0;
                if (len < range && 0.707f < dot)
                    in_reach = 1;
                if (in_reach) {
                    ((CreatureHit *)&tmp)->type = 2;
                    ((CreatureHit *)&tmp)->joint = 0;
                    ((CreatureHit *)&tmp)->damage = (int)(d[41] * 60.0f + 0.5f);
                    actor_send_message(controlled_actor, self, 10, (int)&tmp, 0);
                }
            }
            if (actor_clip_done(self))
                block[60] = 8;
            return;
        }
    case 8:
        boss_far_point_from_target(&a, controlled_actor);
        boss57_melee_goal.x = a.x;
        boss57_melee_goal.z = a.z;
        boss57_melee_goal.y = a.y;
        block[60] = 9;
        boss57_melee_leap_ratio = __builtin_fabsf(boss57_clip148_offset.y)
                                  * ((a.y - player_pos.y) / boss57_clip148_offset.z);
        return;
    case 9:
        a.x = boss57_melee_goal.x;
        a.y = boss57_melee_goal.y;
        a.z = boss57_melee_goal.z;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        b.x = p->x; b.y = p->y; b.z = p->z;     /* dead in the original too */
        a.y = boss_pos.y;
        if (path_step_run(self, (PathNode *)&a, boss57_melee_leap_ratio)) {
            if (!actor_turn_toward_point(self, &a, 0))
                return;
            creature->anim->root_scale = (boss57_melee_goal.y - boss_pos.y) / boss57_clip148_offset.z;
            block[60] = 10;
            actor_start_clip(self, 148, 18);
            actor_disable_gravity(self);
            body_disable_collision(self);
            creature->flags2 |= 4;
            return;
        }
        if (!(creature->flags2 & 0x100000))
            return;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        c.x = p->x; c.y = p->y; c.z = p->z;
        if (creature->attach) {
            m = path_point_position(creature->attach);
            tmp.z = -m->right.z;
            tmp.x = -m->right.x;
            tmp.y = -m->right.y;
        } else {
            tmp.x = -creature->back_axis.x;
            tmp.z = -creature->back_axis.z;
            tmp.y = -creature->back_axis.y;
        }
        fwd.x = tmp.x * 0.05f;
        fwd.y = tmp.y * 0.05f;
        fwd.z = tmp.z * 0.05f;
        c.x = c.x + fwd.x;
        c.y = c.y + fwd.y;
        c.z = c.z + fwd.z;
        actor_set_body_position(self, &c);
        return;
    case 10:
        if (!actor_clip_done(self))
            return;
        actor_start_clip(self, 229, 17);
        block[60] = 14;
        boss57_state_flag = 1;
        return;
    case 14:
        if (!boss57_state_flag) {
            actor_start_idle(self);
            block[60] = 11;
            creature->anim->root_scale = 1.0f;
            creature->target = controlled_actor;
            boss57_melee_volleys = 0;
            boss57_melee_timer = rand_float_range(0.5f, 0.75f);
        }
        return;
    case 11:
        {
            int down;

            a.x = player_pos.x;
            a.z = player_pos.z;                 /* dead in the original too */
            a.y = boss_pos.y;
            if (actor_turn_toward_point(self, &player_pos, 0))
                actor_start_idle(self);
            boss57_melee_timer = boss57_melee_timer - 0.033333335f;
            actor_send_message(controlled_actor, self, 113, (int)&down, 0);
            if (boss57_melee_timer <= 0.0f && !down) {
                actor_start_clip(self, 93, 18);
                block[60] = 12;
            }
            return;
        }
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
            block[60] = 11;
        } else {
            block[60] = 1;
        }
        return;
    default:
        return;
    }
}
