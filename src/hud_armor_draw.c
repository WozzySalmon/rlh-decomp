/* hud_armor_draw 0x173ae8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the four colour
 * words go straight into colour[] in each arm instead of through r/g/b/a locals).
 * Draws the armour bar at height `y`: one segment
 * (model 369) per two armour charges, coloured by the charges over ten, or
 * fading to the armour flash colour while player_last_ammo is set (verified
 * from the disassembly; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"
#include "system.h"

/* The original's argument moves put the two colour addresses (a0, a1) before the float (f12), so its parameter
 * order is (from, to, amount, ...); hud.h declares the float first, so the calls go through this cast to get the
 * original's order without changing the header (hud_boss_bar_draw and hud_health_draw do the same). */
typedef void (*LerpColourFn)(unsigned char *from, unsigned char *to, float amount, int object, int pulse, int update_sprite, unsigned char *out);

OWN(0x40feb8, int player_last_ammo);
OWN(0x40febc, int hud_flash_left);
OWN(0x40fec0, int hud_flash_phase);

void hud_armor_draw(float y)
{
    RwMatrix m;
    RwRGBA from = *(RwRGBA *)hud_armour_colour;
    Player *player = (Player *)controlled_actor;
    RwRGBA to = *(RwRGBA *)hud_armour_colour;
    int colour[4];
    float fraction;
    int count, i;

    fraction = (float)(int)player->armor_charges / 10.0f;
    count = (int)player->armor_charges / 2;
    matrix_identity(&m);
    y = y + 0.192f;
    m.pos.x = 0.084f;
    m.pos.y = y;
    m.pos.z = -0.44f;
    if (player_last_ammo) {
        memset(colour, 0, 16);
        {
        int flash[4] = { 48, 0, 255, 64 };
        unsigned char lerped[4];

        if (hud_flash_phase >= 0) {
            colour[0] = flash[0];
            colour[1] = flash[1];
            colour[2] = flash[2];
            colour[3] = flash[3];
        } else {
            ((LerpColourFn)hud_lerp_colour)((unsigned char *)&from, (unsigned char *)&to, 2.0f, 369, 1, 0, lerped);
            colour[0] = lerped[0];
            colour[1] = lerped[1];
            colour[2] = lerped[2];
            colour[3] = lerped[3];
        }
        }
        /* Writing colour[] directly, rather than through four named r/g/b/a locals, keeps the colour words in
         * the original's registers and the call's argument set-up after their stores (verified: match_check). */
        hud_fade_colour(369, colour, hud_flash_left + 1);
    } else {
        ((LerpColourFn)hud_lerp_colour)((unsigned char *)&from, (unsigned char *)&to, fraction, 369, 0, 1, 0);
    }
    for (i = 0; i < count; i++) {
        m.pos.x = m.pos.x + 0.006f;
        ui_model_render(&m, model_records[369].clump, 1);
    }
}
