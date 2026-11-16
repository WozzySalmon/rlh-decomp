/* set_room_ambient 0x1e9fd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Keeps a copy of the room ambient record and, when the file's world light word
 * (extra_world_light, gp-relative here: the original defined it in this file) is nonzero, gives every one of the 30
 * world sections that has a world the ambient light: colour and intensity from the record, the flag from bit 2 of the
 * record's flags (verified from the code; roles inferred). */
#include "light.h"

OWN(0x410954, void *extra_world_light);

void set_room_ambient(RoomAmbient *record)
{
    int i;
    int swap;

    room_ambient = *record;
    if (extra_world_light) {
        swap = record->flags & 2;
        for (i = 0; i < 30; i++) {
            if (world_sections[i].world)
                section_set_ambient_light(world_sections[i].world, swap, room_ambient.colour, room_ambient.intensity);
        }
    }
}
