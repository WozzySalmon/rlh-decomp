/* door_portals_clear 0x1e9b68: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the door portal table (0x1100 bytes at 0x3c5fe0) and its count (verified). */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void door_portals_clear(void)
{
    memset(door_portals, 0, 0x1100);
    door_portal_count = 0;
}
