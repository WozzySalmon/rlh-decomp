/* hud_panel_draw 0x173d88: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the page test is one
 * else ('page > 0 && page < 4' sets shown), so fade is assigned once and wins the allocator's third slot;
 * journal_state_flag is the file's own gp-relative data).
 * Draws the HUD's panels for the player while he
 * lives and no level change is pending: the email icon, then the health
 * frame, armour, health and weapon while the panels are faded in
 * (hud_panel_fade) or the menu's page is the combine page (mode 1, only
 * pages 1-3); mode 1 draws them slightly higher (verified from the
 * disassembly; roles inferred). journal_state_flag is this file's own
 * gp-relative data (the original reads it as lw -28836(gp)). */
#include "hud.h"
#include "actor.h"
#include "gameplay.h"
#include "path.h"
#include "ingame_menu.h"

OWN(0x40fecc, int journal_state_flag);

void hud_panel_draw(int mode)
{
    int fade, shown;
    float y;

    if (level_requested != game_state)
        return;
    if (!controlled_actor)
        return;
    if (controlled_actor->flags & 0x200000)
        return;
    if (ACTOR_HEALTH(controlled_actor) <= 0)
        return;
    fade = hud_panel_fade();
    shown = 0;
    y = 0.0f;
    if (mode != 0) {
        if (mode != 1)
            return;
        y = -0.0310f;
        if (MENU_VIEW()->page > 0 && MENU_VIEW()->page < 4) {
            shown = 1;
        } else {
            fade = 0;
        }
    }
    if (journal_state_flag)
        hud_email_icon_draw(y);
    if (fade || shown) {
        hud_health_frame_draw(y);
        hud_armor_draw(y);
        hud_health_draw(y);
        hud_weapon_draw(y);
    }
}
