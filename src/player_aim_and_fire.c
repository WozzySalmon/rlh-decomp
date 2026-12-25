/* player_aim_and_fire 0x13e650: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the player's
 * and weapon's data blocks are read through their own base, the animation state is read afresh each time, and
 * send_to_kind_in_radius takes the radius before the reply).
 * The player's whole input handler (message 0x73 with the input bits): the screen buttons, the health item, the
 * reload button, the chase run, then by state the dodge / stun / fire / aim paths, the use buttons and the weapon
 * switch (verified from the disassembly; the port's player-rules.md). */
#include "player.h"
#include "actor_kind.h"
#include "screen.h"
#include "screenfx.h"
#include "chase.h"
#include "actor_update.h"
#include "scene_mgr.h"
#include "maths.h"
#include "input.h"
#include "inventory.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f730, PlayerAimSwitch player_aim_flag_730);
OWN(0x40f750, int player_down_flag);
OWN(0x40f7b8, int player_fine_move_enabled);
OWN(0x40f7c8, int player_arm_toggle);


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The player's data block at actor +0x168, only the words this function reads. */
typedef struct HandData {
    char unknown_00[0x74];       /* +0x00..+0x73 Player's words before weapon; not read here (verified) */
    Weapon *weapon;              /* +0x74 (+0x1dc) */
    char unknown_78[0x28];       /* +0x78..+0x9f Player's listener to voice_over; not read here (verified) */
    int armed;                   /* +0xa0 (+0x208) */
    int upper_request;           /* +0xa4 (+0x20c) */
} HandData;

/* A weapon's data block at actor +0x168, only the words this function reads. */
typedef struct WeaponData {
    char unknown_00[0x0c];       /* +0x00..+0x0b Weapon.model and the next two words (weapon.h); not read here
                                  * (verified) */
    int kind;                    /* +0x0c (+0x174) */
    char unknown_10[0x0c];       /* +0x10..+0x1b Weapon's +0x178 to pickup_size (weapon.h); not read here (verified) */
    unsigned int mode_flags;     /* +0x1c (+0x184) */
    char unknown_20[0x04];       /* +0x20 Weapon.tint (weapon.h); not read here (verified) */
    int ammo;                    /* +0x24 (+0x18c) */
    char unknown_28[0x1c];       /* +0x28..+0x43 Weapon.cost to fire_rate (weapon.h); not read here (verified) */
    int capacity;                /* +0x44 (+0x1ac) */
    char unknown_48[0x74];       /* +0x48..+0xbb Weapon.burst_limit to alt_creature_hit_sound (weapon.h); not read here (verified) */
    int recharge_rate;           /* +0xbc (+0x224) rounds a second it recharges by itself; above 0 it cannot be
                                  * reloaded (verified: player_aim_and_fire; the port's weapon-rules-2.md for the
                                  * recharge) */
} WeaponData;

