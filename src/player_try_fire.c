/* player_try_fire 0x137be8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since batch r723:
 * MATCH with player_fire_button_state taking the Player it is passed).
 * The upper-body fire step of a held button
 * (alt_fire for the alternate). Asks the weapon for its rounds (message 0x13),
 * refuses with a message box when the weapon type is disabled, then checks the
 * burst limit and the weapon's answer to message 0x49. With enough rounds it
 * plays the fire clip, and on the event frame sends the weapon message 1 (fire);
 * short of rounds it plays the dry-fire sound once and sends message 0x60. When
 * the clip reaches the row's eject frame it sends message 0x61. Returns 1 while
 * the fire cycle is done.
 * The original reaches the player's and the weapon's data block through a base (p + 0x168, weapon + 0x168):
 * the player's weapon type and weapon are at +0x6c and +0x74 of that base, and the weapon's cost, limits and
 * counters at +0x28, +0x48, +0x58, +0x78, +0xd0 and +0xd4 of its own (verified in this function and
 * player_start_aim_clip), so they are written that way here. */
#include "strings.h"
#include "player.h"
#include "screen.h"


OWN(0x40f71c, int player_fire_held);
OWN(0x40f720, int player_fire_held2);
OWN(0x40f76c, int player_fire_cycle_done);
OWN(0x40f770, int player_fire_started);


int player_try_fire(Player *p, int alt_fire)
{
    char *body = (char *)p + 0x168;                 /* the player's data block */
    Weapon *weapon = *(Weapon **)(body + 0x74);     /* +0x74: Player.weapon */
    int *wd = (int *)((char *)weapon + 0x168);      /* the weapon's data block: +7 mode_flags, +10 cost,
                                                       +18 burst_limit, +22 alt_cost, +30 alt_burst_limit,
                                                       +42 reload_sound, +52 field_238, +53 alt_counter */
    int ammo = 0, ok, cost, enabled, clip, ready, idx;
    unsigned int mode_flags;
    register unsigned int m asm("$2");     /* nudge: the original's armed-flag load sits in $2 (batch r723) */

    if (!alt_fire)
        cost = wd[10];
    else
        cost = wd[22];
    actor_send_message(&weapon->actor, &p->actor, MSG_AMMO, (int)&ammo, 0);
    m = wd[7];
    if (!(m & 0x10))
        alt_fire = 0;
    idx = *(int *)(body + 0x6c) - WEAPON_FIRST_TYPE;
    if (alt_fire)
        enabled = weapon_enabled[idx].alternate;
    else
        enabled = weapon_enabled[idx].primary;
    if (!enabled) {
        message_box_show(string_lookup(weapon_disabled_texts, weapon_enabled[idx].disabled_text_id), 0, 0, 0, 0);
        p->actor.anim->state = UPPER_AIM;
        return 0;
    }
    if (player_fire_button_state(p))
        return 0;
    if (p->actor.anim->upper_clip == weapon_rows[*(int *)(body + 0x6c) - WEAPON_FIRST_TYPE].aim_clip &&
        p->actor.anim->upper_frame < ((ClipRecord *)p->actor.anim->upper_record)->loop_frame)
        return 0;
    mode_flags = wd[7];
    if (!alt_fire)
        ok = !(mode_flags & 8) || wd[18] <= 0 || wd[52] < wd[18];
    else
        ok = !(mode_flags & 8) || wd[30] <= 0 || wd[53] < wd[30];
    if (ok) {
        unsigned int f = mode_flags;

        if (alt_fire)
            f |= 0x80000000;
        else
            f &= 0x7fffffff;
        wd[7] = f;
        /* the weapon's handler writes its answer into ok */
        actor_send_message(&(*(Weapon **)(body + 0x74))->actor, &p->actor, 0x49, (int)&ok, 0);
    }
    clip = weapon_rows[*(int *)(body + 0x6c) - WEAPON_FIRST_TYPE].fire_clip;
    if (ok && ammo < cost && !player_fire_held2) {
        int held = player_fire_held;

        if (held == 1) {
            actor_play_sound(wd[42] + 1, &p->actor, 0, 0.0f, 0.0f, 0);
            player_fire_held2 = held;
        }
    }
    if (ammo < cost || !ok) {
        if (!player_fire_cycle_done) {
            ready = 0;
            if (p->actor.anim->upper_clip != clip || actor_upper_done(&p->actor))
                ready = 1;
            player_fire_cycle_done = ready;
        }
        if (player_fire_cycle_done && ammo < cost && p->actor.anim->fire_mode != 0x18)
            actor_send_message(&(*(Weapon **)(body + 0x74))->actor, &p->actor, 0x60, 0, 0);
    } else {
        if (p->actor.anim->upper_clip != clip)
            actor_start_clip(&p->actor, clip, 2);
        if (actor_upper_event(&p->actor) ||
            (!alt_fire && (wd[7] & 2))) {
            Actor *target = 0;

            if (!(p->actor.flags2 & 0x4000000))
                target = p->target;
            if (*(Weapon **)(body + 0x74))
                actor_send_message(&(*(Weapon **)(body + 0x74))->actor, &p->actor, MSG_START, (int)target, 0);
            player_fire_started = 1;
        }
        player_fire_cycle_done = actor_upper_done(&p->actor);
    }
    if (actor_upper_clip_frame(&p->actor) >=
        weapon_rows[*(int *)(body + 0x6c) - WEAPON_FIRST_TYPE].eject_frame && player_fire_started) {
        if (*(Weapon **)(body + 0x74))
            actor_send_message(&(*(Weapon **)(body + 0x74))->actor, &p->actor, 0x61, 0, 0);
        player_fire_started = 0;
    }
    if (player_fire_cycle_done) {
        p->actor.anim->upper_playing = 1;
        p->actor.anim->state = p->actor.anim->fire_mode;
        return 1;
    }
    return 0;
}
