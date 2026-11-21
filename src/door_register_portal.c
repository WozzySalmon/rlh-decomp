/* door_register_portal 0x1e9b98: UNCHECKED (match_check.py: NO MATCH, 38 words differ, ours 63 words, original 63;
 * the loop index, count copy, slot and section registers differ, with the table base in t8 where the original has
 * t7, and part of the tail's load order).
 * Registers a door's portal: finds the table entry with the same key and the same two sections (in either order) and,
 * when there is one, adds the door to the list of the slot after the last entry (verified from the code: it uses that
 * slot, not the match; probably a bug in the original); otherwise fills that new slot from the door's data block and
 * counts it. The search loop is written with a goto because the original's was not loop-optimised (its index multiply
 * and table address are redone every pass: no loop notes). The new slot's section_a is stored in both arms, as the
 * original does (verified from the words: the loop-exit path stores it in its jump's delay slot, the count<=0 path
 * just before the join).
 * The count is held in a local so the door copy reaches the register the original keeps it in, and a second copy
 * with a wider type keeps a separate value for the loop bound (the original's count copy). The key store keeps its
 * pointer spelling because the plain spelling changes the tail's store order.
 */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void door_register_portal(Actor *door)
{
    Actor *d = door;
    DoorPortalData *data = (DoorPortalData *)(ACTOR_DATA(d));
    DoorPortal *slot;
    int key;
    int a;
    int i;

    int entry_a;
    int tr;
    int sb;
    int one;
    int aa;
    int ab;
    int count;
    long limit;

    count = door_portal_count;
    limit = door_portal_count;
    slot = &door_portals[count];
    i = 0;
    if (count > 0) {
        key = data->key;
        a = data->section_a;
    next:
        if (door_portals[i].key == key
            && (((entry_a = door_portals[i].section_a) == a && door_portals[i].section_b == data->section_b)
                || (entry_a == data->section_b && door_portals[i].section_b == a))) {
            slot->doors[slot->door_count++] = d;
            return;
        }
        i++;
        if (i < limit)
            goto next;
        slot->section_a = a;
    } else {
        key = data->key;
        a = data->section_a;
        slot->section_a = a;
    }
    one = 1;
    tr = data->trigger;
    sb = data->section_b;
    slot->door_count = one;
    *(void **)&slot->key = (void *)key;
    slot->section_b = sb;
    slot->doors[0] = d;
    aa = data->alt_a;
    slot->trigger = tr;
    slot->alt_a = aa;
    ab = data->alt_b;
    door_portal_count = count + 1;
    slot->alt_b = ab;
}
