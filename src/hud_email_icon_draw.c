/* hud_email_icon_draw 0x173d08: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * hud_armour_colour is AT_ABS so its address is built into one register (lui/addiu), the dead colour copy is an
 * inlined memcpy (lwl/lwr + swl/swr, the 112-byte frame) and the icon is model_records[342].clump).
 * Draws the email icon (model 342) at height
 * `y` on the HUD (verified from the disassembly; role from the port's notes).
 * The original also copies hud_armour_colour into a local it never reads (lwl/lwr + swl/swr, which give its
 * 112-byte frame) and draws model_records[342].clump (base 0x3650c0); both are kept for the words and change
 * nothing else. hud_armour_colour is AT_ABS, so its address is built into one register (lui v0,0x41 /
 * addiu a3,v0,-312). */
#include "hud.h"
#include "ui_draw.h"
#include "system.h"

void hud_email_icon_draw(float y)
{
    RwMatrix m;
    unsigned char colour[4];    /* dead: the original copies the armour colour in before drawing */

    memcpy(colour, hud_armour_colour, 4);
    matrix_identity(&m);
    m.pos.y = m.pos.y + y;
    m.pos.z = -0.44f;
    ui_model_render(&m, model_records[342].clump, 1);
}
