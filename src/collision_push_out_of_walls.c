/* collision_push_out_of_walls 0x1a35f8: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 109 words,
 * original 109; the wall pointer and the position pointer swap s0 and s1 (and so their saves in the prologue);
 * 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the first pass is a goto loop (no strength reduction), the second pass is a for loop whose pointer is a
 * pinned local, the hits test and pass++ sit at the loop's top, and the old and delta points are stack structs.
 * Pushes the circle out of every wall in the list (once ignoring end caps, then up to 6 passes with them while two
 * or more walls still push); returns whether the last pass moved it (nonzero if a wall pushed and the pass moved
 * it at least 1e-3; verified).
 * Three gotos stay for the layout: the first pass must be a hand-written loop (as a do loop it gets
 * strength-reduced into a walking pointer, 24 of 109 words differ), and both ways out of the first
 * part enter the second loop at its body, head, since its first pass runs with pass 1 and must not
 * read the hits test (a hits = 2 setup with break differs in 107 of 111 words). */
#include "collision.h"
#include "system.h"

int collision_push_out_of_walls(XzCircle *c, WallList *walls)
{
    XzPoint push, old, d;
    /* The second pass's wall pointer is s1 in the original, but GCC hands it s0 and the circle s1;
     * the asm pin puts w back in s1 (without it 21 of 109 words differ). */
    WallSegment *w;
    int pass, hits, i;

    /* A goto loop: no loop notes, so no strength reduction and no alignment nop. */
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
            return hits > 0;    /* 0 or 1 here: the same value the final return gives */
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
                return 0;
        }
        if (pass >= 6)
            break;
    }
    return hits > 0;
}
