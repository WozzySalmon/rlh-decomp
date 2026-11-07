/* shrapnel_init 0x1d4a18: starts a shrapnel piece. The trail's colour range
 * runs from the base colour, each channel times a brightness (1, or the
 * actor's tone_a + tone_b when it has a model, clamped to 0..1) with alpha
 * 128, to the same colour with alpha 0; the trail is allocated for
 * rate * 30 * min(life, trail_cap) particles, and its handle kept
 * (verified). */
#include "shrapnel.h"
#include "ammo.h"
#include "system.h"

void shrapnel_init(Actor *actor)
{
    ShrapnelData *d = SHRAPNEL(actor);
    unsigned char first[4], last[4];
    float count, brightness;
    unsigned int colour;
    int length, red, green, blue;

    count = (float)(d->trail_rate * 30);
    if (d->life < d->trail_cap)
        count = count * d->life;
    else
        count = count * d->trail_cap;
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

    memset(first, 0, 4);
    first[0] = red;
    first[1] = green;
    first[2] = blue;
    first[3] = 128;
    memset(last, 0, 4);
    last[0] = red;
    last[1] = green;
    last[2] = blue;
    particle_set_colour_range(first, last);
    d->trail = particle_trail_alloc(length, d->life, -d->fade / d->life);
}
