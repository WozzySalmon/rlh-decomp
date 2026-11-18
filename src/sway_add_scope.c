/* sway_add_scope 0x19f960: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Adds a sway record for the scope screen (verified: disassembly). */
#include "hud.h"
#include "sway.h"
#include "system.h"
#include "mem.h"

OWN(0x410240, int sway_initialised);   /* set when the table is first initialised (verified) */

void sway_add_scope(void *clump, void *shaft, float a, float b, float c)
{
    SwayRecord *sway;
    int i;

    if (!sway_initialised)
        sway_initialised = sway_init();
    if (sway_find(clump))
        return;
    for (i = 0; i < 10; i++)
        if (!sway_table[i].used)
            break;
    if (i == 10)
        return;
    sway = &sway_table[i];
    memset(sway, 0, 52);
    sway->amplitude = a;
    sway->actor = clump;
    sway->rate_a = 1024.0f / (b * 30.0f);
    sway->rate_b = 1024.0f / (c * 30.0f);
    if (shaft) {
        char *geometry = *(char **)((char *)shaft + 0x18);
        int count = ((RpGeometry *)geometry)->numVertices;

        sway_build_spline(count, ((RpGeometry *)geometry)->morphTarget->verts, &sway->weld);
        sway->last = mem_alloc_tracked(count * 4);
        memset(sway->last, 0, count * 4);
    }
    sway->mesh = shaft;
    sway->used = 1;
    sway->actor_sway = 0;   /* inferred: this screen's mesh is not an actor's */
}
