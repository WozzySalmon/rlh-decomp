/* hud_health_draw 0x173898: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 148 words, original 148;
 * the three colour words reloaded from the stack go to other registers (v0, v1 and a0 rotated); 2026-11-20: was a
 * forced match, its three register pins and empty asm dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the two health colours are AT_ABS so their four-byte copies build their addresses apart, and the
 * call's two colour addresses come before the float.
 * Draws the health bar at height `y`: one
 * segment (model 368) per tenth of the maximum, ceiling, coloured by the
 * health fraction, or fading to the heal flash colour while player_last_heal
 * is set (verified from the disassembly; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"
#include "system.h"

OWN(0x40feb4, int player_last_heal);
OWN(0x40febc, int hud_flash_left);
OWN(0x40fec0, int hud_flash_phase);

/* The original's argument moves put the two colour addresses (a0, a1) before the float (f12), so its parameter
 * order is (from, to, amount, ...); hud.h declares the float first, so the call goes through this cast to get the
 * original's order without changing the header (audio_sliders_draw does the same). */
typedef void (*LerpColourFn)(unsigned char *from, unsigned char *to, float amount, int object, int pulse, int update_sprite, unsigned char *out);
#define lerp_colour(from, to, amount, object, pulse, update, out) ((LerpColourFn)hud_lerp_colour)(from, to, amount, object, pulse, update, out)

void hud_health_draw(float y)
{
    RwMatrix m;
    RwRGBA from = *(RwRGBA *)hud_health_colour_full;
    RwRGBA to = *(RwRGBA *)hud_health_colour_low;
    Actor *actor = controlled_actor;
    int colour[4];
    float fraction, segment, segments;
    int count, i;

    fraction = (float)ACTOR_HEALTH(actor) / (float)ACTOR_ARMOR(actor)->max_health;
    segment = (float)ACTOR_ARMOR(actor)->max_health / 10.0f;
    segments = (float)ACTOR_HEALTH(actor) / segment;
    count = (int)segments;
    if ((float)count < segments)
        count++;
    matrix_identity(&m);
    m.pos.x = 0.16f;
    m.pos.y = y + 0.192f;
    m.pos.z = -0.44f;
    if (player_last_heal) {
        memset(colour, 0, 16);
        {
        int heal[4] = { 48, 255, 0, 64 };
        unsigned char lerped[4];
        int a;
        int b;
        int g;
        int r;

        if (hud_flash_phase >= 0) {
            r = heal[0];
            g = heal[1];
            b = heal[2];
            a = heal[3];
        } else {
            lerp_colour((unsigned char *)&from, (unsigned char *)&to, fraction, 368, 1, 0, lerped);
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
        hud_fade_colour(368, colour, hud_flash_left + 1);
    } else {
        lerp_colour((unsigned char *)&from, (unsigned char *)&to, fraction, 368, 1, 1, 0);
    }
    for (i = 0; i < count; i++) {
        ui_model_render(&m, model_records[368].clump, 1);
        m.pos.x = m.pos.x + 0.006f;
    }
}
