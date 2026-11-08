/* hud_armor_draw 0x173ae8: draws the armour bar at height `y`: one segment
 * (model 369) per two armour charges, coloured by the charges over ten, or
 * fading to the armour flash colour while player_last_ammo is set (verified
 * from the disassembly; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"
#include "system.h"

void hud_armor_draw(float y)
{
    Player *player = (Player *)controlled_actor;
    int flash[4] = { 48, 0, 255, 64 };
    int colour[4];
    unsigned char lerped[4];
    RwMatrix m;
    float fraction;
    int count, i;

    fraction = (float)(int)player->saved_224 / 10.0f;
    count = (int)player->saved_224 / 2;
    matrix_identity(&m);
    y = y + 0.192f;
    m.pos.x = 0.084f;
    m.pos.y = y;
    m.pos.z = -0.44f;
    if (player_last_ammo) {
        memset(colour, 0, 16);
        if (hud_flash_phase >= 0) {
            for (i = 0; i < 4; i++)
                colour[i] = flash[i];
        } else {
            hud_lerp_colour(2.0f, hud_armour_colour, hud_armour_colour, 369, 1, 0, lerped);
            for (i = 0; i < 4; i++)
                colour[i] = lerped[i];
        }
        hud_fade_colour(369, colour, hud_flash_left + 1);
    } else {
        hud_lerp_colour(fraction, hud_armour_colour, hud_armour_colour, 369, 0, 1, 0);
    }
    for (i = 0; i < count; i++) {
        m.pos.x = m.pos.x + 0.006f;
        ui_model_render(&m, model_groups[369].clump, 1);
    }
}
