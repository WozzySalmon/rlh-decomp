/* pad_clear_analog_state 0x1ab550: zeroes a port's twenty analog, pressure and rumble state words (+0x118..+0x154 and +0x198..+0x1a4; verified). */
#include "input.h"

void pad_clear_analog_state(int port)
{
    PadPort *p = &pad_ports[port];
    int i;

    for (i = 0; i < 16; i++)
        p->analog[i] = 0;
    for (i = 0; i < 4; i++)
        p->extra[i] = 0;
}
