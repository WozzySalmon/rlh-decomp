/* pad_clear_connection_state 0x1ab5b8: zeroes a port's four connection words (+0x164..+0x170; verified). */
#include "input.h"

void pad_clear_connection_state(int port)
{
    PadPort *p = &pad_ports[port];

    p->connection[3] = 0;
    p->connection[0] = 0;
    p->connection[1] = 0;
    p->connection[2] = 0;
}
