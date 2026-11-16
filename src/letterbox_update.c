/* letterbox_update 0x1d0768: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Slides the letterbox amount by 1/30 per update (up to 0.5 while cinematic mode is 1, down to 0 while it is 2);
 * at 0 it ends the mode. */
#include "screenfx.h"
#include "camera_actor.h"
OWN(0x41061c, int cinematic_mode);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x410620, float letterbox_amount);   /* reached gp-relative in the original (own_fix.py) */

void letterbox_update(void)
{
    float t;

    if (cinematic_mode == 1) {
        t = letterbox_amount;
        if (t < 0.5f) {
            t += 0.033333335f;
            letterbox_amount = t;
        }
        if (0.5f < t)
            letterbox_amount = 0.5f;
    }
    if (cinematic_mode == 2) {
        t = letterbox_amount;
        if (0.0f < t) {
            t -= 0.033333335f;
            letterbox_amount = t;
        }
        if (t < 0.0f) {
            letterbox_amount = 0.0f;
            t = 0.0f;
        }
        if (t == 0.0f)
            cinematic_mode_set(0);
    }
}
