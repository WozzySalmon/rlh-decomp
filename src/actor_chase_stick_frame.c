/* actor_chase_stick_frame 0x194c50: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The address of the stick frame the
 * camera and the chase run share. */
#include "chase.h"

StickFrame *actor_chase_stick_frame(void)
{
    return &stick_frames[0];
}
