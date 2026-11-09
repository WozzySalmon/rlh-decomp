/* pad_close_all_ports 0x1ac7f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Closes (scePadPortClose, slot 0) each of the two pad ports whose disabled flag is clear (the port's note; verified from the words). */
#include "input.h"

void pad_close_all_ports(void)
{
    int port;

    for (port = 0; port < 2; port++) {
        if (!pad_ports[port].disabled)
            scePadPortClose(port, 0);
    }
}
