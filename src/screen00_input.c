/* screen00_input 0x1727e8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the six HUD globals
 * are the file's own gp-relative data (OWN), the player's weapon and saved word are read off the record base the
 * original builds once (ACTOR_DATA), and the message call goes through the void cast the original's registers
 * show).
 * The gameplay screen's per-update HUD bookkeeping:
 * leaves the pause mode when no fade runs (unless it is 1, -1 or 5), counts
 * the two 20-update flash timers down, and restarts them when the held
 * weapon's ammo total or the player's hit points change (verified; the
 * timers are read by nothing, frontend-rules.md). The held weapon and the
 * saved word it scales by are read off the player's record (+0x168), the
 * base the original builds once (verified: addiu s0,v0,360). */
#include "screen.h"
#include "player.h"
#include "weapon.h"

/* The original calls actor_send_message as a function returning nothing (verified: with the int result the
 * compiler takes v1 for the hud_last_weapon load where the original has v0; include/actor.h declares it int). */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

OWN(0x40fdb0, float hud_weapon_timer);           /* screen.h names them */
OWN(0x40fdb4, float hud_health_timer);
OWN(0x40fe88, struct Actor *hud_last_actor);
OWN(0x40fe8c, struct Actor *hud_last_weapon);
OWN(0x40fe90, int hud_last_health);
OWN(0x40fe98, int hud_last_ammo);

void screen00_input(void)
{
    char *data;     /* the player's record (+0x168): its held weapon is word 29 (Player.weapon, +0x1dc), max_health word 6 */
    Actor *weapon;
    int hp;

    if (!controlled_actor) {
        game_sub_mode = 0;
        return;
    }
    if (!fade_active()) {
        if (game_sub_mode != 1 && game_sub_mode != -1 && game_sub_mode != 5)
            game_sub_mode = 0;
    }
    if (0.0f < hud_weapon_timer)
        hud_weapon_timer = hud_weapon_timer - 1.0f / 30.0f;
    else
        hud_weapon_timer = 0.0f;
    if (0.0f < hud_health_timer)
        hud_health_timer = hud_health_timer - 1.0f / 30.0f;
    else
        hud_health_timer = 0.0f;

    data = ACTOR_DATA(controlled_actor);
    weapon = 0;
    if (*(Actor **)(data + 0x74) && actor_is_weapon(*(Actor **)(data + 0x74)))
        weapon = *(Actor **)(data + 0x74);
    if (weapon == 0) {
        hud_weapon_timer = 0.0f;
        hud_last_ammo = 0;
    } else {
        int ammo[2];   /* message 0x13 fills the loaded and reserve rounds (inferred) */

        send_message(weapon, 0, MSG_AMMO, (int)&ammo[0], &ammo[1]);
        if (weapon != hud_last_weapon || ammo[0] + ammo[1] != hud_last_ammo)
            hud_weapon_timer = 20.0f;
        hud_last_ammo = ammo[0] + ammo[1];
    }
    hp = ACTOR_HEALTH(controlled_actor);
    hud_last_weapon = weapon;
    if (hp == hud_last_health && !((float)hp <= (float)*(unsigned int *)(data + 0x18) * 0.25f)) {
        hud_last_actor = controlled_actor;
        return;
    }
    hud_last_health = ACTOR_HEALTH(controlled_actor);
    hud_health_timer = 20.0f;
    hud_last_actor = controlled_actor;
}
