/* player_aim_and_fire 0x13e650: the player's whole input handler (message 0x73 with the input bits): the screen
 * buttons, the health item, the reload button, the chase run, then by state the dodge / stun / fire / aim paths,
 * the use buttons and the weapon switch (verified from the disassembly; the port's player-rules.md). */
#include "player.h"
#include "actor_kind.h"
#include "screen.h"
#include "screenfx.h"
#include "chase.h"
#include "actor_update.h"
#include "scene_mgr.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f730, int player_aim_flag_730);
OWN(0x40f750, int player_down_flag);
OWN(0x40f7b8, int player_fine_move_enabled);
OWN(0x40f7c8, int player_arm_toggle);


void player_aim_and_fire(Player *p, int flags)
{
    Actor *actor = &p->actor;
    AnimState *anim;
    int state, armed, want;
    Actor *item;

    if (camera_free_look_state)
        return;
    if (!fade_idle())
        return;
    if ((flags & 0x8000) && !(actor->flags & 0x200000) && fade_idle()) {
        screen_flag_aim_fired();
        return;
    }
    if ((flags & 0x400000) && !(actor->flags & 0x200000)) {
        item = inventory_pick_health();
        if (!item)
            return;
        actor_send_message(item, 0, MSG_USE, 0, 0);
        return;
    }
    state = p->state;
    if ((flags & 0x800000)
        && state != PLAYER_DODGE && !(actor->flags & 0x200000)
        && actor->anim->state != UPPER_AIM && actor->anim->state != UPPER_FIRE) {
        Weapon *w = ((Player *)controlled_actor)->weapon;

        if (!w)
            return;
        if (!actor_is_weapon(w))
            return;
        if (w->mode_flags & 0x4000)
            return;
        if (w->field_224 > 0)
            return;
        if (actor->anim->fire_mode == 0x18)
            return;
        if (!(w->ammo < w->capacity))
            return;
        if (!(ammo_reserve[w->kind - WEAPON_FIRST_TYPE] > 0) && w->kind != 0x120 && w->kind != 0x121)
            return;
        actor->anim->state = UPPER_RELOAD;
        return;
    }
    state = p->state;
    if (state == PLAYER_DEAD)
        return;
    if (stick_frame_side) {
        if (player_chase_run(actor)) {
            state = p->state;
            if (state == PLAYER_ONESHOT_CLIP)
                return;
            if (actor->flags & 0x400000)
                return;
            if (state == PLAYER_SCRIPTED)
                return;
            if (state == PLAYER_SCRIPT_ACTIONS)
                return;
            if (p->health <= 0)
                return;
            p->state = PLAYER_RUN_FORWARD;
            return;
        }
        state = p->state;
    }
    if (state == PLAYER_DODGE) {
        player_dodge_step(p);
        return;
    }
    if (state == PLAYER_STUNNED) {
        player_scope_camera_end();
        if (player_down_flag != 1)
            return;
        if (!(flags & 0x10000000))
            return;
        player_stun_timer = player_stun_timer - 0.13333334f;
        return;
    }
    if (state == PLAYER_ONESHOT_CLIP || state == PLAYER_UPPER_ONCE || state == PLAYER_HIT_REACTION
        || state == PLAYER_DROP_ITEM)
        return;
    if (actor->flags & 0x400000)
        return;
    if (state == PLAYER_QUICK_TURN || state == PLAYER_SCRIPTED)
        return;
    if (actor->flags & 0x200000)
        return;
    anim = actor->anim;
    armed = p->armed;
    anim->rate = 1.0f;
    if (player_arm_toggle) {
        if (flags & 1)
            p->armed = (armed == 0);
        want = p->armed;
    } else if (pad_buttons & 8) {
        p->armed = 1;
        want = 1;
    } else {
        p->armed = 0;
        want = 0;
    }
    if (want) {
        int hold = (anim->clip == 0x6c);

        if (!(p->health > 0))
            hold = 1;
        if (p->upper_request)
            hold = 1;
        if (!p->weapon) {
            flags |= 0x80;
            hold = 1;
        }
        if (!actor_is_weapon(p->weapon))
            hold = 1;
        if (hold) {
            p->armed = 0;
            p->target = 0;
            flags &= ~0x40;
        }
        if (p->armed) {
            player_fire_flags = flags & 0x20040;
            if (player_fire(p, flags))
                return;
            player_scope_camera_end();
            if (flags & 0x40000000) {
                anim = actor->anim;
                if ((unsigned int)(anim->clip - PLAYER_KICK_CLIP) >= 2) {
                    int old;

                    if (anim->upper_playing && !(anim->upper_mode & 0x100))
                        actor_start_clip(actor, anim->upper_clip, 0x100);
                    anim = actor->anim;
                    old = anim->state;
                    anim->state = UPPER_HOLD;
                    anim->fire_mode = old;
                    p->state = PLAYER_MELEE;
                    return;
                }
            }
            player_aim_input(p, flags);
            return;
        }
    }
    player_fire_flags = 0;
    player_scope_camera_end();
    if (armed == 0 || p->target == 0) {
        player_dodge_timer = 0;
    } else {
        if (p->target->class_flags == 4)
            p->target = 0;
        player_dodge_timer = 0;
    }
    p->state = PLAYER_IDLE;
    anim = actor->anim;
    actor->speed = 0;
    player_aim_flag_730 = 0;
    player_aim_flag_774 = 0;
    if (anim->state == UPPER_AIM || (anim->state == UPPER_FIRE && anim->fire_mode != 0x18))
        anim->state = UPPER_HOLD;
    actor->velocity.x = 0.0f;
    actor->velocity.y = 0.0f;
    actor->velocity.z = 0.0f;
    if (actor_turn(p, flags))
        p->state = PLAYER_STICK_MOVE;
    else if (player_fine_move_enabled)
        player_fine_move(p, flags);
    anim = actor->anim;
    if (anim->state != UPPER_DRAW) {
        if (screen_top != 0) {
            /* a front-end screen is up: no use buttons */
        } else if (flags & 0x10000000) {
            use_broadcast(actor, 0x2c);
            actor_send_in_radius(actor, 5, 0, 0, 2.5f);
            send_to_kind_in_radius(actor, 0x2c, 0, KIND_NPC, 0, 1.5f);
            send_to_kind_in_radius(actor, 0x2c, 0, KIND_CREATURE, 0, 1.5f);
        } else if ((flags & 0x80000) && p->state == PLAYER_IDLE) {
            use_broadcast(actor, 0x2d);
        }
    }
    anim = actor->anim;
    if ((anim->state == UPPER_HOLD || anim->state == UPPER_AIM) && (flags & 0x180) && !player_switch_lock) {
        if (player_cycle_weapon(p, flags & 0x100, 0)) {
            p->upper_request = 1;
            actor->anim->state = UPPER_DRAW;
        }
    }
}
