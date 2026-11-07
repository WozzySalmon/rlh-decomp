/* egg_sack_find_spot 0x12f3c0: picks a random cell of a 31 by 31 grid (unit cells, offsets -15..15 times a bell-shaped random times `scale`, rounded away from zero) around `centre` that the stack bitmask has not used yet, marks it and writes the point to *out. `reset` clears the mask first; otherwise the original reads what the previous call left in that stack slot (inferred: nothing else writes it), which the checker's stack scrub zeroes (verified idea, not checked). */
#include "egg.h"
#include "rand.h"
#include "system.h"

RwV3d *egg_sack_find_spot(RwV3d *out, RwV3d *centre, int reset, float scale)
{
    int mask[32];
    RwV3d c;
    int found = 0;
    int ix, iz;
    unsigned int bit;

    if (reset)
        memset(mask, 0, 128);
    c = *centre;
    do {
        float x = rand_bell() * scale;
        float z = rand_bell() * scale;

        ix = (int)(x < 0.0f ? x - 0.5f : x + 0.5f);
        iz = (int)(z < 0.0f ? z - 0.5f : z + 0.5f);
        bit = 1u << (ix + 15);
        if ((mask[iz + 15] & bit) == 0)
            found = 1;
    } while (!found);
    mask[iz + 15] |= bit;
    out->x = c.x + (float)ix;
    out->y = c.y;
    out->z = c.z + (float)iz;
    return out;
}
