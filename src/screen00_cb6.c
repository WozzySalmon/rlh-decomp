/* screen00_cb6 0x1729e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The gameplay screen's level-setup callback: clears the first-draw flags of the three
 * HUD views (the missile view's, the scope's, the alternate scope's) and the reticle's clip-started flag, so each starts fresh
 * (verified from the words; roles inferred from the flags' uses in hud_missile_draw, hud_scope_draw, hud_scope_alt_draw, hud_reticle_draw). */
#include "hud.h"
#include "ui_draw.h"
#include "screen.h"

OWN(0x40fdb8, int missile_ready);
OWN(0x40fdbc, int scope_ready);
OWN(0x40fdc0, int scope_alt_ready);

void screen00_cb6(void)
{
    missile_ready = 0;
    scope_ready = 0;
    scope_alt_ready = 0;
    hud_reticle_clip_started = 0;
}
