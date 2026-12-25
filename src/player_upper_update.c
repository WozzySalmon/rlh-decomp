/* player_upper_update 0x139848: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * player's data block at +0x168 is built once (ACTOR_DATA) for the weapon, the upper request and the weapon type,
 * the switch's case 0 is written out (the original's table covers 0..25) with its arms in the original's order,
 * the not-firing test's state read is a volatile view (which keeps the original's annulled request clear) and the
 * pending reload clears the request before the weapon).
 * The upper-body machine, run each update by
 * the player state machine (anim +0x64): UPPER_HOLD, UPPER_RESTART, UPPER_AIM, UPPER_FIRE,
 * UPPER_DRAW, UPPER_RELOAD_PENDING, UPPER_RELOAD (the port's player-rules.md; verified here).
 * The held weapon, the upper request and the weapon type are read off the
 * player's own data block at +0x168 (the original builds that base once:
 * addiu s1,p,360, then lw 116(s1), 164(s1), 108(s1)); his state, state
 * return and aim target off the player itself (624, 628, 636(s0)). The
 * switch covers 0..25 (the original's table at 0x3f6620 has an entry for 0,
 * whose body is the same return as default), so case 0 is spelled out, and
 * its arms are in the original's order: hold, restart, fire, aim, pending
 * reload, reload, draw (GCC 2.9 lays switch bodies out in source order). The
 * upper-body state of the "not firing" test is read through a volatile view:
 * without it GCC 2.9 threads that branch past the state reload below and
 * fills its delay slot with the switch's sltiu, where the original annuls
 * the request clear. The pending reload's request clear is stored before the
 * weapon clear (the original's order; the other way round GCC makes it share
 * the end of the else-if chain). */
#include "player.h"

OWN(0x40f744, int player_alt_fire);

void player_upper_update(Player *p)
{
    char *data = ACTOR_DATA(p);
    AnimState *anim = p->actor.anim;

    if (anim->state != UPPER_FIRE) {
        if (actor_is_weapon(*(Weapon **)(data + 0x74)))
            (*(Weapon **)(data + 0x74))->burst_shots = 0;
    }
    anim = p->actor.anim;
    if (*(volatile int *)&anim->state != UPPER_DRAW)
        *(int *)(data + 0xa4) = 0;

    switch (anim->state) {
    case 0:
        return;
    case UPPER_HOLD:
        if (p->state != PLAYER_UPPER_ONCE)
            player_weapon_hold(p);
        return;
    case UPPER_RESTART:
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(&p->actor, anim->upper_clip, 0x100);
        return;
    case UPPER_FIRE:
        if (player_try_fire(p, player_alt_fire)) {
            p->actor.anim->rate = 1.0f;
            if (p->actor.anim->state == UPPER_RELOAD_PENDING) {
                player_reload_pending(p);
                return;
            }
            actor_start_clip(&p->actor,
                weapon_rows[*(int *)(data + 0x6c) - WEAPON_FIRST_TYPE].aim_clip, 0x41);
            player_start_aim_clip(p);
        }
        return;
    case UPPER_AIM:
        player_start_aim_clip(p);
        if (*(Weapon **)(data + 0x74))
            actor_send_message(&(*(Weapon **)(data + 0x74))->actor, &p->actor, 0x57,
                               (int)p->target, 0);
        return;
    case UPPER_RELOAD_PENDING:
        if (player_reload_pending(p)) {
            actor_start_clip(&p->actor,
                weapon_rows[*(int *)(data + 0x6c) - WEAPON_FIRST_TYPE].aim_clip, 0x41);
            player_start_aim_clip(p);
        }
        return;
    case UPPER_RELOAD:
        player_reload(p);
        return;
    case UPPER_DRAW:
        if (actor_is_weapon(*(Weapon **)(data + 0x74))) {
            int row = *(int *)(data + 0x6c) - WEAPON_FIRST_TYPE;

            if (p->actor.anim->upper_clip != weapon_rows[row].draw_clip) {
                if (*(int *)(data + 0xa4) == 2)
                    actor_start_clip(&p->actor, weapon_rows[row].draw_clip, 6);
                else
                    actor_start_clip(&p->actor, weapon_rows[row].draw_clip, 2);
            }
            if (*(int *)(data + 0xa4) == 2) {
                if (actor_upper_clip_frame(&p->actor) == weapon_rows[row].hide_frame)
                    (*(Weapon **)(data + 0x74))->actor.flags |= WEAPON_FLAG_HIDDEN;
            } else {
                if (actor_upper_clip_frame(&p->actor) == weapon_rows[row].attach_frame) {
                    attach_to_joint(&p->actor, &(*(Weapon **)(data + 0x74))->actor, 0x433);
                    (*(Weapon **)(data + 0x74))->actor.flags &= ~WEAPON_FLAG_HIDDEN;
                }
            }
        }
        if (actor_upper_done(&p->actor)) {
            if (*(int *)(data + 0xa4) == 2) {
                int ret = p->state_return;

                *(int *)(data + 0xa4) = 3;
                p->state = ret;
                if (ret == PLAYER_UPPER_ONCE) {
                    *(Weapon **)(data + 0x74) = 0;
                    *(int *)(data + 0xa4) = 0;
                }
            } else if (*(int *)(data + 0xa4) == 1) {
                if (p->state == PLAYER_UPPER_ONCE)
                    player_end_state(p, PLAYER_IDLE);
                *(int *)(data + 0xa4) = 0;
            } else {
                *(int *)(data + 0xa4) = 0;
            }
            p->actor.anim->upper_playing = 1;
            if (p->state == PLAYER_WEAPON_POSE) {
                p->actor.anim->state = UPPER_AIM;
                player_start_aim_clip(p);
            } else {
                p->actor.anim->state = UPPER_HOLD;
                player_weapon_hold(p);
            }
        }
        return;
    default:
        return;
    }
}
