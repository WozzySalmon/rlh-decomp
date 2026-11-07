/* screen00_input 0x1727e8: the gameplay screen's per-update HUD bookkeeping:
 * leaves the pause mode when no fade runs (unless it is 1, -1 or 5), counts
 * the two 20-update flash timers down, and restarts them when the held
 * weapon's ammo total or the player's hit points change (verified; the
 * timers are read by nothing, frontend-rules.md). */
#include "screen.h"
#include "player.h"
#include "weapon.h"

void screen00_input(void)
{
    Player *player;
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

    player = (Player *)controlled_actor;
    weapon = 0;
    if (player->weapon && actor_is_weapon(player->weapon))
        weapon = (Actor *)player->weapon;
    if (weapon == 0) {
        hud_weapon_timer = 0.0f;
        hud_last_ammo = 0;
    } else {
        int ammo[2];   /* message 0x13 fills the loaded and reserve rounds (inferred) */

        actor_send_message(weapon, 0, 0x13, (int)&ammo[0], &ammo[1]);
        if (weapon != hud_last_weapon || ammo[0] + ammo[1] != hud_last_ammo)
            hud_weapon_timer = 20.0f;
        hud_last_ammo = ammo[0] + ammo[1];
    }
    hud_last_weapon = weapon;

    player = (Player *)controlled_actor;
    hp = player->health;
    if (hp == hud_last_health && !((float)hp <= (float)player->saved_180 * 0.25f)) {
        hud_last_actor = &player->actor;
        return;
    }
    hud_last_health = player->health;
    hud_health_timer = 20.0f;
    hud_last_actor = &player->actor;
}
