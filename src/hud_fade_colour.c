/* hud_fade_colour 0x173468: moves the colour record of HUD object `object`
 * (+4..+7 of the record at colours[0]) one step of 1/steps of the way toward
 * `target` (four ints, RGBA), clamped to 0..255 (verified from the
 * disassembly; the role is inferred from the calls). Divides by `steps`
 * as the original does (a zero traps). */
#include "hud.h"
#include "system.h"

void hud_fade_colour(int object, int *target, int steps)
{
    int current[4];
    int next[4];
    unsigned char *colour;
    int i;

    memset(current, 0, 16);
    memset(next, 0, 16);
    colour = hud_object(object)->colours[0].colour;
    for (i = 0; i < 4; i++) {
        current[i] = colour[4 + i];
        next[i] = current[i] + (target[i] - current[i]) / steps;
    }
    for (i = 0; i < 4; i++) {
        if (next[i] < 0)
            next[i] = 0;
        if (next[i] >= 256)
            next[i] = 255;
    }
    colour[4] = next[0];
    colour[5] = next[1];
    colour[6] = next[2];
    colour[7] = next[3];
}
