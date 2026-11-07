/* player_try_fire 0x137be8: the upper-body fire step of a held button
 * (alt_fire for the alternate). Asks the weapon for its rounds (message 0x13),
 * refuses with a message box when the weapon type is disabled, then checks the
 * burst limit and the weapon's answer to message 0x49. With enough rounds it
 * plays the fire clip, and on the event frame sends the weapon message 1 (fire);
 * short of rounds it plays the dry-fire sound once and sends message 0x60. At the
 * clip's end frame it sends message 0x61. Returns 1 while the fire cycle is done. */
#include "player.h"

char *string_lookup(void *table, int id);                  /* 0x1de578 */
void message_box_show(char *text, int a1, int a2, int a3, int a4);   /* 0x16a2d8 */

int player_try_fire(Player *p, int alt_fire)
{
    Weapon *w = p->weapon;
    WeaponRow *row;
    int ammo = 0, ok, cost, enabled, can, limit, counter, clip, ready;

    cost = alt_fire ? w->alt_cost : w->cost;
    actor_send_message(&w->actor, &p->actor, 0x13, (int)&ammo, 0);
    if (!(w->mode_flags & 0x10))
        alt_fire = 0;
    enabled = alt_fire ? weapon_enabled[p->weapon_type - WEAPON_FIRST_TYPE].alternate
                       : weapon_enabled[p->weapon_type - WEAPON_FIRST_TYPE].primary;
    if (!enabled) {
        message_box_show(string_lookup(weapon_disabled_texts, weapon_enabled[p->weapon_type - WEAPON_FIRST_TYPE].unknown_08), 0, 0, 0, 0);
        p->actor.anim->state = 3;
        return 0;
    }
    if (player_fire_button_state())
        return 0;
    row = &weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE];
    if (p->actor.anim->upper_clip == row->aim_clip &&
        p->actor.anim->upper_frame < ((ClipRecord *)p->actor.anim->upper_record)->loop_frame)
        return 0;
    limit = alt_fire ? w->alt_burst_limit : w->burst_limit;
    counter = alt_fire ? w->alt_counter : w->field_238;
    ok = 0;
    if (!(w->mode_flags & 8) || limit <= 0 || counter < limit)
        ok = 1;
    if (ok) {
        if (alt_fire)
            w->mode_flags |= 0x80000000;
        else
            w->mode_flags &= 0x7fffffff;
        ok = 1;     /* the weapon's answer to message 0x49 replaces it */
        actor_send_message(&p->weapon->actor, &p->actor, 0x49, (int)&ok, 0);
    }
    clip = row->fire_clip;
    if (ok && ammo < cost) {
        if (!player_fire_held2 && player_fire_held == 1) {
            actor_play_sound(w->reload_sound + 1, &p->actor, 0, 0, 0.0f, 0.0f);
            player_fire_held2 = player_fire_held;
        }
    }
    if (ok && !(ammo < cost)) {
        if (p->actor.anim->upper_clip != clip)
            actor_start_clip(&p->actor, clip, 2);
        if (actor_upper_event(&p->actor) ||
            (!alt_fire && (w->mode_flags & 2))) {
            Actor *target = 0;

            if (!(p->actor.flags2 & 0x4000000))
                target = p->target;
            if (p->weapon)
                actor_send_message(&p->weapon->actor, &p->actor, 1, (int)target, 0);
            player_fire_started = 1;
        }
        player_fire_cycle_done = actor_upper_done(&p->actor);
    } else {
        if (!player_fire_cycle_done) {
            ready = p->actor.anim->upper_clip != clip || actor_upper_done(&p->actor);
            player_fire_cycle_done = ready;
        } else {
            ready = 1;
        }
        if (ready && ammo < cost && p->actor.anim->fire_mode != 0x18)
            actor_send_message(&p->weapon->actor, &p->actor, 0x60, 0, 0);
    }
    if (actor_upper_clip_frame(&p->actor) >= row->unknown_1c && player_fire_started) {
        if (p->weapon)
            actor_send_message(&p->weapon->actor, &p->actor, 0x61, 0, 0);
        player_fire_started = 0;
    }
    if (player_fire_cycle_done) {
        p->actor.anim->upper_playing = 1;
        p->actor.anim->state = p->actor.anim->fire_mode;
    }
    return player_fire_cycle_done != 0;
}
