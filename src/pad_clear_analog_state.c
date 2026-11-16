/* pad_clear_analog_state 0x1ab550: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * twenty stores are written out one by one (no loops), with analog[15] last so the scheduler puts it first).
 * Zeroes a port's twenty analog, pressure and rumble state words (+0x118..+0x154 and +0x198..+0x1a4; verified). */
#include "input.h"

void pad_clear_analog_state(int port)
{
    PadPort *p = &pad_ports[port];

    /* The original has twenty straight stores, not loops (verified: its words). This compiler's scheduler moves the
     * last store written to the front, so analog[15] is written last to come out first, as the original has it
     * (inferred from the output; the source order of the original is unknown). */
    p->analog[2] = 0;
    p->analog[3] = 0;
    p->analog[0] = 0;
    p->analog[1] = 0;
    p->extra[2] = 0;
    p->extra[3] = 0;
    p->extra[0] = 0;
    p->extra[1] = 0;
    p->analog[4] = 0;
    p->analog[5] = 0;
    p->analog[6] = 0;
    p->analog[7] = 0;
    p->analog[8] = 0;
    p->analog[9] = 0;
    p->analog[10] = 0;
    p->analog[11] = 0;
    p->analog[12] = 0;
    p->analog[13] = 0;
    p->analog[14] = 0;
    p->analog[15] = 0;
}
