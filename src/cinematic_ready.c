/* cinematic_ready 0x1d0968: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: one
 * && chain of the six tests; it was a forced match before, with a register pin and two empty asms).
 * 1 only in cinematic mode 1 with the letterbox fully in, no fade, no chase-camera frame
 * and no struggle running. */
#include "screenfx.h"
#include "scene_mgr.h"   /* scene_mgr_current: a struggle (a bars scene) is running */

OWN(0x41061c, int cinematic_mode);          /* screenfx.h names it */
OWN(0x410620, float letterbox_amount);

int cinematic_ready(void)
{
    return cinematic_mode == 1 && letterbox_amount == 0.5f && fade_time_left == 0.0f && fade_out == 0
        && stick_frame_side == 0 && scene_mgr_current == 0;
}
