/* hud_panel_fade 0x172f00: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the three HUD
 * words are the file's own gp-relative data (OWN) and armed and the armour charges are read off the kind-record
 * base (ACTOR_DATA)).
 * The HUD panels' fade value: 255 whenever a
 * weapon is armed, the player's animation state is 25, or the hit points
 * or armour charges changed; it then counts down by one a call. Returns
 * the value before the step (verified from the disassembly; role inferred). */
#include "hud.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"

/* the file's own gp-relative words (hud.h names them) */
OWN(0x40fe9c, int hud_panel_last_health);
OWN(0x40fea0, int hud_panel_last_charges);
OWN(0x40fea4, int hud_panel_timer);

int hud_panel_fade(void)
{
    Player *player = (Player *)controlled_actor;
    char *d = ACTOR_DATA(player);   /* the original builds this base once (addiu a2,a1,360) and reads armed (+0xa0 = Player +0x208) and the armour charges (+0xbc = Player +0x224) off it */
    int result = 0;
    int health;

    if (*(int *)(d + 0xa0) != 0 || player->actor.anim->state == 25)
        hud_panel_timer = 255;
    health = ACTOR_HEALTH(player);
    if (health != hud_panel_last_health) {
        hud_panel_last_health = health;
        hud_panel_timer = 255;
    }
    if (*(int *)(d + 0xbc) != hud_panel_last_charges) {
        hud_panel_last_charges = *(int *)(d + 0xbc);
        hud_panel_timer = 255;
    }
    if (hud_panel_timer > 0) {
        result = hud_panel_timer;
        hud_panel_timer = result - 1;
    }
    return result;
}
