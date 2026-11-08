/* stick_set 0x1ace90: matching trial (CLOSE 2-of-25 differ: sll/addiu order, 2026-11-08). Stores a port's stick x/y as truncated ints (+0x120/+0x124) and their dead-zoned float values (+0x1a0/+0x1a4). */
#include "input.h"

void stick_set(int port, float x, float y)
{
    PadPort *p = &pad_ports[port];
    int ix = (int)x;
    int iy = (int)y;

    p->analog[2] = ix;
    p->analog[3] = iy;
    *(float *)&p->extra[2] = stick_axis_value(ix);
    *(float *)&p->extra[3] = stick_axis_value(iy);
}
