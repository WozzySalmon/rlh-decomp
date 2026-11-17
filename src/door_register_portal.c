/* door_register_portal 0x1e9b98: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 63 words, original 63;
 * 2026-11-17, r1599: what is left is the tail's order, the count increment against the section_b load, and the
 * key store against the global count store)
 * Registers a door's portal: finds the table entry with the same key and the same two sections (in either order) and,
 * when there is one, adds the door to the list of the slot after the last entry (verified from the code: it uses that
 * slot, not the match; probably a bug in the original); otherwise fills that new slot from the door's data block and
 * counts it. The search loop is written with a goto because the original's was not loop-optimised (its index multiply
 * and table address are redone every pass: no loop notes). The new slot's section_a is stored in both arms, as the
 * original does (verified from the words: the loop-exit path stores it in its jump's delay slot, the count<=0 path
 * just before the join).
 * The door reaches the function through a local (the original's daddu t6,a0,zero, and its data pointer is t6 + 360),
 * and the loop's key, section_a and index are pinned. The order of the new slot's eight stores at the end is shaping
 * only (they touch different fields), and the one written here is the one whose scheduling gives the original's
 * sequence. Left: the new slot's pointer (ours a2, the original t3), and with it the table base (ours t3, the original
 * t1) and the table entry's section_a (ours t1, the original a2), plus part of the tail's store order. */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void door_register_portal(Actor *door)
{
    register Actor *d asm("$14") = door;    /* nudge: the original copies the door to t6 and never reads a0 */
    DoorPortalData *data = (DoorPortalData *)(ACTOR_DATA(d));
    DoorPortal *slot;
    int key;
    register int a asm("$10");              /* nudge: the original keeps the door data's section_a in t2 */
    register int i asm("$8");               /* nudge: the original keeps the loop index in t0 */

    register int entry_a asm("$6");
    int tr;
    int sb;
    int one;
    int aa;
    int ab;

    slot = &door_portals[door_portal_count];
    i = 0;
    if (door_portal_count > 0) {
        key = data->key;
        asm("" : : "r"(data));   /* nudge */
        asm volatile("" ::: "$9");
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
        key = *(volatile int *)&data->key;
        a = *(volatile int *)&data->section_a;
        slot->section_a = a;
    }
    asm volatile("" ::: "$2");
    one = 1;
    tr = data->trigger;
    asm volatile("");   /* nudge: the trigger load stays above the count increment */
    door_portal_count = door_portal_count + 1;
    sb = data->section_b;
    slot->door_count = one;
    slot->section_b = sb;
    *(void **)&slot->doors[0] = (void *)d;   /* nudge: stored as a pointer word; the plain store costs 2 words */
    aa = data->alt_a;
    slot->alt_a = aa;
    slot->trigger = tr;
    *(void **)&slot->key = (void *)key;      /* nudge: as above */
    ab = data->alt_b;
    slot->alt_b = ab;
}
