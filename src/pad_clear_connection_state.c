/* pad_clear_connection_state 0x1ab5b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/pad_clear_connection_state.c)).
 * Zeroes a port's four connection words (+0x164..+0x170; verified). */
#include "input.h"

void pad_clear_connection_state(int port)
{
    PadPort *p;   /* nudge: never used, but without it the code differs */

    do {   /* nudge: the address built again for each store, three in a block of their own: the original's order */
        (&pad_ports[port])->connection[3] = 0;
        (&pad_ports[port])->connection[0] = 0;
        (&pad_ports[port])->connection[1] = 0;
    } while (0);
    (&pad_ports[port])->connection[2] = 0;
}
