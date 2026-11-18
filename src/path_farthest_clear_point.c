/* path_farthest_clear_point 0x1cbf98: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * VU0 distance is written out in the loop with its two operand pointers (sp+48, sp+64) set before it, the node
 * position copied field by field, one local for the original's single load of from->y, OWN path_nodes, and the
 * tail as if (best) return best; return first).
 * Over the path nodes of `group` (-1:
 * all), the farthest from `from` whose position (lowered 0.1 when it is
 * more than 1 above `from`) `from` can see (collision_line_clear). With
 * none clear, the first node of the group found (the last in the table);
 * 0 when the table is missing or the group empty (verified).
 * The VU0 distance is written out in the loop: `from` and the node's
 * position are copied into `a` and `b`, then into one 16-byte-aligned
 * float[8] through the pointers `pa`/`pb`, which are set before the loop
 * so their addresses (sp+48, sp+64) are the original's; the copy reloads
 * `a` and `b` from their slots. `from_y` holds the original's one load of
 * from->y, used for the copy and for the 1-above test (verified). */
#include "path.h"
#include "collision.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it */

RwV3d *path_farthest_clear_point(RwV3d *from, int group)
{
    PathNode *best;
    float best_distance;
    PathNode *first;
    RwV3d p;
    RwV3d a;
    RwV3d b;
    float v[8] __attribute__((aligned(16)));
    float *pb;
    float *pa;
    int i;

    if (!path_nodes)
        return 0;
    i = path_nodes->count;
    i--;
    best = 0;
    best_distance = 0.0f;
    first = 0;
    for (; i != -1; i--) {
        PathNode *node = path_nodes->nodes[i];
        float distance;
        float from_y;

        p.x = node->pos.x; p.y = node->pos.y; p.z = node->pos.z;
        if (group != -1 && node->group != group)
            continue;
        if (!first)
            first = node;
        pa = v;
        pb = v + 4;
        from_y = from->y;
        a.x = from->x; a.y = from_y; a.z = from->z;
        b.x = p.x; b.y = p.y; b.z = p.z;
        v[0] = a.x; pa[1] = a.y; pa[2] = a.z;
        pa[4] = b.x; pa[5] = b.y; pa[6] = b.z;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $2, $vi22\n\t"
            "mtc1 $2, %0"
            : "=f"(distance) : "r"(pa), "r"(pb) : "$2", "memory");
        if (best_distance < distance) {
            if (from_y + 1.0f < p.y)
                p.y -= 0.1f;
            if (collision_line_clear(from, &p)) {
                best = node;
                best_distance = distance;
            }
        }
    }
    if (best)
        return (RwV3d *)best;
    return (RwV3d *)first;
}
