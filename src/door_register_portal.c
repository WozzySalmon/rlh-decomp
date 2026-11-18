/* door_register_portal 0x1e9b98: byte for byte the original's (match_check.py: MATCH, 2026-11-17, a $5 clobber
 * keeps the count in a1, and a tied asm on the constant with the constant and trigger pinned to v1/a0 puts the
 * trigger load and count increment in the original order).
 * Registers a door's portal: finds the table entry with the same key and the same two sections (in either order) and,
 * when there is one, adds the door to the list of the slot after the last entry (verified from the code: it uses that
 * slot, not the match; probably a bug in the original); otherwise fills that new slot from the door's data block and
 * counts it. The search loop is written with a goto because the original's was not loop-optimised (its index multiply
 * and table address are redone every pass: no loop notes). The new slot's section_a is stored in both arms, as the
 * original does (verified from the words: the loop-exit path stores it in its jump's delay slot, the count<=0 path
 * just before the join).
 * The door reaches the function through a local (the original's daddu t6,a0,zero, and its data pointer is t6 + 360),
 * and the loop's key, section_a and index are pinned. The constant 1 and the trigger load are pinned to the registers
 * the original uses. One $5 clobber after the constant keeps the count in a1; the tied asm on the constant makes the
 * trigger load issue before the section_b load and the count increment before both. The key store keeps its pointer
 * spelling because the plain spelling changes the tail's store order. */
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
    register int tr asm("$4");    /* nudge: the original keeps the trigger in a0 */
    int sb;
    register int one asm("$3");    /* nudge: the original keeps the constant 1 in v1 */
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
        key = data->key;
        asm("" : : "r"(key));   /* nudge: keep the key load before the section_a load */
        a = data->section_a;
        slot->section_a = a;
    }
    one = 1;
    asm volatile("" ::: "$5");    /* nudge: keep the count pseudo in a1 after the store moves to the tail */
    tr = data->trigger;
    asm("" : "=r"(one) : "0"(one), "r"(tr));    /* nudge: put the trigger load first and the increment before the section_b load */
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
