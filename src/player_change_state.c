/* player_change_state 0x139250: UNCHECKED (match_check.py: NO MATCH, 302 words differ, ours 375 words, original
 * 374; the typing case sets its new state (27) in v1 and stores it at once, where the original sets it in v0 for a
 * store shared with the later cases; that one extra word shifts the rest (3 words differ when aligned; four plain
 * forms of the case compile the same); 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: the posed arm's two paths end in one p->state = 0 store, which
 * reorg copies into the mismatch branch's delay slot; written as two stores, the branch at +0x2d8 targets the
 * other one, 1 word different.
 * Runs a state command on the player (the script and cutscene controller's way in). command->state picks the case,
 * from a jump table of 45 (the PLAYER_CMD_* values in player.h): the ladder commands (3 to 0xa) turn gravity off
 * and play the ladder clips, PLAYER_CMD_DIE the death, PLAYER_CMD_FOLLOW_ACTOR names an actor to keep a distance
 * to, PLAYER_CMD_WEAPON_AWAY and PLAYER_CMD_WEAPON_DRAW draw or put away a weapon, the two idle commands clear
 * the armed flag and set the upper body, PLAYER_CMD_TYPING plays the typing clip and waits, 0x14 sends message 5
 * to the actors within 2.5 (role open), the posed commands play the posed clip, the rest play a one-off clip.
 * Unlisted states do nothing; 4 and 8 are open. */
#include "player.h"
#include "actor_update.h"
#include "npc.h"
#include "creature.h"

/* The player's own words (+0x168 on) are read through a base pointer: the original keeps p + 0x168 in s2 and
 * reads armed (+0xa0), ladder_timer (+0x80), follow_actor (+0x70), step_radius (+0x68), weapon (+0x74) and
 * upper_request (+0xa4) off it (verified: addiu s2,s0,360, then 128(s2), 160(s2), 112(s2), 104(s2), 116(s2),
 * 164(s2)). */
#define PF(field) (DATA_OWNER(Player, base)->field)

