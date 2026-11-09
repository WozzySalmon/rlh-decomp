/* hud_weapon_draw 0x172f88: draws the held weapon on the HUD at height `y`:
 * sends it the draw message 0x24 (position and scale), prints its loaded
 * rounds in the ammo colour and draws the ammo frame and icon models
 * (verified from the disassembly; roles inferred). */
#include "hud.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"
#include "ui_draw.h"
#include "system.h"
#include "container.h"
#include "weapon.h"

typedef struct HudColour { unsigned char c[4]; } HudColour;

void hud_weapon_draw(float y)
{
    Player *player = (Player *)controlled_actor;
    Weapon *weapon = player->weapon;
    float data[6];
    HudColour colour;
    char text[16];
    RwMatrix m;

    if (!weapon)
        return;
    if (!actor_is_weapon(weapon))
        return;
    data[0] = -0.135f;
    data[1] = (y - 0.014f) * 0.65f + 0.138f;
    data[2] = -0.3f;
    data[4] = 0.05f;
    if (weapon->actor.type == 0x129 || weapon->actor.type == 0x12b)
        data[4] = 0.03f;
    data[5] = 0.0f;
    actor_send_message(&weapon->actor, 0, 0x24, (int)data, 0);
    colour = *(HudColour *)hud_ammo_colour;
    text_set_colour(colour.c);
    colour.c[3] = hud_weapon_flash(337);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_from_fb_x(180, (short)(10 - (int)((y - 0.014f) * 960.0f)));
    sprintf(text, "%d", weapon->ammo);
    text_layout(text, 0, 0, 1, 0, 1.0f);
    matrix_identity(&m);
    m.pos.y = y;
    m.pos.z = -0.44f;
    ui_model_render(&m, model_groups[337].clump, 1);
    ui_model_render(&m, model_groups[336].clump, 1);
}
