/* player_upper_update 0x139848: the upper-body machine, run each update by
 * the player state machine (anim +0x64): 1 hold, 2 restart the upper clip,
 * 3 aim, 0xb fire, 0x16 draw / holster, 0x18 pending reload, 0x19 reload
 * (the port's player-rules.md; verified here). */
#include "player.h"

void player_upper_update(Player *p)
{
    /* The original's frame is 0x50 bytes. player_try_fire (or what it calls)
     * reads stack it never wrote (verified: with a 0x30 frame 11 replays
     * differ in the weapon's data from the first update; with 0x50 all are
     * SAME), so this one keeps the frame size. */
    volatile int frame_pad[8];
    AnimState *anim = p->actor.anim;
    frame_pad[0] = 0;

    if (anim->state != UPPER_FIRE) {
        if (actor_is_weapon(p->weapon))
            p->weapon->field_238 = 0;
        anim = p->actor.anim;
    }
    if (anim->state != UPPER_DRAW)
        p->upper_request = 0;

    switch (anim->state) {
    case UPPER_HOLD:
        if (p->state != PLAYER_UPPER_ONCE)
            player_weapon_hold(p);
        return;
    case UPPER_RESTART:
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(&p->actor, anim->upper_clip, 0x100);
        return;
    case UPPER_AIM:
        player_start_aim_clip(p);
        if (p->weapon)
            actor_send_message(&p->weapon->actor, &p->actor, 0x57, (int)p->target, 0);
        return;
    case UPPER_FIRE:
        if (player_try_fire(p, player_alt_fire)) {
            p->actor.anim->rate = 1.0f;
            if (p->actor.anim->state == UPPER_RELOAD_PENDING) {
                player_reload_pending(p);
                return;
            }
            actor_start_clip(&p->actor, weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE].aim_clip, 0x41);
            player_start_aim_clip(p);
        }
        return;
    case UPPER_DRAW:
        if (actor_is_weapon(p->weapon)) {
            WeaponRow *row = &weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE];

            if (p->actor.anim->upper_clip != row->draw_clip) {
                if (p->upper_request == 2)
                    actor_start_clip(&p->actor, row->draw_clip, 6);
                else
                    actor_start_clip(&p->actor, row->draw_clip, 2);
            }
            if (p->upper_request == 2) {
                if (actor_upper_clip_frame(&p->actor) == row->hide_frame)
                    p->weapon->actor.flags |= WEAPON_FLAG_HIDDEN;
            } else {
                if (actor_upper_clip_frame(&p->actor) == row->attach_frame) {
                    attach_to_joint(&p->actor, &p->weapon->actor, 0x433);
                    p->weapon->actor.flags &= ~WEAPON_FLAG_HIDDEN;
                }
            }
        }
        if (actor_upper_done(&p->actor)) {
            if (p->upper_request == 2) {
                p->upper_request = 3;
                p->state = p->state_return;
                if (p->state_return == PLAYER_UPPER_ONCE) {
                    p->upper_request = 0;
                    p->weapon = 0;
                }
            } else if (p->upper_request == 1) {
                if (p->state == PLAYER_UPPER_ONCE)
                    player_end_state(p, PLAYER_IDLE);
                p->upper_request = 0;
            } else {
                p->upper_request = 0;
            }
            p->actor.anim->upper_playing = 1;
            if (p->state != 3) {
                p->actor.anim->state = UPPER_HOLD;
                player_weapon_hold(p);
                return;
            }
            p->actor.anim->state = UPPER_AIM;
            player_start_aim_clip(p);
        }
        return;
    case UPPER_RELOAD_PENDING:
        if (player_reload_pending(p)) {
            actor_start_clip(&p->actor, weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE].aim_clip, 0x41);
            player_start_aim_clip(p);
        }
        return;
    case UPPER_RELOAD:
        player_reload(p);
        return;
    default:
        return;
    }
}
