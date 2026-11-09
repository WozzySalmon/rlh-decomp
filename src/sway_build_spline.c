/* sway_build_spline 0x19ef40: UNCHECKED (match_check.py: NO MATCH, 120 words differ, ours 169 words, original 170; same instructions, but the original keeps the address of the current vertex in s0 and the unique-position index in s1, ours the reverse). for `count` vertices builds a table of the distinct positions (two positions are the
 * same when every component differs by under 1e-6) and a remap from each vertex to the first vertex that has its
 * position; welded vertices then move together (verified from the words; the name is the export's, roles inferred).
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
            if ((double)__builtin_fabsf(vertices[v].x - positions[i].x) < 1e-6)
                if ((double)__builtin_fabsf(vertices[v].y - positions[i].y) < 1e-6)
                    if ((double)__builtin_fabsf(vertices[v].z - positions[i].z) < 1e-6)
                        found = 1;
            if (found)
                break;
        }
        if (!found) {
            positions[i] = vertices[v];
            distinct++;
            first[i] = v;
        }
        remap[v] = first[i];
    }
    mem_free_tracked(positions);
    mem_free_tracked(first);
    *remap_out = remap;
    return distinct;
}
