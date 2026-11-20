/* door_register_portal 0x1e9b98: UNCHECKED (match_check.py: NO MATCH, 47 words differ, ours 63 words, original 63;
 * the door, the section, the index, the entry and the 1 sit in other registers, and the key, trigger and section
 * loads are scheduled in another order; 2026-11-20: was a forced match, its five register pins and five empty asms
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: a $5 clobber keeps the count in a1, and a
 * tied asm on the constant pinned to v1 puts the trigger load and count increment in the original order.
 * Registers a door's portal: finds the table entry with the same key and the same two sections (in either order) and,
 * when there is one, adds the door to the list of the slot after the last entry (verified from the code: it uses that
 * slot, not the match; probably a bug in the original); otherwise fills that new slot from the door's data block and
 * counts it. The search loop is written with a goto because the original's was not loop-optimised (its index multiply
 * and table address are redone every pass: no loop notes). The new slot's section_a is stored in both arms, as the
 * original does (verified from the words: the loop-exit path stores it in its jump's delay slot, the count<=0 path
 * just before the join).
 * The door reaches the function through a local (the original's daddu t6,a0,zero, and its data pointer is t6 + 360),
 * and the loop's key, section_a and index are pinned. The constant 1 is pinned to the register the original uses.
 * One $5 clobber after the constant keeps the count in a1; the tied asm on the constant makes the
 * trigger load issue before the section_b load and the count increment before both. The key store keeps its pointer
 * spelling because the plain spelling changes the tail's store order. */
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

    slot = &door_portals[door_portal_count];
    i = 0;
    if (door_portal_count > 0) {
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
        if (i < door_portal_count)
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
    *(void **)&slot->key = (void *)key;      /* nudge: as above */
    slot->section_b = sb;
    slot->doors[0] = d;
    aa = data->alt_a;
    slot->trigger = tr;
    slot->alt_a = aa;
    ab = data->alt_b;
    door_portal_count = door_portal_count + 1;
    slot->alt_b = ab;
}
