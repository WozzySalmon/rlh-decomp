/* hud_boss_bar_draw 0x16fc88: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the colour
 * globals are AT_ABS and the colour copies are RwRGBA, batch r592).
 * The boss health bar, only while the game sub-mode is 0 or below: the frame model, then one segment
 * (the health bar model, 367, recoloured by hud_lerp_colour between two HUD colours by the health fraction) per 1/25 of the
 * boss's full health, rounded up; and, when a second actor is set, a second row of segments (its +0x194 over +0x180, times 25,
 * rounded) (verified from the disassembly). The second actor's global is declared an int in creature.h (boss_bar_max); it is
 * an actor pointer here (verified). */
/* Shape notes (matching): the two colours are 4-byte RwRGBA copies (lwl/lwr + swl/swr), and their addresses must be
 * built apart rather than through a macro, so hud_health_colour_full/_low have to be AT_ABS; boss_bar_actor and
 * boss_bar_max are this file's own gp-relative data (OWN); the second actor's two words are read off one ACTOR_DATA
 * base (+0x18 and +0x2c of it); its count goes through a temporary (n) before the loop counter, which is the
 * original's v1 then s0; and the call's argument order is the original's (from, to, amount, ...), through the cast
 * below because hud.h declares the float first. */
#include "ui_draw.h"
#include "creature.h"
#include "actor.h"

/* The original's argument moves put the two colour addresses (a0, a1) before the float (f12), so its parameter
 * order is (from, to, amount, ...); hud.h declares the float first, so the call goes through this cast to get the
 * original's order without changing the header (audio_sliders_draw does the same). */
typedef void (*LerpColourFn)(unsigned char *from, unsigned char *to, float amount, int object, int pulse, int update_sprite, unsigned char *out);

OWN(0x40fd94, Actor *boss_bar_actor);   /* creature.h names it; the original reaches it gp-relative, so it is this file's own */
OWN(0x40fd98, int boss_bar_max);        /* creature.h names it */

void hud_boss_bar_draw(void)
{
    RwMatrix place;
    RwRGBA from;
    RwRGBA to;
    float fraction, segments;
    int count;
    Actor *other;

    if (game_sub_mode > 0)
        return;
    from = *(RwRGBA *)hud_health_colour_full;
    to = *(RwRGBA *)hud_health_colour_low;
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
    ((LerpColourFn)hud_lerp_colour)((unsigned char *)&from, (unsigned char *)&to, fraction, 367, 0, 1, 0);
    ui_model_render(&place, MODEL_CLUMP(339), 1);
    place.pos.x = -0.21f;
    place.pos.y = -0.19f;
    if (count > 0) {
        do {
            place.pos.x += 0.006f;
            ui_model_render(&place, MODEL_CLUMP(367), 1);
            count--;
        } while (count != 0);
    }
    other = (Actor *)boss_bar_max;
    if (other != 0) {
        char *d = ACTOR_DATA(other);   /* the kind's own record: +0x18 its maximum health, +0x2c its health */
        int n;                         /* the original converts into v1, tests it, then copies it into the loop counter */

        place.pos.x = -0.21f;
        place.pos.y = -0.16f;
        n = (int)((float)*(int *)(d + 0x2c) / (float)*(int *)(d + 0x18) * 25.0f + 0.5f);
        if (n > 0) {
            count = n;
            do {
                place.pos.x += 0.006f;
                ui_model_render(&place, MODEL_CLUMP(367), 1);
                count--;
            } while (count != 0);
        }
    }
    hud_end();
}
