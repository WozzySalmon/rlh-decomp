/* player_stick_magnitude 0x138d38: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * running flag is declared OWN (the original reaches it gp-relative) and the stick axes come through the pad port
 * record (pad_ports[0].extra[2/3], the base built once and the offsets in the loads), with the cap written as an
 * assignment to r instead of two returns).
 * The left stick's length capped at 1.0, 0
 * while running is disabled. */
#include "player.h"
#include "input.h"

OWN(0x40f734, int player_run_disabled);   /* the header's name; gp-relative here, so this file's own (verified) */

float player_stick_magnitude(void)
{
    PadPort *p;
    float x, y, r;

    if (player_run_disabled)
        return 0.0f;
    p = &pad_ports[0];
    x = *(float *)&p->extra[3];   /* the left stick's y and x, +0x1a4 and +0x1a0 (pad_input.h's pad_stick_left) */
    y = *(float *)&p->extra[2];
    r = vu0_sqrt(x * x + y * y);
    if (1.0f < r)
        r = 1.0f;
    return r;
}
