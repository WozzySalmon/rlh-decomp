/* path_farthest_clear_point 0x1cbf98: over the path nodes of `group` (-1:
 * all), the farthest from `from` whose position (lowered 0.1 when it is
 * more than 1 above `from`) `from` can see (collision_line_clear). With
 * none clear, the first node of the group found (the last in the table);
 * 0 when the table is missing or the group empty (verified). */
#include "path.h"
#include "collision.h"

RwV3d *path_farthest_clear_point(RwV3d *from, int group)
{
    PathNode *first = 0;
    PathNode *best = 0;
    float best_distance = 0.0f;
    int i;

    if (!path_nodes)
        return 0;
    for (i = path_nodes->count - 1; i != -1; i--) {
        PathNode *node = path_nodes->nodes[i];
        RwV3d p = node->pos;
        float distance;

        if (group != -1 && node->group != group)
            continue;
        if (!first)
            first = node;
        distance = vu0_distance(from, &node->pos);
        if (best_distance < distance) {
            if (from->y + 1.0f < p.y)
                p.y -= 0.1f;
            if (collision_line_clear(from, &p)) {
                best = node;
                best_distance = distance;
            }
        }
    }
    return (RwV3d *)(best ? best : first);
}
