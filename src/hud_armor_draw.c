/* hud_armor_draw 0x173ae8: UNCHECKED (match_check.py: NO MATCH, 28 words differ, ours 135 words, original 135; the
 * colour words take other registers, the frame's pointer comes from s3 where the original uses s1, and the call's
 * argument set-up moves among the four stores; 2026-11-20: was a forced match, its three register pins and empty
 * asm dropped by the owner's rule of 2026-11-19). The forced match's notes: hud_armour_colour is AT_ABS so its
 * address is built once into one register and reused, the calls take (from, to, amount, ...) through a local cast,
 * and the four colour words are pinned to v0, v1, a0, a1 with a memory barrier after their stores.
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

    fraction = (float)(int)player->saved_224 / 10.0f;
    count = (int)player->saved_224 / 2;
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
        int a;
        int b;
        int g;
        int r;

        if (hud_flash_phase >= 0) {
            r = flash[0];
            g = flash[1];
            b = flash[2];
            a = flash[3];
        } else {
            ((LerpColourFn)hud_lerp_colour)((unsigned char *)&from, (unsigned char *)&to, 2.0f, 369, 1, 0, lerped);
            r = lerped[0];
            g = lerped[1];
            b = lerped[2];
            a = lerped[3];
        }
        colour[0] = r;
        colour[1] = g;
        colour[2] = b;
        colour[3] = a;
        }
        hud_fade_colour(369, colour, hud_flash_left + 1);
    } else {
        ((LerpColourFn)hud_lerp_colour)((unsigned char *)&from, (unsigned char *)&to, fraction, 369, 0, 1, 0);
    }
    for (i = 0; i < count; i++) {
        m.pos.x = m.pos.x + 0.006f;
        ui_model_render(&m, model_records[369].clump, 1);
    }
}
