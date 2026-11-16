/* sway_build_spline 0x19ef40: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * for `count` vertices builds a table of the distinct positions (two positions are the
 * same when every component differs by under 1e-6) and a remap from each vertex to the first vertex that has its
 * position; welded vertices then move together (verified from the words; the name is the export's, roles inferred).
 * The found flag is cleared at the top of the inner loop as well as before it: the original does that (verified,
 * 0x19f018 sets it and 0x19efac again), a match on the z test breaks out at once, so it changes nothing.
 * Returns the number of distinct positions; *remap_out gets the remap (count ints; the caller frees it). */
#include "sway.h"
#include "mem.h"
#include "save.h"

int sway_build_spline(int count, RwV3d *vertices, int **remap_out)
{
    int distinct;
    int *first;
    int *remap;
    RwV3d *positions;
    int v;
    int i;
    int found;
    int *firsts;   /* `first` again, set after the search; with it, and `found` reused as the new position's
                      index, the locals sit in the original's registers (decomp-permuter, 2026-11-10) */

    distinct = 1;
    positions = mem_alloc_tracked(count * 12);
    remap = mem_alloc_tracked(count * 4);
    first = mem_alloc_tracked(count * 4);
    positions[0] = vertices[0];
    remap[0] = 0;
    first[0] = 0;
    for (v = 1; v < count; v++) {
        found = 0;
        for (i = 0; i < distinct; i++) {
            found = 0;
            if ((double)__builtin_fabsf(vertices[v].x - positions[i].x) < 1e-6)
                if ((double)__builtin_fabsf(vertices[v].y - positions[i].y) < 1e-6)
                    if ((double)__builtin_fabsf(vertices[v].z - positions[i].z) < 1e-6)
                        found = 1;
            if (found)
                break;
        }
        firsts = first;
        if (!found) {
            found = i;
            positions[found] = vertices[v];
            distinct++;
            first[i] = v;
        }
        remap[v] = firsts[i];
    }
    mem_free_tracked(positions);
    mem_free_tracked(first);
    *remap_out = remap;
    return distinct;
}
