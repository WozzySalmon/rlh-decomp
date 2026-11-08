/* hud_email_icon_draw 0x173d08: draws the email icon (model 342) at height
 * `y` on the HUD (verified from the disassembly; role from the port's notes). */
#include "hud.h"
#include "ui_draw.h"

void hud_email_icon_draw(float y)
{
    RwMatrix m;

    matrix_identity(&m);
    m.pos.y = m.pos.y + y;
    m.pos.z = -0.44f;
    ui_model_render(&m, model_groups[342].clump, 1);
}
