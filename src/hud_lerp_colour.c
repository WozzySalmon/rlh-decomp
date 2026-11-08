/* hud_lerp_colour 0x173198: eases an RGBA colour `from` toward `to` by
 * `amount`, clamps each channel to 0..255, can pulse the alpha for a small
 * positive amount, then stores the result in `out` and/or the colour record
 * of HUD object `object` (+4..+7 of the record at colours[0]) (verified
 * from the disassembly; the roles are inferred from the calls). */
#include "hud.h"

void hud_lerp_colour(float amount, unsigned char *from, unsigned char *to, int object, int pulse, int update_sprite, unsigned char *out)
{
    int v[4];
    int i;

    for (i = 0; i < 4; i++)
        v[i] = from[i] + (int)(amount * (float)(to[i] - from[i]));
    for (i = 0; i < 4; i++) {
        if (v[i] < 0)
            v[i] = 0;
        if (v[i] >= 256)
            v[i] = 255;
    }
    if (0.0f < amount) {
        if ((unsigned int)(hud_pulse_phase - 1) >= 12)
            hud_pulse_step = -hud_pulse_step;
        if (amount < 0.33f && pulse) {
            int phase = hud_pulse_phase;   /* the alpha takes the phase from before the step (verified: swap check) */

            hud_pulse_phase = phase + hud_pulse_step;
            v[3] = 255 - phase * 8;
        }
    }
    if (out) {
        out[0] = v[0];
        out[1] = v[1];
        out[2] = v[2];
        out[3] = v[3];
    }
    if (update_sprite) {
        unsigned char *colour = hud_object(object)->colours[0].colour;

        if (colour) {
            colour[4] = v[0];
            colour[5] = v[1];
            colour[6] = v[2];
            colour[7] = v[3];
        }
    }
}
