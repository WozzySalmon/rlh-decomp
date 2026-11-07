/* collision_push_out_of_walls 0x1a35f8: pushes the circle out of every wall in the list (once ignoring end caps, then up to 6 passes with them while two or more walls still push); returns whether the last pass moved it (nonzero if a wall pushed and the pass moved it at least 1e-3; verified). */
#include "collision.h"
#include "system.h"

int collision_push_out_of_walls(XzCircle *c, WallList *walls)
{
    XzPoint push;
    float ox, oz, dx, dz;
    int pass = 1, hits, i;

    for (i = 0; i < walls->count; i++) {
        if (collision_circle_vs_wall(&walls->seg[i], c, &push, 0)) {
            c->x += push.x;
            c->z += push.z;
        }
    }
    for (;;) {
        ox = c->x;
        oz = c->z;
        hits = 0;
        for (i = 0; i < walls->count; i++) {
            if (collision_circle_vs_wall(&walls->seg[i], c, &push, 1)) {
                hits++;
                c->x += push.x;
                c->z += push.z;
            }
        }
        if (hits) {
            dx = c->x - ox;
            dz = c->z - oz;
            if ((double)(dx * dx + dz * dz) < 1e-6)
                return 0;
        }
        if (pass < 6) {
            if (hits < 2)
                break;
            pass++;
            continue;
        }
        break;
    }
    return hits > 0;
}
