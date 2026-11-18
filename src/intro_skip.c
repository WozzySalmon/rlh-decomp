/* intro_skip 0x100130: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; the export's range runs 3
 * words further: an alignment nop and the empty routine at 0x100160, not this function).
 * When pad bit 0x40 is pressed, restarts the frame counter and jumps the intro
 * to image 5 (verified: disassembly; the port's note calls it the last intro image: inferred). */
#include "intro.h"

void intro_skip(void)
{
    if (pad_pressed & 0x40) {
        state_frame_counter = 0;
        intro_image = 5;
    }
}

/* intro_nothing 0x100160 (no export entry: in intro_skip's range): an empty routine; gamestate4a_cb2 tail-calls
 * it (verified: jr ra). */
void intro_nothing(void)
{
}
