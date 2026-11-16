/* door_register_portal 0x1e9b98: UNCHECKED (match_check.py: NO MATCH, 56 words differ, ours 62 words, original 63;
 * the same instruction sequence once the section_a store sits in both arms as the original's does, but the
 * original copies the door into t6 (ours leaves it in a0, one word fewer than the original) and its slot (t3),
 * count copy (t5), loop index (t0) and second section (t2) registers differ).
 * Registers a door's portal: finds the table entry with the same key and the same two sections (in either order) and,
 * when there is one, adds the door to the list of the slot after the last entry (verified from the code: it uses that
 * slot, not the match; probably a bug in the original); otherwise fills that new slot from the door's data block and
 * counts it. The search loop is written with a goto because the original's was not loop-optimised (its index multiply
 * and table address are redone every pass: no loop notes). The new slot's section_a is stored in both arms, as the
 * original does (verified from the words: the loop-exit path stores it in its jump's delay slot, the count<=0 path
 * just before the join). */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void door_register_portal(Actor *door)
{
    DoorPortalData *data = (DoorPortalData *)(ACTOR_DATA(door));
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
        slot->section_a = a;
    } else {
        key = data->key;
        a = data->section_a;
        slot->section_a = a;
    }
    slot->door_count = 1;
    slot->section_b = data->section_b;
    slot->key = key;
    slot->trigger = data->trigger;
    slot->alt_a = data->alt_a;
    slot->doors[0] = door;
    door_portal_count = door_portal_count + 1;
    slot->alt_b = data->alt_b;
}
