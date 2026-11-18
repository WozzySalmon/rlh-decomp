/* cinematic_ready 0x1d0968: byte for byte the original's (match_check.py: MATCH, 2026-11-17, pinning the first
 * read in v1 and tying it through an empty asm stops cse replacing it with the constant 1; a second empty asm on
 * the result stops combine folding the tail into one movz, giving the original's copy plus movn).
 * 1 only in cinematic mode 1 with the letterbox fully in, no fade, no chase-camera frame
 * and no struggle running. */
#include "screenfx.h"
#include "scene_mgr.h"   /* scene_mgr_current: a struggle (a bars scene) is running */

OWN(0x41061c, int cinematic_mode);          /* screenfx.h names it */
OWN(0x410620, float letterbox_amount);

int cinematic_ready(void)
{
    register int mode asm("$3");   /* nudge: the original keeps the first read in v1 */
    int r;
    mode = cinematic_mode;
    asm volatile("" : "=r"(mode) : "0"(mode));   /* nudge: keep the read's value out of cse's equivalence table */
    r = 0;
    if (mode == 1 && letterbox_amount == 0.5f && fade_time_left == 0.0f
        && fade_out == 0 && stick_frame_side == 0) {
        int scene = scene_mgr_current;
        r = mode;
        asm volatile("" : "=r"(r) : "0"(r));   /* nudge: hide the earlier zero from combine */
        if (scene)
            r = 0;
    }
    return r;
}