void player_aim_and_fire(Player *p, int flags)
{
    Actor *actor = &p->actor;
    HandData *data;
    int armed;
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
    if ((flags & 0x800000)
        && p->state != PLAYER_DODGE && !(actor->flags & 0x200000)
        && actor->anim->state != UPPER_AIM && actor->anim->state != UPPER_FIRE) {
        HandData *hand = (HandData *)ACTOR_DATA(controlled_actor);

        if (hand->weapon && actor_is_weapon(hand->weapon)) {
            WeaponData *w = (WeaponData *)ACTOR_DATA(hand->weapon);

            if (!(w->mode_flags & 0x4000) && w->recharge_rate <= 0) {
                int kind = w->kind;
                int slot = kind - WEAPON_FIRST_TYPE;

                if (actor->anim->fire_mode != 0x18) {
                    if (w->ammo < w->capacity
                        && (((struct ItemAndWeaponTables *)item_table)->ammo_reserve[slot] > 0 || kind == 0x120 || kind == 0x121))
                        actor->anim->state = UPPER_RELOAD;
                }
            }
        }
        return;
    }
    if (p->state == PLAYER_DEAD)
        return;
    if (stick_frame_side) {
        if (player_chase_run(actor, flags)) {
            if (p->state == PLAYER_ONESHOT_CLIP)
                return;
            if (actor->flags & 0x400000)
                return;
            if (p->state == PLAYER_SCRIPTED)
                return;
            if (p->state == PLAYER_SCRIPT_ACTIONS)
                return;
            if (p->health <= 0)
                return;
            p->state = PLAYER_RUN_FORWARD;
            return;
        }
    }
    data = (HandData *)ACTOR_DATA(p);
    if (p->state == PLAYER_DODGE) {
        player_dodge_step(p);
        return;
    }
    if (p->state == PLAYER_STUNNED) {
        player_scope_camera_end();
        if (player_down_flag != 1)
            return;
        if (!(flags & 0x10000000))
            return;
        player_stun_timer = player_stun_timer - 0.13333334f;
        return;
    }
    if (p->state == PLAYER_ONESHOT_CLIP || p->state == PLAYER_UPPER_ONCE || p->state == PLAYER_HIT_REACTION
        || p->state == PLAYER_DROP_ITEM)
        return;
    if (actor->flags & 0x400000)
        return;
    if (p->state == PLAYER_QUICK_TURN || p->state == PLAYER_SCRIPTED)
        return;
    if (actor->flags & 0x200000)
        return;
    actor->anim->rate = 1.0f;
    armed = data->armed;
    if (player_arm_toggle) {
        if (flags & 1)
            data->armed = (armed == 0);
    } else if (pad_ports[0].buttons & 8) {
        data->armed = 1;
    } else {
        data->armed = 0;
    }
    if (data->armed) {
        int hold = 0;

        if (actor->anim->clip == 0x6c)
            hold = 1;
        if (!(p->health > 0))
            hold = 1;
        if (data->upper_request)
            hold = 1;
        if (!data->weapon) {
            flags |= 0x80;
            hold = 1;
        }
        if (!actor_is_weapon(data->weapon))
            hold = 1;
        if (hold) {
            data->armed = 0;
            p->target = 0;
            flags &= 0xffffffbf;
        }
        if (data->armed) {
            player_fire_flags = flags & 0x20040;
            if (player_fire(p, flags))
                return;
            player_scope_camera_end();
            if (flags & 0x40000000) {
                if ((unsigned int)(actor->anim->clip - PLAYER_KICK_CLIP) >= 2) {
                    if (actor->anim->upper_playing && !(actor->anim->upper_mode & 0x100))
                        actor_start_clip(actor, actor->anim->upper_clip, 0x100);
                    actor->anim->fire_mode = actor->anim->state;
                    actor->anim->state = UPPER_HOLD;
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
    if (armed && p->target && p->target->class_flags == 4)
        p->target = 0;
    player_dodge_timer = 0;
    p->state = PLAYER_IDLE;
    actor->speed = 0;
    player_aim_flag_730 = PLAYER_AIM_OFF;
    player_aim_flag_774 = PLAYER_AIM_OFF;
    if (actor->anim->state == UPPER_AIM || (actor->anim->state == UPPER_FIRE && actor->anim->fire_mode != 0x18))
        actor->anim->state = UPPER_HOLD;
    {
        PaddedVec still;

        set_vec3(&still.v, 0.0f, 0.0f, 0.0f);
        copy_vec3(&actor->velocity, &still.v);
    }
    if (actor_turn(p, flags))
        p->state = PLAYER_STICK_MOVE;
    else if (player_fine_move_enabled)
        player_fine_move(p, flags);
    if (actor->anim->state != UPPER_DRAW) {
        if (screen_top != 0) {
            /* a front-end screen is up: no use buttons */
        } else if (flags & 0x10000000) {
            use_broadcast(actor, 0x2c);
            actor_send_in_radius(actor, 5, 0, 0, 2.5f);
            send_to_kind_in_radius(actor, 0x2c, 0, KIND_NPC, 1.5f, 0);
            send_to_kind_in_radius(actor, 0x2c, 0, KIND_CREATURE, 1.5f, 0);
        } else if ((flags & 0x80000) && p->state == PLAYER_IDLE) {
            use_broadcast(actor, 0x2d);
        }
    }
    if ((actor->anim->state == UPPER_HOLD || actor->anim->state == UPPER_AIM) && (flags & 0x180) && !player_switch_lock) {
        if (player_cycle_weapon(p, flags & 0x100, 0)) {
            data->upper_request = 1;
            actor->anim->state = UPPER_DRAW;
        }
    }
}
