/* screens_leave_all 0x172d98: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Calls the leave callback (slot 7, +0x1c) of each of the 69 screens of the screen
 * table that has one, then zeroes the HUD's two flash timers (verified from the words). */
#include "level.h"
#include "screen.h"

OWN(0x40fdb0, float hud_weapon_timer);   /* screen.h names it */
OWN(0x40fdb4, float hud_health_timer);   /* screen.h names it */

void screens_leave_all(void)
{
    int i;

    for (i = 68; i >= 0; i--) {
        if (screen_table[68 - i]->leave)
            screen_table[68 - i]->leave();
    }
    hud_weapon_timer = 0.0f;
    hud_health_timer = 0.0f;
}
