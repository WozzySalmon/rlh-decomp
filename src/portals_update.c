/* portals_update 0x1e94c8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * For each registered door portal, reads its trigger and swaps the two sections it
 * joins: the set trigger flags the portal's own pair SECTION_SWAPPED (hidden by a portal swap) unless that section is
 * also the alternate pair's; the alternate pair is cleared (verified from the code; the roles of the pairs are inferred). */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void portals_update(void)
{
    int i;

    for (i = 0; i < door_portal_count; i++) {
        int a, b, c, d;

        if (trigger_get(door_portals[i].trigger)) {
            c = door_portals[i].alt_a;
            d = door_portals[i].alt_b;
            a = door_portals[i].section_a;
            b = door_portals[i].section_b;
        } else {
            c = door_portals[i].section_a;
            d = door_portals[i].section_b;
            a = door_portals[i].alt_a;
            b = door_portals[i].alt_b;
        }
        if (a != -1 && a != c)
            world_sections[a].flags |= SECTION_SWAPPED;
        if (b != -1 && b != d)
            world_sections[b].flags |= SECTION_SWAPPED;
        if (c != -1)
            world_sections[c].flags &= ~SECTION_SWAPPED;
        if (d != -1)
            world_sections[d].flags &= ~SECTION_SWAPPED;
    }
}
