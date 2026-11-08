/* hud_health_draw 0x173898: draws the health bar at height `y`: one
 * segment (model 368) per tenth of the maximum, ceiling, coloured by the
 * health fraction, or fading to the heal flash colour while player_last_heal
 * is set (verified from the disassembly; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"
#include "system.h"

void hud_health_draw(float y)
{
    Actor *actor = controlled_actor;
    int heal[4] = { 48, 255, 0, 64 };
    int colour[4];
    unsigned char lerped[4];
    RwMatrix m;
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
        if (hud_flash_phase >= 0) {
            for (i = 0; i < 4; i++)
                colour[i] = heal[i];
        } else {
            hud_lerp_colour(fraction, hud_health_colour_full, hud_health_colour_low, 368, 1, 0, lerped);
            for (i = 0; i < 4; i++)
                colour[i] = lerped[i];
        }
        hud_fade_colour(368, colour, hud_flash_left + 1);
    } else {
        hud_lerp_colour(fraction, hud_health_colour_full, hud_health_colour_low, 368, 1, 1, 0);
    }
    for (i = 0; i < count; i++) {
        ui_model_render(&m, model_groups[368].clump, 1);
        m.pos.x = m.pos.x + 0.006f;
    }
}
