/* door_register_portal 0x1e9b98: UNCHECKED (match_check.py: NO MATCH, 58 words differ, ours 62 words, original 63; the same instruction sequence, but the original keeps the door in t6 and the second section in a0 where ours uses other registers, and copies the count to t5). Registers a door's portal: finds the table entry with the same key and the
 * same two sections (in either order) and, when there is one, adds the door to the list of the slot after the last
 * entry (verified from the code: it uses that slot, not the match; probably a bug in the original); otherwise fills
 * that new slot from the door's data block and counts it. The search loop is written with a goto because the
 * original's was not loop-optimised (its index multiply and table address are redone every pass: no loop notes). */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void door_register_portal(Actor *door)
{
    DoorPortalData *data = (DoorPortalData *)((char *)door + 0x168);
    DoorPortal *slot = &door_portals[door_portal_count];
    int key;
    int a;
    int i;

    i = 0;
    if (door_portal_count > 0) {
        key = data->key;
        a = data->section_a;
    next:
        if (door_portals[i].key == key
            && ((door_portals[i].section_a == a && door_portals[i].section_b == data->section_b)
                || (door_portals[i].section_a == data->section_b && door_portals[i].section_b == a))) {
            slot->doors[slot->door_count++] = door;
            return;
        }
        i++;
        if (i < door_portal_count)
            goto next;
    } else {
        key = data->key;
        a = data->section_a;
    }
    slot->section_a = a;
    slot->door_count = 1;
    slot->section_b = data->section_b;
    slot->key = key;
    slot->trigger = data->trigger;
    slot->alt_a = data->alt_a;
    slot->doors[0] = door;
    door_portal_count = door_portal_count + 1;
    slot->alt_b = data->alt_b;
}
