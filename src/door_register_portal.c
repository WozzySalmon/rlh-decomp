/* door_register_portal 0x1e9b98: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Registers a door's portal: finds the table entry with the same key and the same two sections (in either order) and,
 * when there is one, adds the door to the list of the slot after the last entry (verified from the code: it uses that
 * slot, not the match; probably a bug in the original); otherwise fills that new slot from the door's data block and
 * counts it. */
#include "portal.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

/* nudge: viewing data->key and data->trigger as pointers lets GCSE hoist
 * data->key into the count <= 0 path and keeps the trigger load before the
 * count increment without touching shared portal.h. */
typedef struct DoorPortalDataView {
    char unknown_00[0x04];       /* +0x00 DoorData's model word; the portal does not read it (verified) */
    int section_a;
    char unknown_08[0x14];       /* +0x08..+0x1b DoorData's words 2 to 6; the portal does not read them (verified) */
    void *key;
    char unknown_20[0x18];       /* +0x20..+0x37 DoorData's lock_flag to close_sound; the portal does not read them
                                  * (verified) */
    int section_b;
    char unknown_3c[0x14];       /* +0x3c..+0x4f DoorData's linked_door to keypad_code; the portal does not read them
                                  * (verified) */
    void *trigger;
    int alt_a;
    int alt_b;
} DoorPortalDataView;

void door_register_portal(Actor *door)
{
    DoorPortalDataView *data = (DoorPortalDataView *)(ACTOR_DATA(door));
    DoorPortal *slot = &door_portals[door_portal_count];
    int i;
    int sb, aa, ab;
    void *tr;

    for (i = 0; i < door_portal_count; i++) {
        if (door_portals[i].key == (int)data->key) {
            if ((door_portals[i].section_a == data->section_a && door_portals[i].section_b == data->section_b)
                || (door_portals[i].section_a == data->section_b && door_portals[i].section_b == data->section_a)) {
                slot->doors[slot->door_count++] = door;
                return;
            }
        }
    }
    /* nudge: named locals and the int-view store for doors[0] keep the tail's
     * load and store order matching the original. */
    slot->section_a = data->section_a;
    tr = data->trigger;
    sb = data->section_b;
    slot->door_count = 1;
    slot->section_b = sb;
    slot->key = (int)data->key;
    aa = data->alt_a;
    slot->trigger = (int)tr;
    slot->alt_a = aa;
    *(int *)&slot->doors[0] = (int)door;
    ab = data->alt_b;
    door_portal_count++;
    slot->alt_b = ab;
}
