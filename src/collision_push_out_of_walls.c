/* collision_push_out_of_walls 0x1a35f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * first pass is a goto loop (no strength reduction), the second pass is a for loop whose pointer is a pinned
 * local, the pass++ test sits at the loop's top, and the old and delta points are stack structs).
 * Pushes the circle out of every wall in the list (once ignoring end caps, then up to 6 passes with them while two
 * or more walls still push); returns whether the last pass moved it (nonzero if a wall pushed and the pass moved
 * it at least 1e-3; verified). */
#include "collision.h"
#include "system.h"

int collision_push_out_of_walls(XzCircle *c, WallList *walls)
{
    XzPoint push, old, d;
    /* nudge: GCC gives the strength-reduced wall pointer s0 and the circle s1; the original has them the other way round. */
    register WallSegment *w asm("$17");
    int pass, hits, i;

    /* The first pass is a goto loop (no loop notes, so no strength reduction and no alignment nop), as the original's is. */
    i = 0;
    if (walls->count > 0) {
        pass = 1;
    next:
        if (collision_circle_vs_wall(&walls->seg[i], c, &push, 0)) {
            c->x += push.x;
            c->z += push.z;
        }
        i++;
        if (i < walls->count)
            goto next;
        goto head;
    }
    pass = 1;
    goto head;
    for (;;) {
        pass++;
        if (hits < 2)
            goto out;
    head:
        old.x = c->x;
        old.z = c->z;
        hits = 0;
        for (i = 0; i < walls->count; i++) {
            w = &walls->seg[i];
            if (collision_circle_vs_wall(w, c, &push, 1)) {
                hits++;
                c->x += push.x;
                c->z += push.z;
            }
        }
        if (hits) {
            d.x = c->x - old.x;
            d.z = c->z - old.z;
            if ((double)(d.x * d.x + d.z * d.z) < 1e-6)
                goto zero;
        }
        if (pass >= 6)
            break;
    }
out:
    return hits > 0;
zero:
    return 0;
}
