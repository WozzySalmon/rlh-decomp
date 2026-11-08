/* hud_panel_fade 0x172f00: the HUD panels' fade value: 255 whenever a
 * weapon is armed, the player's animation state is 25, or the hit points
 * or armour charges changed; it then counts down by one a call. Returns
 * the value before the step (verified from the disassembly; role inferred). */
#include "hud.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"

int hud_panel_fade(void)
{
    Player *player = (Player *)controlled_actor;
    int result = 0;
    int health;

    if (player->armed != 0 || player->actor.anim->state == 25)
        hud_panel_timer = 255;
    health = ACTOR_HEALTH(player);
    if (health != hud_panel_last_health) {
        hud_panel_last_health = health;
        hud_panel_timer = 255;
    }
    if ((int)player->saved_224 != hud_panel_last_charges) {
        hud_panel_last_charges = player->saved_224;
        hud_panel_timer = 255;
    }
    if (hud_panel_timer > 0) {
        result = hud_panel_timer;
        hud_panel_timer = result - 1;
    }
    return result;
}
