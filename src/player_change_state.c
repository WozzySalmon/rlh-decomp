/* player_change_state 0x139250: byte for byte the original's (match_check.py: MATCH, 2026-11-15, the posed arm's
 * mismatch path goto's to one p->state = 0 shared with its other path: reorg copies the store into that jump's
 * delay slot and threads it to the epilogue, where two separate identical stores get merged and the branch at
 * +0x2d8 lands on the wrong one).
 * Runs a state command on the player (the script
 * and cutscene controller's way in). command->state picks the case, from a jump
 * table of 45: the ladder states (3 to 10) turn gravity off and play the ladder
 * clips, 0xb the death, 0xe names an actor to keep a distance to, 0xf and 0x26
 * draw or put away a weapon, 0x11 and 0x12 reset to the idle, 0x13 waits, 0x14
 * messages the characters around, the posed states (0x1f, 0x22, 0x27, 0x28) play
 * the posed clip, the rest play a one-off clip. Unlisted states do nothing. */
#include "player.h"
#include "actor_update.h"
#include "npc.h"
#include "creature.h"

/* The player's own words (+0x168 on) are read through a base pointer: the original keeps p + 0x168 in s2 and
 * reads armed (+0xa0), ladder_timer (+0x80), follow_actor (+0x70), step_radius (+0x68), weapon (+0x74) and
 * upper_request (+0xa4) off it (verified: addiu s2,s0,360, then 128(s2), 160(s2), 112(s2), 104(s2), 116(s2),
 * 164(s2)). */
#define PF(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))

void player_change_state(Player *p, PlayerCommand *cmd)
{
    Actor *actor = &p->actor;
    char *base = ACTOR_DATA(actor);
    AnimState *anim;
    int clip, next;
    Actor *found;
    /* nudge: the original keeps the command's state in a1 through the jump table, for the 0x11/0x12 test */
    register int state asm("$5");

    state = cmd->state;

    switch (state) {
    case 0xb:
        p->health = 0;
        actor_start_clip(actor, 0xf8, 0x812);
        actor->flags |= 0x1000000;
        p->state = 0x38;
        body_use_joint_sphere(actor);
        p->state_return = 0x15;
        return;
    case 0x11:
    case 0x12:
        PF(armed) = 0;
        if (state == 0x11)
            actor->anim->state = 1;
        else
            actor->anim->state = 2;
        p->state = 1;
        player_choose_idle_clip(p);
        return;
    case 0x13: {
        /* nudge: the original's ask is in $2, which merges its store with the shared one at the end */
        register int st asm("$2");

        PF(ladder_timer) = (float)cmd->count;
        player_start_clip_unless_playing(p, 0xde, 0x11);
        st = 0x1b;
        p->state = st;
        return;
    }
    case 1:
        if (!actor_is_weapon(PF(weapon)))
            return;
        PF(armed) = 1;
        actor_start_clip(actor, player_pose_clip(p), 1);
        actor->anim->state = 3;
        p->state = 3;
        return;
    case 0x10:
        player_start_weapon_draw_or_stow(p, 0x12, 0);
        return;
    case 0xf:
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
    case 0x26:
        if (!player_cycle_weapon(p, 0, cmd->weapon_type))
            return;
        actor->anim->state = 0x16;
        PF(upper_request) = 1;
        p->state = 0x12;
        player_start_clip_unless_playing(p, 0x38, 1);
        return;
    case 0x1b:
        actor_start_clip(actor, 0xc2, 2);
        p->state = 0x10;
        return;
    case 0x1c:
        actor_start_clip(actor, 0xc2, 6);
        p->state = 0x10;
        return;
    case 0x1f:
    case 0x22:
    case 0x27:
    case 0x28:
        clip = player_posed_state_clip(cmd->state);
        next = actor->anim->clip;
        if (next != clip) {
            actor_start_clip(actor, clip, 0x802);
            goto posed_done;
        }
        if (actor_clip_done(actor))
            actor_start_clip(actor, next, 0x42);
    posed_done:
        /* One store for both paths: the mismatch path's jump gets a copy of
         * it in its delay slot and is threaded to the epilogue, the way the
         * original's two identical `sw zero,624(s0)` blocks come out (verified:
         * two separate stores make reorg merge them and the branch at +0x2d8
         * lands on the wrong one). */
        p->state = 0;
        return;
    case 0xe:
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
    case 7:
        PF(ladder_timer) = 0.0f;
        actor_disable_gravity(actor);
        actor_start_clip(actor, 0xd0, 0x1002);
        p->state = 0x10;
        return;
    case 8:
        actor_disable_gravity(actor);
        actor_start_clip(actor, 0xce, 6);
        p->state = 0x10;
        return;
    case 9:
        actor_disable_gravity(actor);
        actor_start_clip(actor, 0xcf, 6);
        p->state = 0x10;
        return;
    case 5:
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        actor_start_clip(actor, 0xce, 0x12);
        p->state = 0x10;
        return;
    case 6:
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        actor_start_clip(actor, 0xcf, 0x12);
        p->state = 0x10;
        return;
    case 4:
        PF(ladder_timer) = 0.0f;
        actor_disable_gravity(actor);
        actor->anim->playing = 1;
        actor_start_clip(actor, 0xd0, 0x56);
        p->state = 0x10;
        return;
    case 3:
        actor_disable_gravity(actor);
        PF(ladder_timer) = (float)cmd->count;
        actor_start_clip(actor, 0xd0, 0x1006);
        p->state = 0x10;
        return;
    case 10:
        actor_disable_gravity(actor);
        PF(ladder_timer) = (float)cmd->count;
        actor_start_clip(actor, 0xd0, 0x42);
        p->state = 0x10;
        return;
    case 0x14:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case 0x1a:
        actor_start_clip(actor, 0x13, 1);
        p->state = 0x1a;
        return;
    case 0xd:
        actor_start_clip(actor, 0x22, 2);
        p->state = 0x10;
        return;
    case 0x25:
        actor_start_clip(actor, 0xb1, 2);
        p->state = 0x1a;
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
        actor_start_clip(actor, 0xf0, 2);
        p->state = 0x10;
        return;
    case 0x2c:
        actor_start_clip(actor, 0xf2, 0x11);
        p->state = 0x1a;
        return;
    case 0x2d:
        anim = actor->anim;
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(actor, anim->upper_clip, 0x100);
        actor_start_clip(actor, 0xf1, 2);
        p->state = 0x10;
        return;
    default:
        return;
    }
}
