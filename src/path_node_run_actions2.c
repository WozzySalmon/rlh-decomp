/* path_node_run_actions2 0x1caef8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since OWN
 * path_nodes (gp-relative), the setup block's statement order and a --i test, and one local for the node's
 * height).
 * The path node to walk to from a point
 * (`to`, the second argument, is never read; verified). Over all nodes,
 * last to first, those within 2 units in height of the point, in
 * `group` (-1: any) and whose actions (event mask 4, no owner) don't
 * block are candidates. A node under 50 units away counts as "near" if
 * clear lines run to it from either side of the point (offsets of
 * `radius` along the normal to its direction); the nearer by the
 * comparisons below replaces the last near one. A farther node is the
 * fallback when it is the nearest seen. Returns the near node if any,
 * else the fallback, else 0 (verified). */
#include "script.h"
#include "path.h"
#include "collision.h"

OWN(0x410594, PathNodeTable *path_nodes);

PathNode *path_node_run_actions2(RwV3d *from, RwV3d *to, int group, float radius)
{
    RwV3d here, normal, up_point, probe;
    PathNode *fallback;
    PathNode *near_node;
    float fallback_dist;
    float near_dist, near_dist2;
    int i;

    if (!path_nodes)
        return 0;
    /* The locals are set not at their declarations but after the early
     * return, and the count is taken before the copy of `from`: that is
     * where the original's code has them (verified: its zeroing, its
     * 9999999.0f and the count load sit in the loop's setup block). */
    fallback = 0;
    near_node = 0;
    i = path_nodes->count;
    here.x = from->x;
    here.y = from->y;
    here.z = from->z;
    fallback_dist = 9999999.0f;
    for (; --i != -1; ) {
        PathNode *node = path_nodes->nodes[i];
        double dy = node->pos.y - here.y;
        int blocked;
        float d, d2;

        if (dy < 0.0)
            dy = 0.0 - dy;
        if (dy > 2.0)
            continue;
        if (group != -1 && node->group != group)
            continue;
        blocked = 0;
        script_run_actions(0, node->actions, node->action_count, 4, &blocked);
        if (blocked)
            continue;
        d = vec3_distance(&here, &node->pos);
        if (d < 50.0f) {
            /* one local for the node's height, read twice below: with two
             * reads off the node GCC loads it twice */
            float y = node->pos.y;
            up_point.x = here.x;
            up_point.y = y + 1000.0f;
            up_point.z = here.z;
            here.y = y;
            triangle_normal(&normal, &here, &node->pos, &up_point);
            normal.x *= radius;
            normal.y *= radius;
            normal.z *= radius;
            probe.x = here.x + normal.x;
            probe.y = here.y + normal.y;
            probe.z = here.z + normal.z;
            if (!collision_line_clear(&probe, &node->pos))
                continue;
            probe.x = here.x - normal.x;
            probe.y = here.y - normal.y;
            probe.z = here.z - normal.z;
            if (!collision_line_clear(&probe, &node->pos))
                continue;
            d2 = vec3_distance(from, &node->pos);
            if (near_node) {
                if (near_dist2 < d2)
                    continue;
                if (near_dist <= near_node->scale)
                    continue;
            }
            near_dist = d;
            near_dist2 = d2;
            near_node = node;
        } else if (d < fallback_dist) {
            fallback_dist = d;
            fallback = node;
        }
    }
    return near_node ? near_node : fallback;
}
