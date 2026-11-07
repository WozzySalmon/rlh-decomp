/* player_change_state 0x139250: runs a state command on the player (the script
 * and cutscene controller's way in). command->state picks the case, from a jump
 * table of 45: the ladder states (3 to 10) turn gravity off and play the ladder
 * clips, 0xb the death, 0xe names an actor to keep a distance to, 0xf and 0x26
 * draw or put away a weapon, 0x11 and 0x12 reset to the idle, 0x13 waits, 0x14
 * messages the characters around, the posed states (0x1f, 0x22, 0x27, 0x28) play
 * the posed clip, the rest play a one-off clip. Unlisted states do nothing. */
#include "player.h"
#include "actor_update.h"

void body_use_joint_sphere(Actor *actor);                  /* 0x1a7858 */
void actor_disable_gravity(Actor *actor);                  /* 0x18d0e8 */
int actor_clip_done(Actor *actor);                         /* 0x1920e0 */

void player_change_state(Player *p, PlayerCommand *cmd)
{
    Actor *actor = &p->actor;
    AnimState *anim;
    int clip, next, mode;
    Actor *found;

    switch (cmd->state) {
    case 1:
        if (!actor_is_weapon(p->weapon))
            return;
        p->armed = 1;
        actor_start_clip(actor, player_pose_clip(p), 1);
        p->actor.anim->state = 3;
        p->state = 3;
        return;
    case 3:
        actor_disable_gravity(actor);
        p->ladder_timer = (float)cmd->count;
        clip = 0xd0; mode = 0x1006;
        break;
    case 4:
        p->ladder_timer = 0.0f;
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        clip = 0xd0; mode = 0x56;
        break;
    case 5:
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        clip = 0xce; mode = 0x12;
        break;
    case 6:
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        clip = 0xcf; mode = 0x12;
        break;
    case 7:
        p->ladder_timer = 0.0f;
        actor_disable_gravity(actor);
        clip = 0xd0; mode = 0x1002;
        break;
    case 8:
        actor_disable_gravity(actor);
        clip = 0xce; mode = 6;
        break;
    case 9:
        actor_disable_gravity(actor);
        clip = 0xcf; mode = 6;
        break;
    case 10:
        actor_disable_gravity(actor);
        p->ladder_timer = (float)cmd->count;
        clip = 0xd0; mode = 0x42;
        break;
    case 0xb:
        p->health = 0;
        actor_start_clip(actor, 0xf8, 0x812);
        actor->flags |= 0x1000000;
        p->state = 0x38;
        body_use_joint_sphere(actor);
        p->state_return = 0x15;
        return;
    case 0xd:
        clip = 0x22; mode = 2;
        break;
    case 0xe:
        if (cmd->actor_index == -1 || !(0.0f < cmd->radius)) {
            p->follow_actor = 0;
            return;
        }
        found = actor_by_decl_index(cmd->actor_index);
        p->follow_actor = found;
        if (!found || ACTOR_HEALTH(found) <= 0) {
            p->follow_actor = 0;
            return;
        }
        p->step_radius = cmd->radius;
        return;
    case 0xf:
        if (cmd->weapon_type == 0) {
            Weapon *w;

            if (!actor_is_weapon(p->weapon))
                return;
            w = p->weapon;
            p->weapon = 0;
            w->actor.flags |= 8;
            player_start_clip_unless_playing(p, 1, 1);
            return;
        }
        if (!player_cycle_weapon(p, 0, cmd->weapon_type))
            return;
        attach_to_joint(actor, &p->weapon->actor, 0x433);
        p->weapon->actor.flags &= ~8u;
        player_start_clip_unless_playing(p, 0x38, 1);
        return;
    case 0x10:
        player_start_weapon_draw_or_stow(p, 0x12, 0);
        return;
    case 0x11:
    case 0x12:
        p->armed = 0;
        actor->anim->state = cmd->state == 0x11 ? 1 : 2;
        p->state = 1;
        player_choose_idle_clip(p);
        return;
    case 0x13:
        p->ladder_timer = (float)cmd->count;
        player_start_clip_unless_playing(p, 0xde, 0x11);
        p->state = 0x1b;
        return;
    case 0x14:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case 0x1a:
        actor_start_clip(actor, 0x13, 1);
        p->state = 0x1a;
        return;
    case 0x1b:
        clip = 0xc2; mode = 2;
        break;
    case 0x1c:
        clip = 0xc2; mode = 6;
        break;
    case 0x1f:
    case 0x22:
    case 0x27:
    case 0x28:
        clip = player_posed_state_clip(cmd->state);
        next = actor->anim->clip;
        if (next != clip) {
            actor_start_clip(actor, clip, 0x802);
            p->state = 0;
            return;
        }
        if (actor_clip_done(actor))
            actor_start_clip(actor, next, 0x42);
        p->state = 0;
        return;
    case 0x25:
        actor_start_clip(actor, 0xb1, 2);
        p->state = 0x1a;
        return;
    case 0x26:
        if (!player_cycle_weapon(p, 0, cmd->weapon_type))
            return;
        actor->anim->state = 0x16;
        p->upper_request = 1;
        p->state = 0x12;
        player_start_clip_unless_playing(p, 0x38, 1);
        return;
    case 0x29:
        actor_start_clip(actor, 0xee, 1);
        p->state = 0x1a;
        return;
    case 0x2a:
        actor_start_clip(actor, 0xef, 1);
        p->state = 0x1a;
        return;
    case 0x2b:
        clip = 0xf0; mode = 2;
        break;
    case 0x2c:
        actor_start_clip(actor, 0xf2, 0x11);
        p->state = 0x1a;
        return;
    case 0x2d:
        anim = actor->anim;
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(actor, anim->upper_clip, 0x100);
        clip = 0xf1; mode = 2;
        break;
    default:
        return;
    }
    actor_start_clip(actor, clip, mode);
    p->state = 0x10;
}
