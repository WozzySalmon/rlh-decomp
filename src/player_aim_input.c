/* player_aim_input 0x13e2a8: the player's aiming state each update: keeps or drops the lock target, moves toward
 * it or turns freely, and on the fire buttons asks the weapon what it can do and starts the fire mode of the
 * upper-body machine. */
#include "player.h"
#include "screen.h"

void player_aim_input(Player *p, int flags)
{
    AnimState *anim;
    Actor *keep, *target, *last;
    int mode = 6;
    float now;
    int msg[2];

    if ((unsigned int)(p->state - PLAYER_TURN_TO_ACTOR) < 2) {
        int st;

        p->state_return = PLAYER_WEAPON_POSE;
        st = p->actor.anim->state;
        if (st == UPPER_FIRE || st == UPPER_DRAW || st == UPPER_RELOAD_PENDING || st == UPPER_RELOAD)
            return;
        p->actor.anim->state = UPPER_AIM;
        return;
    }
    now = (float)update_counter * FRAME_TIME;
    if (flags & 0x800) {
        mode = 7;
        if (now - lock_clear_clock > 2.0f)
            p->target = 0;
        lock_clear_clock = now;
    }
    keep = p->target;
    if (keep == 0) {
        lock_grace = 0.0f;
    } else {
        if (keep->class_flags != 4)
            keep = 0;
        if (keep == 0)
            lock_grace = 0.0f;
    }
    p->target = player_find_lock_target(p, p->target, mode, flags & 1);
    if (p->target == 0 && keep != 0) {
        if (lock_grace < 0.5f) {
            p->target = keep;
            lock_grace = lock_grace + FRAME_TIME;
        } else {
            lock_grace = 0.0f;
        }
    }
    last = lock_last_target;
    target = p->target;
    if (target == 0) {
        player_dodge_timer = 0;
        p->actor.speed = 0;
        p->state = PLAYER_IDLE;
        player_aim_flag_730 = 0;
        player_aim_flag_774 = 0;
        if (actor_turn(p, flags)) {
            p->state = PLAYER_WALK;
        } else if (player_fine_move_enabled) {
            player_fine_move(p, flags);
        }
    } else {
        target->flags2 |= 0x80;
        if (last == 0 || target == last) {
            lock_last_target = target;
        } else if (flags & 0x40) {
            if (flags & 0x10000000)
                lock_last_target = target;
            else
                flags &= ~0x40;
        } else if (flags & 0x20000) {
            if (flags & 0x20000000)
                lock_last_target = target;
            else
                flags &= ~0x20000;
        } else {
            lock_last_target = target;
        }
        if (p->state == PLAYER_LADDER_STATE || p->state == PLAYER_STUNNED) {
            p->actor.speed = 0;
            player_dodge_timer = 0;
            lockon_move_vector[0] = p->actor.speed;
            player_aim_flag_730 = 0;
            lockon_move_vector[1] = lockon_move_vector[0];
            lockon_move_vector[2] = lockon_move_vector[0];
            player_aim_flag_774 = 0;
        } else {
            player_lockon_move(p, flags);
        }
    }
    anim = p->actor.anim;
    if (flags & 0x20040) {
        player_alt_fire = (flags >> 17) & 1;
        player_fire_held = 1;
        if (anim->state == UPPER_AIM) {
            int answer;

            anim->state = UPPER_FIRE;
            msg[0] = 1;
            msg[1] = 2;
            actor_send_message(&p->weapon->actor, &p->actor, 0x7c, (int)&msg[0], 0);
            actor_send_message(&p->weapon->actor, &p->actor, 0x7c, (int)&msg[1], 0);
            answer = player_alt_fire ? msg[1] : msg[0];
            anim = p->actor.anim;
            if (answer == 1)
                anim->rate = 1.5f;
            anim->fire_mode = 3;
        }
    } else {
        player_fire_held2 = 0;
        player_fire_held = 0;
    }
    if (anim->state != UPPER_FIRE && anim->state != UPPER_DRAW && anim->state != UPPER_RELOAD_PENDING
        && anim->state != UPPER_RELOAD && player_dodge_timer == 0)
        anim->state = UPPER_AIM;
}
