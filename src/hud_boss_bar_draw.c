/* hud_boss_bar_draw 0x16fc88: the boss health bar, only while the game sub-mode is 0 or below: the frame model, then one segment
 * (the health bar model, 367, recoloured by hud_lerp_colour between two HUD colours by the health fraction) per 1/25 of the
 * boss's full health, rounded up; and, when a second actor is set, a second row of segments (its +0x194 over +0x180, times 25,
 * rounded) (verified from the disassembly). The second actor's global is declared an int in creature.h (boss_bar_max); it is
 * an actor pointer here (verified). */
#include "ui_draw.h"
#include "creature.h"
#include "actor.h"

void hud_boss_bar_draw(void)
{
    RwMatrix place;
    unsigned char from[4];
    unsigned char to[4];
    float fraction, segments;
    int count;
    char *other;
    int i;

    if (game_sub_mode > 0)
        return;
    for (i = 0; i < 4; i++) {
        from[i] = hud_health_colour_full[i];
        to[i] = hud_health_colour_low[i];
    }
    {
        float health = (float)ACTOR_HEALTH(boss_bar_actor);
        float full = (float)ACTOR_ARMOR(boss_bar_actor)->max_health;

        fraction = health / full;
        segments = health / (full / 25.0f);
    }
    count = (int)segments;
    if ((float)count < segments)
        count++;
    ui_camera_begin(0, 0, 0, 1, 1);
    matrix_identity(&place);
    place.pos.x = -0.3f;
    place.pos.z = -0.44f;
    hud_lerp_colour(fraction, from, to, 367, 0, 1, 0);
    ui_model_render(&place, MODEL_CLUMP(339), 1);
    place.pos.x = -0.21f;
    place.pos.y = -0.19f;
    if (count > 0) {
        do {
            place.pos.x += 0.006f;
            count--;
            ui_model_render(&place, MODEL_CLUMP(367), 1);
        } while (count != 0);
    }
    other = (char *)boss_bar_max;
    if (other != 0) {
        place.pos.x = -0.21f;
        place.pos.y = -0.16f;
        count = (int)((float)*(int *)(other + 0x194) / (float)*(int *)(other + 0x180) * 25.0f + 0.5f);
        if (count > 0) {
            do {
                place.pos.x += 0.006f;
                count--;
                ui_model_render(&place, MODEL_CLUMP(367), 1);
            } while (count != 0);
        }
    }
    hud_end();
}
