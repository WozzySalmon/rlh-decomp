/* hud_lerp_colour 0x173198: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the source
 * colours are copied into the two int arrays the original writes to the stack, the four channel numbers are
 * variables (its reads are sll/addu off the work array's base), the pulse sets the alpha before storing the
 * stepped phase, the pulse state is this file's OWN data, and the original's dead float-to-double conversion is
 * kept as its own statement).
 * Eases an RGBA colour `from` toward `to` by
 * `amount`, clamps each channel to 0..255, can pulse the alpha for a small
 * positive amount, then stores the result in `out` and/or the colour record
 * of HUD object `object` (+4..+7 of the record at colours[0]) (verified
 * from the words; the roles are inferred from the calls).
 *
 * Three things the original's words show that the roles don't: it converts
 * `amount` to a double and drops the result (a dead conversion in its
 * source, kept here because the call is in the words), it copies both
 * source colours into int arrays and reads them back from there, and it
 * keeps each channel's number in a variable: its reads of the work array
 * are `sll`/`addu` off its base, not folded offsets, and the two numbers
 * used in more than one block live in callee-saved registers. */
#include "hud.h"
#include "system.h"

/* The pulse state is this file's own gp-relative data (scripts/own_fix.py). */
OWN(0x40feac, int hud_pulse_phase);
OWN(0x40feb0, int hud_pulse_step);

void hud_lerp_colour(float amount, unsigned char *from, unsigned char *to, int object, int pulse, int update_sprite, unsigned char *out)
{
    int a[4];
    int b[4];
    int v[4];
    int i, n0, n1, n2, n3;

    fptodp(amount);   /* dead in the original: the result is never read (verified from the words) */
    n0 = 0;           /* the channel numbers, in variables as the original has them (see above) */
    n1 = 1;
    n2 = 2;
    n3 = 3;
    a[0] = from[0];
    a[1] = from[1];
    a[2] = from[2];
    a[3] = from[3];
    b[0] = to[0];
    b[1] = to[1];
    b[2] = to[2];
    b[3] = to[3];
    v[0] = a[0] + (int)(amount * (float)(b[0] - a[0]));
    v[1] = a[1] + (int)(amount * (float)(b[1] - a[1]));
    v[2] = a[2] + (int)(amount * (float)(b[2] - a[2]));
    v[3] = a[3] + (int)(amount * (float)(b[3] - a[3]));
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

            v[n3] = 255 - phase * 8;
            hud_pulse_phase = phase + hud_pulse_step;
        }
    }
    if (out) {
        out[n0] = v[n0];
        out[n1] = v[n1];
        out[n2] = v[n2];
        out[n3] = v[n3];
    }
    if (update_sprite) {
        MenuModel *obj = hud_object(object);

        if (obj->colours[0].colour) {
            obj->colours[0].colour[4] = v[n0];
            obj->colours[0].colour[5] = v[n1];
            obj->colours[0].colour[6] = v[n2];
            obj->colours[0].colour[7] = v[n3];
        }
    }
}
