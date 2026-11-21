/* path_nearest_of 0x1cb8b8: UNCHECKED (match_check.py: NO MATCH, 125 words differ, ours 268 words, original 268;
 * the two VU0 blocks are separate u_long128 locals each filled through its own float pointer, so the frame's slots
 * and the registers that reach them differ from the original's, which keeps both blocks in one 32-byte area;
 * 2026-11-20: was a forced match, its three register pins and empty asm dropped by the owner's rule of
 * 2026-11-19).
 * depth-first search outward along the node links from `from` for the nearest of
 * `candidates` (by summed straight link lengths, `limit` being the length walked so far); a neighbour counts only
 * when its script actions (script_run_actions, mask 4) allow. The best node and distance live in globals; with
 * `first` they restart. Returns the nearest candidate node found so far (0 none); *index gets its index, *distance
 * the best distance. */
#include "path.h"
#include "maths.h"
#include "script.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it; the original reaches it gp-relative */
OWN(0x4112bc, float path_nearest_distance);   /* the original reaches it gp-relative */
OWN(0x4112c0, PathNode *path_nearest_node);

/* The VU0 distance as this file inlines it (inferred: the words are the original's): two 16-byte blocks
 * (u_long128, maths.h), `va` and the following `vb`, written through one float pointer to the first; the
 * second point goes into p[4] and is read back from that block by the VU0 asm. Keeping the blocks as
 * u_long128 locals makes the stores reload from the stack instead of forwarding their registers. The asm
 * writes $2 (cfc2) without naming it as clobbered, as the original's evidently did. The found path's base
 * is a0; the walk's is s1, held across it. */
static __inline__ float path_distance(RwV3d *a, RwV3d *b, u_long128 *ba, u_long128 *bb)
{
    float *p, *q;
    float r;

    p = (float *)ba;
    q = (float *)bb;

    p[0] = a->x; p[1] = a->y; p[2] = a->z;
    q[0] = b->x; q[1] = b->y; q[2] = b->z;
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
        : "=f"(r) : "r"(p), "r"(q) : "memory");
    return r;
}

/* path_distance again, its first vector's base in s1 as the walk (the second call site) has it. */
static __inline__ float path_distance_step(RwV3d *a, RwV3d *b, u_long128 *ba, u_long128 *bb)
{
    float *p, *q;
    float r;

    p = (float *)ba;
    q = (float *)bb;

    p[0] = a->x; p[1] = a->y; p[2] = a->z;
    q[0] = b->x; q[1] = b->y; q[2] = b->z;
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
        : "=f"(r) : "r"(p), "r"(q) : "memory");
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
    u_long128 vb, va;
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
        path_nearest_distance = limit + path_distance(&a, &b, &va, &vb);
    } else {
        short *p;
        int walk_link;

        p = from->links;
        for (k = 7; k >= 0; k--, p++) {
            walk_link = *(short *)p;
            if ((unsigned short)walk_link == 0xffff)
                continue;
            n = path_nodes->nodes[walk_link];
            { int fl; fl = n->flags; if (fl & 1) continue; }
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
                float ax;
                float ay;
                float az;

                ax = from->pos.x; ay = from->pos.y; az = from->pos.z;
                a.x = ax; a.y = ay; a.z = az;
                b.x = n->pos.x; b.y = n->pos.y; b.z = n->pos.z;
                path_distance_step(&a, &b, &va, &vb);   /* the original computes the leg and drops it (inferred from its words) */
                a.x = ax; a.y = ay; a.z = az;
                b.x = n->pos.x; b.y = n->pos.y; b.z = n->pos.z;
            }
            path_nearest_of(actor, n, count, candidates, index, 0, 0, limit + path_distance_step(&a, &b, &va, &vb));
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = path_nearest_distance;
    return (int)path_nearest_node;
}
