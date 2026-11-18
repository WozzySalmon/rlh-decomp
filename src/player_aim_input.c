/* player_aim_input 0x13e2a8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since r1003's
 * two-word gap: pin the turn call's first argument to $4 before the state store, anchor the state constant below
 * the dodge-timer store with an empty asm reading it, and hold the state store behind that argument with a second
 * empty asm).
 * The player's aiming state each update: keeps or drops the lock target, moves toward
 * it or turns freely, and on the fire buttons asks the weapon what it can do and starts the fire mode of the
 * upper-body machine. */
#include "player.h"
#include "npc.h"
#include "screen.h"

OWN(0x40f71c, int player_fire_held);
OWN(0x40f720, int player_fire_held2);
OWN(0x40f730, int player_aim_flag_730);
OWN(0x40f744, int player_alt_fire);
OWN(0x40f7b8, int player_fine_move_enabled);
OWN(0x40f7bc, float lock_grace);
OWN(0x40f7c0, Actor *lock_last_target);
OWN(0x40f7c4, float lock_clear_clock);

void player_aim_input(Player *p, int flags)
{
    AnimState *anim;
    Actor *keep, *target, *last;
    char *data = ACTOR_DATA(&p->actor);
    int mode;
    register int alt asm("$2");   /* nudge: the original compares the alternate-fire flag from $2 */
    float speed;
    float now;
    int msg[2];

    if ((unsigned int)(p->state - 0xf) < 2) {
        int st;

        p->state_return = 3;
        st = p->actor.anim->state;
        if (st == UPPER_FIRE || st == UPPER_DRAW || st == UPPER_RELOAD_PENDING || st == UPPER_RELOAD)
            return;
        p->actor.anim->state = UPPER_AIM;
        return;
    }
    mode = 6;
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
    /* the fifth argument is the player's sight value (NpcStats.field_20) */
    p->target = ((Actor *(*)(Player *, Actor *, int, int, float))player_find_lock_target)(p, p->target, mode, flags & 1, ((NpcStats *)p->stats)->field_20);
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
    if (target != 0) {
        target->flags2 |= 0x80;
        if (last == 0 || target == last) {
            lock_last_target = target;
        } else if (flags & 0x40) {
            if (flags & 0x10000000)
                lock_last_target = target;
            else
                flags &= ~0x40u;
        } else if (flags & 0x20000) {
            if (flags & 0x20000000)
                lock_last_target = target;
            else
                flags &= ~0x20000;
        } else {
            lock_last_target = target;
        }
        if (p->state != PLAYER_LADDER_STATE && p->state != 0x1c) {
            player_lockon_move(p, flags);
        } else {
            p->actor.speed = 0;
            player_dodge_timer = 0;
            speed = p->actor.speed;
            player_aim_flag_730 = 0;
            lockon_move_vector[2] = speed;
            lockon_move_vector[1] = speed;
            lockon_move_vector[0] = speed;
            player_aim_flag_774 = 0;
        }
    } else {
        int idle;
        register Player *self asm("$4");  /* nudge: build the turn call's first argument before the state store */
        player_dodge_timer = 0;
        /* barrier: keep the state constant below the dodge-timer store */
        asm volatile("" : : "m"(player_dodge_timer));
        idle = PLAYER_IDLE;
        p->actor.speed = 0;
        self = p;
        /* barrier: hold the state store until the turn call's first argument is built */
        asm volatile("" : "=m"(p->state) : "0"(p->state));
        p->state = idle;
        player_aim_flag_730 = 0;
        player_aim_flag_774 = 0;
        if (actor_turn(self, flags)) {
            p->state = 0x2a;
        } else if (player_fine_move_enabled) {
            player_fine_move(p, flags);
        }
    }
    if (flags & 0x20040) {
        int fire = 1;   /* the fire request; the weapon answers with it when it can fire */

        anim = p->actor.anim;
        player_alt_fire = (flags >> 17) & 1;
        player_fire_held = fire;
        if (anim->state == UPPER_AIM) {
            anim->state = UPPER_FIRE;
            msg[0] = fire;
            msg[1] = 2;
            actor_send_message(DATA_OWNER(Player, data)->weapon, &p->actor, 0x7c, (int)&msg[0], 0);
            actor_send_message(DATA_OWNER(Player, data)->weapon, &p->actor, 0x7c, (int)&msg[1], 0);
            alt = player_alt_fire;
            if (alt == 0 ? msg[0] == fire : msg[1] == fire)
                p->actor.anim->rate = 1.5f;
            p->actor.anim->fire_mode = 3;
        }
    } else {
        player_fire_held2 = 0;
        player_fire_held = 0;
    }
    if (p->actor.anim->state != UPPER_FIRE && p->actor.anim->state != UPPER_DRAW
        && p->actor.anim->state != UPPER_RELOAD_PENDING && p->actor.anim->state != UPPER_RELOAD
        && player_dodge_timer == 0)
        p->actor.anim->state = UPPER_AIM;
}
