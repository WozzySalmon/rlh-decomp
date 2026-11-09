/* pad_wait_all_ports_settled 0x1ab8d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * For each of the two pad ports whose disabled flag is clear, waits until the port's state has settled (pad_wait_state_settled; the port's note; verified from the words). */
#include "input.h"

void pad_wait_all_ports_settled(void)
{
    int port;

    for (port = 0; port < 2; port++) {
        if (!pad_ports[port].disabled)
            pad_wait_state_settled(port);
    }
}
