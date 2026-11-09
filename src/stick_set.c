/* stick_set 0x1ace90: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores a port's stick x/y as truncated ints (+0x120/+0x124) and their dead-zoned float values (+0x1a0/+0x1a4) (verified from the words; from the matching trial). */
#include "input.h"

void stick_set(int port, float x, float y)
{
    PadPort *base = pad_ports;
    int ix = (int)x;
    int iy = (int)y;
    PadPort *p = base + port;

    p->analog[2] = ix;
    p->analog[3] = iy;
    *(float *)&p->extra[2] = stick_axis_value(ix);
    *(float *)&p->extra[3] = stick_axis_value(iy);
}