void player_change_state(Player *p, PlayerCommand *cmd)
{
    Actor *actor = &p->actor;
    char *base = ACTOR_DATA(actor);
    AnimState *anim;
    int clip, next;
    Actor *found;
    int state;

    state = cmd->state;

    switch (state) {
    case PLAYER_CMD_DIE:
        p->health = 0;
        actor_start_clip(actor, PLAYER_HIT_CLIP_FIRST, 0x812);
        actor->flags |= 0x1000000;
        p->state = PLAYER_HIT_REACTION;
        body_use_joint_sphere(actor);
        p->state_return = PLAYER_DEAD;
        return;
    case PLAYER_CMD_IDLE_HOLD:
    case PLAYER_CMD_IDLE_RESTART:
        PF(armed) = 0;
        if (state == PLAYER_CMD_IDLE_HOLD)
            actor->anim->state = UPPER_HOLD;
        else
            actor->anim->state = UPPER_RESTART;
        p->state = PLAYER_IDLE;
        player_choose_idle_clip(p);
        return;
    case PLAYER_CMD_TYPING: {
        /* The new state is asked for in $2: the original keeps it for the shared store at the end of the function
         * (verified: without the pin the function comes out 1 word longer). */
        int st;

        PF(ladder_timer) = (float)cmd->count;
        player_start_clip_unless_playing(p, PLAYER_TYPING_CLIP, 0x11);
        st = PLAYER_TYPING_WAIT;
        p->state = st;
        return;
    }
    case PLAYER_CMD_WEAPON_POSE:
        if (!actor_is_weapon(PF(weapon)))
            return;
        PF(armed) = 1;
        actor_start_clip(actor, player_pose_clip(p), 1);
        actor->anim->state = UPPER_AIM;
        p->state = PLAYER_WEAPON_POSE;
        return;
    case PLAYER_CMD_HOLSTER:
        player_start_weapon_draw_or_stow(p, PLAYER_UPPER_ONCE, 0);
        return;
    case PLAYER_CMD_SET_WEAPON:
        if (cmd->weapon_type == 0) {
            Weapon *w;

            if (!actor_is_weapon(PF(weapon)))
                return;
            w = PF(weapon);
            PF(weapon) = 0;
            w->actor.flags |= 8;
            player_start_clip_unless_playing(p, 1, 1);
            return;
        }
        if (!player_cycle_weapon(p, 0, cmd->weapon_type))
            return;
        attach_to_joint(actor, &PF(weapon)->actor, 0x433);
        PF(weapon)->actor.flags &= 0xfffffff7;
        player_start_clip_unless_playing(p, 0x38, 1);
        return;
    case PLAYER_CMD_WEAPON_DRAW:
        if (!player_cycle_weapon(p, 0, cmd->weapon_type))
            return;
        actor->anim->state = UPPER_DRAW;
        PF(upper_request) = 1;
        p->state = PLAYER_UPPER_ONCE;
        player_start_clip_unless_playing(p, 0x38, 1);
        return;
    case PLAYER_CMD_LOOK_BACK:
        actor_start_clip(actor, PLAYER_LOOK_BACK_CLIP, 2);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LOOK_BACK_REVERSE:
        actor_start_clip(actor, PLAYER_LOOK_BACK_CLIP, 6);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_POSE_OPEN_WHEEL:
    case PLAYER_CMD_POSE_PUSH:
    case PLAYER_CMD_POSE_OPEN:
    case PLAYER_CMD_POSE_OPEN_CABINET:
        clip = player_posed_state_clip(cmd->state);
        next = actor->anim->clip;
        if (next != clip) {
            actor_start_clip(actor, clip, 0x802);
        } else if (actor_clip_done(actor)) {
            actor_start_clip(actor, next, 0x42);
        }
        /* One store for both paths: reorg copies it into the mismatch branch's delay slot and threads the jump to
         * the epilogue (verified: with two stores the branch at +0x2d8 targets that copy instead). */
        p->state = PLAYER_NONE;
        return;
    case PLAYER_CMD_FOLLOW_ACTOR:
        if (cmd->actor_index == -1 || !(0.0f < cmd->radius)) {
            PF(follow_actor) = 0;
            return;
        }
        found = actor_by_decl_index(cmd->actor_index);
        PF(follow_actor) = found;
        if (found && ACTOR_HEALTH(found) > 0) {
            PF(step_radius) = cmd->radius;
            return;
        }
        PF(follow_actor) = 0;
        return;
    case PLAYER_CMD_LADDER_MOUNT:
        PF(ladder_timer) = 0.0f;
        actor_disable_gravity(actor);
        actor_start_clip(actor, PLAYER_LADDER_CLIP, 0x1002);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LADDER_LEFT_UNMOUNT:
        actor_disable_gravity(actor);
        actor_start_clip(actor, PLAYER_LADDER_LEFT_CLIP, 6);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LADDER_RIGHT_UNMOUNT:
        actor_disable_gravity(actor);
        actor_start_clip(actor, PLAYER_LADDER_RIGHT_CLIP, 6);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LADDER_LEFT_MOUNT:
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        actor_start_clip(actor, PLAYER_LADDER_LEFT_CLIP, 0x12);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LADDER_RIGHT_MOUNT:
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        actor_start_clip(actor, PLAYER_LADDER_RIGHT_CLIP, 0x12);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case 4:
        PF(ladder_timer) = 0.0f;
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        actor_start_clip(actor, PLAYER_LADDER_CLIP, 0x56);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LADDER_DOWN:
        actor_disable_gravity(actor);
        PF(ladder_timer) = (float)cmd->count;
        actor_start_clip(actor, PLAYER_LADDER_CLIP, 0x1006);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_LADDER_UP:
        actor_disable_gravity(actor);
        PF(ladder_timer) = (float)cmd->count;
        actor_start_clip(actor, PLAYER_LADDER_CLIP, 0x42);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case 0x14:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case PLAYER_CMD_LAY_DOWN:
        actor_start_clip(actor, 0x13, 1);
        p->state = PLAYER_HELD_POSE;
        return;
    case PLAYER_CMD_GET_UP:
        actor_start_clip(actor, 0x22, 2);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_TRANS_TO_WALL:
        actor_start_clip(actor, 0xb1, 2);
        p->state = PLAYER_HELD_POSE;
        return;
    case PLAYER_CMD_DUCK_TO_WALL:
        actor_start_clip(actor, 0xee, 1);
        p->state = PLAYER_HELD_POSE;
        return;
    case PLAYER_CMD_NICK_TYPING:
        actor_start_clip(actor, 0xef, 1);
        p->state = PLAYER_HELD_POSE;
        return;
    case PLAYER_CMD_HAND_ON_JESSIE:
        actor_start_clip(actor, 0xf0, 2);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    case PLAYER_CMD_FALL_BRIDGE_DEATH:
        actor_start_clip(actor, 0xf2, 0x11);
        p->state = PLAYER_HELD_POSE;
        return;
    case PLAYER_CMD_FIX_BRIDGE:
        anim = actor->anim;
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(actor, anim->upper_clip, 0x100);
        actor_start_clip(actor, 0xf1, 2);
        p->state = PLAYER_ONESHOT_CLIP;
        return;
    default:
        return;
    }
}
