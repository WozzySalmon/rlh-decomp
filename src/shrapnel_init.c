/* shrapnel_init 0x1d4a18: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the colours are
 * 4-byte structs (each built in a temporary, then copied whole) and memset gets its size from a named local so it
 * stays a call).
 * Starts a shrapnel piece. The trail's colour range
 * runs from the base colour, each channel times a brightness (1, or the
 * actor's tone_a + tone_b when it has a model, clamped to 0..1) with alpha
 * 128, to the same colour with alpha 0; the trail is allocated for
 * rate * 30 * min(life, time_left) particles, and its handle kept
 * (verified). */
#include "shrapnel.h"
#include "ammo.h"
#include "system.h"

/* a colour as four bytes (r, g, b, a); copied whole like the original (verified) */
typedef struct ShrapnelColour {
    unsigned char c[4];
} ShrapnelColour;

void shrapnel_init(Actor *actor)
{
    ShrapnelData *d = SHRAPNEL(actor);
    ShrapnelColour first, t1, last, t2;
    float count, brightness;
    unsigned int colour;
    int length, red, green, blue;
    int four = 4;   /* a named size keeps the memset calls (a constant 4 would be inlined) */

    count = (float)(d->trail_rate * 30);
    if (d->trail_life < d->time_left)
        count = count * d->trail_life;
    else
        count = count * d->time_left;
    length = (int)count;

    brightness = 1.0f;
    if (actor->model)
        brightness = actor->tone_a + actor->tone_b;
    if (brightness < 0.0f)
        brightness = 0.0f;
    else if (1.0f < brightness)
        brightness = 1.0f;

    colour = d->colour;
    red = (int)((float)(colour & 0xff) * brightness);
    green = (int)((float)((colour & 0xff00) >> 8) * brightness);
    blue = (int)((float)((colour & 0xff0000) >> 16) * brightness);

    memset(t1.c, 0, four);
    t1.c[0] = red;
    t1.c[1] = green;
    t1.c[2] = blue;
    t1.c[3] = 128;
    first = t1;
    memset(t2.c, 0, four);
    t2.c[0] = red;
    t2.c[1] = green;
    t2.c[2] = blue;
    last = t2;
    particle_set_colour_range(first.c, last.c);
    d->trail = particle_trail_alloc(length, d->trail_life, -d->trail_size / d->trail_life);
}
