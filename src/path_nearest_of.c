/* path_nearest_of 0x1cb8b8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the walk's link stays live through its index shift, an asm memory barrier puts the two vector bases before the link pointer and loop counter, and path_distance_far[2] reads the second float).
 * depth-first search outward along the node links from `from` for the nearest of
 * `candidates` (by summed straight link lengths, `limit` being the length walked so far); a neighbour counts only
 * when its script actions (script_run_actions, mask 4) allow. The best node and distance live in globals; with
 * `first` they restart. Returns the nearest candidate node found so far (0 none); *index gets its index, *distance
 * the best distance. */
#include "path.h"
#include "script.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it; the original reaches it gp-relative */
OWN(0x4112bc, float path_nearest_distance);   /* the original reaches it gp-relative */
OWN(0x4112c0, PathNode *path_nearest_node);

/* The VU0 distance as this file inlines it (inferred: the words are the original's): one 16-byte-aligned
 * float[8], the two points copied into it through a pointer pinned where the original reaches the first
 * vector, so the copies are read back out of their stack slots instead of forwarded, and the stores base off
 * that register. The second vector is at +16. The found path's base is a0; the walk's is s1, held across it. */
static __inline__ float path_distance(RwV3d *a, RwV3d *b, float *v)
{
    register float *pa asm("$4");   /* nudge: the original reaches this call's first vector through a0 */
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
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
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

/* path_distance again, its first vector's base in s1 as the walk (the second call site) has it. */
static __inline__ float path_distance_step(RwV3d *a, RwV3d *b, float *v)
{
    register float *pa asm("$17");   /* nudge: the walk reaches its first vector through s1, held across it */
    float *s;
    float r;

    s = v;
    pa = s;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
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
        : "=f"(r) : "r"(s), "r"(s + 4) : "$2", "memory");
    return r;
}

static __inline__ int candidate_index(PathNode **candidates, int count, PathNode *node)
{
    int i;

    for (i = 0; i < count; i++)
        if (node == candidates[i])
            break;
    return i;
}

int path_nearest_of(Actor *actor, PathNode *from, int count, PathNode **candidates, int *index, float *distance, int first, float limit)
{
    RwV3d a, b;
    float v[8] __attribute__((aligned(16)));
    int found, k, link;
    PathNode *n;
    char *actions;

    if (first) {
        path_nearest_node = 0;
        path_nearest_distance = path_distance_far[1];   /* 0x4105a8: the second element of that array (1e38f) */
    }
    if (path_nearest_distance < limit)
        return 0;
    from->flags |= 1;
    found = candidate_index(candidates, count, from);
    k = 0;
    for (;;) {
        if (found != count)
            break;
    first_link:
        link = from->links[k];
        if ((unsigned short)link == 0xffff)
            goto first_next;
        n = path_nodes->nodes[link];
        found = candidate_index(candidates, count, n);
        if (found < count) {
            int blocked = 0;

            script_run_actions(actor, n->actions, n->action_count, 4, &blocked);
            if (blocked)
                found = count;
            break;
        }
    first_next:
        k++;
        if (k >= 8)
            break;
        if (found != count)
            break;
        goto first_link;
    }
    if (found < count) {
        PathNode *best = candidates[found];

        *index = found;
        path_nearest_node = best;
        a.x = from->pos.x; a.y = from->pos.y; a.z = from->pos.z;
        b.x = best->pos.x; b.y = best->pos.y; b.z = best->pos.z;
        path_nearest_distance = limit + path_distance(&a, &b, v);
    } else {
        short *p;
        register int walk_link asm("$4");   /* nudge: the walk keeps the current link in a0 */

        asm volatile("" ::: "memory");   /* nudge: emit the vector bases before the link pointer */
        p = from->links;
        for (k = 7; k >= 0; k--, p++) {
            walk_link = *(short *)p;
            if ((unsigned short)walk_link == 0xffff)
                continue;
            n = path_nodes->nodes[walk_link];
            asm volatile("" : : "r"(walk_link));   /* nudge: keep the link live across the index shift */
            { register int fl asm("$3"); fl = n->flags; if (fl & 1) continue; }
            if (n->group != from->group)
                continue;
            actions = n->actions;
            if (actions && n->action_count > 0) {
                int blocked = 0;

                script_run_actions(actor, actions, n->action_count, 4, &blocked);
                if (blocked)
                    continue;
            }
            {
                register float ax asm("$f2");   /* nudge: keep the walk's first vector in f2/f3/f4 across both legs */
                register float ay asm("$f3");
                register float az asm("$f4");

                ax = from->pos.x; ay = from->pos.y; az = from->pos.z;
                a.x = ax; a.y = ay; a.z = az;
                b.x = n->pos.x; b.y = n->pos.y; b.z = n->pos.z;
                path_distance_step(&a, &b, v);   /* the original computes the leg and drops it (inferred from its words) */
                a.x = ax; a.y = ay; a.z = az;
                b.x = n->pos.x; b.y = n->pos.y; b.z = n->pos.z;
            }
            path_nearest_of(actor, n, count, candidates, index, 0, 0, limit + path_distance_step(&a, &b, v));
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = path_nearest_distance;
    return (int)path_nearest_node;
}
