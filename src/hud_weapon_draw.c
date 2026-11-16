/* hud_weapon_draw 0x172f88: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the model
 * pointers are read as model_records[n].clump (base 0x3650c0, the offsets 0x7d00 / 0x7c40), the held weapon and
 * its ammo through the record at +0x168).
 * Draws the held weapon on the HUD at height `y`:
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
    RwMatrix m;
    float data[6];
    char text[16];
    HudColour colour;
    char *record;        /* the player's own record (+0x168): his held weapon is +0x74 (Player.weapon, +0x1dc) */
    char *weapon_data;   /* the weapon's own record (+0x168): its ammo is +0x24 (Weapon.ammo, +0x18c) */
    Weapon *weapon;

    record = ACTOR_DATA(controlled_actor);
    if (!*(Weapon **)(record + 0x74))
        return;
    if (!actor_is_weapon(*(Weapon **)(record + 0x74)))
        return;
    weapon = *(Weapon **)(record + 0x74);
    data[0] = -0.135f;
    data[1] = (y - 0.014f) * 0.65f + 0.138f;
    data[2] = -0.3f;
    data[4] = 0.05f;
    if (weapon->actor.type == 0x129 || weapon->actor.type == 0x12b)
        data[4] = 0.03f;
    data[5] = 0.0f;
    actor_send_message(&weapon->actor, 0, MSG_SHOW, (int)data, 0);
    weapon_data = ACTOR_DATA(weapon);
    colour = *(HudColour *)hud_ammo_colour;
    text_set_colour(colour.c);
    colour.c[3] = hud_weapon_flash(337);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_from_fb_x(180, (short)(10 - (int)((y - 0.014f) * 960.0f)));
    sprintf(text, "%d", *(int *)(weapon_data + 0x24));
    text_layout(text, 0, 0, 1, 0, 1.0f);
    matrix_identity(&m);
    m.pos.y = y;
    m.pos.z = -0.44f;
    ui_model_render(&m, model_records[337].clump, 1);
    ui_model_render(&m, model_records[336].clump, 1);
}
