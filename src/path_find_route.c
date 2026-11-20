/* path_find_route 0x1cb1d8: UNCHECKED (match_check.py: NO MATCH, 188 words differ, ours 200 words, original 209;
 * without the pins the arrays are reached through other registers, and the arguments' copies into saved registers
 * are made in another order (s6 to s8 differ; 9 words shorter); 2026-11-20: was a forced match, its two register
 * pins dropped by the owner's rule of 2026-11-19). The forced match's notes: path_distance_far is AT_ABS and the
 * VU0 distance is two file-local copies, batch r674.
 * Finds the next node to head for on a route
 * from `from` to `to` over the path graph, depth first with `from`'s
 * flag bit 0 marking visited. A neighbour qualifies if unvisited, in
 * `from`'s group, its flags a subset of `flags`, and its actions (event
 * mask 4, run for `owner`) don't block. `to` itself is taken as the
 * answer when it is a direct neighbour whose actions don't block. With
 * want_distance the cheapest route wins (distance summed along it), else
 * the first that reaches `to`. *distance receives the best length (the
 * "far" constant when none). Returns the node to go to next, 0 if no
 * route (verified). */
#include "script.h"
#include "path.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it; the original reaches it gp-relative */

/* The VU0 distance as this file inlines it, twice: the original's words for the two call sites differ only in
 * the register that holds the 16-byte-aligned float[8]: v0 for the one-shot measurement below, s1 for the link
 * length inside the loop (a value that stays in a saved register across the loop's calls), which is why there
 * are two file-local copies (verified: with each, match_check.py has the original's words). The two points are
 * copied into the array through a pinned pointer, so the copies read the caller's argument slots back instead
 * of forwarding them, and the stores base off the first vector's address (v[0]'s store through sp, the rest
 * through the register); the root's bits come back through v0. */
static __inline__ float path_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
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

/* The link distance inside the loop: the same block with the array's base in s1. `s` is the array's address kept
 * across the loop (the original computes it once, in the loop's preheader) and `pa` is the pinned register the
 * stores go through; the asm takes `s` for both operands, so its operand addresses are the original's. */
static __inline__ float path_link_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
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
        : "=f"(r) : "r"(s), "r"(s + 4) : "memory");   /* no $2 clobber: the original keeps s+4 in v0 across it */
    return r;
}

PathNode *path_find_route(Actor *owner, PathNode *from, PathNode *to, unsigned int flags, int want_distance, float *distance)
{
    PathNode *result = 0;
    float best = path_distance_far[0];
    float total = 0.0f;
    int reached = (from == to);
    PathNode *node;
    RwV3d a, b;
    short *p2;
    int i;

    from->flags |= 1;
    if (!reached) {
        /* Indexed: the original keeps the link count in s3 and lets the compiler make the walk pointer. */
        for (i = 0; i < 8; i++) {
            short link = from->links[i];

            if ((unsigned short)link == 0xffff)
                continue;
            node = path_nodes->nodes[link];
            if (node == to) {
                int blocked = 0;

                script_run_actions(owner, node->actions, node->action_count, 4, &blocked);
                reached = (blocked == 0);
                break;
            }
        }
    }
    if (reached) {
        result = to;
        if (want_distance) {
            a.x = from->pos.x; a.y = from->pos.y; a.z = from->pos.z;
            b.x = to->pos.x; b.y = to->pos.y; b.z = to->pos.z;
            best = path_distance(&a, &b);
        }
    } else {
        for (i = 0, p2 = from->links; i < 8; i++, p2++) {
            short link = *p2;

            if ((unsigned short)link == 0xffff)
                continue;
            node = path_nodes->nodes[link];
            if (node->flags & 1)
                continue;
            if (node->group != from->group)
                continue;
            if ((node->flags & flags) != node->flags)
                continue;
            if (node->actions && node->action_count > 0) {
                int blocked = 0;

                script_run_actions(owner, node->actions, node->action_count, 4, &blocked);
                if (blocked)
                    continue;
            }
            if (!path_find_route(owner, node, to, flags, want_distance, &total))
                continue;
            if (!want_distance) {
                result = node;
                break;
            }
            a.x = from->pos.x; a.y = from->pos.y; a.z = from->pos.z;
            b.x = node->pos.x; b.y = node->pos.y; b.z = node->pos.z;
            total = total + path_link_distance(&a, &b);
            if (total < best) {
                best = total;
                result = node;
            }
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = best;
    return result;
}
