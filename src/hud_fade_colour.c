/* hud_fade_colour 0x173468: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the final byte stores
 * index a function-level int *np = next with four channel-number variables n0..n3, which makes cc1 keep one
 * address register per channel).
 * Moves the colour record of HUD object `object`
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
    MenuModel *model;
    int i, n0, n1, n2, n3;
    int *np;

    /* The four channel numbers and the work-array pointer are variables in the original:
     * the final byte loads use one address register per channel, not folded stack offsets. */
    n0 = 0;
    n1 = 1;
    n2 = 2;
    n3 = 3;
    memset(current, 0, 16);
    memset(next, 0, 16);
    np = next;
    model = hud_object(object);
    current[0] = model->colours[0].colour[4];
    current[1] = model->colours[0].colour[5];
    current[2] = model->colours[0].colour[6];
    current[3] = model->colours[0].colour[7];
    next[0] = current[0] + (target[0] - current[0]) / steps;
    next[1] = current[1] + (target[1] - current[1]) / steps;
    next[2] = current[2] + (target[2] - current[2]) / steps;
    next[3] = current[3] + (target[3] - current[3]) / steps;
    for (i = 0; i < 4; i++) {
        if (next[i] < 0)
            next[i] = 0;
        if (next[i] >= 256)
            next[i] = 255;
    }
    {
        model->colours[0].colour[4] = *(unsigned char *)&np[n0];
        model->colours[0].colour[5] = *(unsigned char *)&np[n1];
        model->colours[0].colour[6] = *(unsigned char *)&np[n2];
        model->colours[0].colour[7] = *(unsigned char *)&np[n3];
    }
}
