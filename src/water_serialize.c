/* water_serialize 0x1e51b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, p and the copy of
 * buffer it starts from are pinned to s2/s4 and the grid address to v0, the allocator's choice being the other way
 * round).
 * Saves or loads a water actor: the actor base, then its state word (+0x1cc); on load, state 2 (down) clears the
 * level of its grid. Returns the bytes used. */
#include "water.h"

/* Three pins, each because the allocator's own choice differs from the original's and nothing in the C moved it:
 * p in $18 (s2) and the copy of buffer it starts from in $20 (s4), so that copy lands in the first call's delay
 * slot as the original's does; the grid entry's address in $2 (v0), which otherwise comes out in v1 with the
 * array base in v0 (the two are a tie in the allocator). Each pin is set and used with no call between. */
int water_serialize(Actor *actor, int mode, char *buffer)
{
    register char *p asm("$18") = buffer;
    register char *start asm("$20") = buffer;
    WaterData *data = WATER_DATA(actor);

    p += serialize_actor_base(actor, p, mode);
    p += serialize_u32(&data->state, p, mode);
    if (mode & 2) {
        if (data->state == 2) {
            int index = data->grid - 1;
            register WaterGrid *entry asm("$2") = &water_grids[index];

            entry->level = 0;
        }
    }
    return p - start;
}
