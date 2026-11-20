/* actor_find_by_route 0x197ce8: UNCHECKED (match_check.py: NO MATCH, 169 words differ, ours 225 words, original
 * 235; the first vector is reached through other registers where the original uses v0, and the floats and stack
 * slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match, its two register
 * pins dropped by the owner's rule of 2026-11-19). The forced match's notes: each distance is the file's v[8]
 * inline with its first vector pinned where the original has it (v0, and a0 at the node leg), the points copied
 * into function-scope RwV3d locals, one pointer local per leg, and count=0 after the start-node test.
 * Among the actors of `kind` (and of `type`, unless it is negative; at most 16 are taken) the one nearest to
 * `actor` along the path graph, or 0. Each candidate is represented by its nearest path node
 * (actor_nearest_path_node_toward); the search runs from the actor's own node (path_nearest_of_wrapper, which
 * leaves the route length in *distance). With a `distance` pointer it ends as the route length plus the straight
 * legs from the actor to its node and from the candidate's node to the candidate. The original first compares the
 * start node with candidate_nodes[count] (one past the last candidate: a stale entry, in effect a bug); when equal
 * it stores the straight actor-to-candidate distance instead (verified from the disassembly; kept as is). */
#include "path.h"

/* The VU0 distance as this file inlines it (verified: the words are the original's): one 16-byte-aligned
 * float[8], the two points copied into it through a pinned pointer, so the copies of the two points are read
 * back out of their stack slots instead of forwarded, and the stores base off the first vector's address.
 * The second call site (the candidate's node to the candidate) has the original's array base in a0, so it
 * takes the same body with the pointer pinned there. */
static __inline__ float route_distance(RwV3d *a, RwV3d *b)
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

/* route_distance again, its first vector's base in a0 as the original's second call site has it. */
static __inline__ float route_distance_node(RwV3d *a, RwV3d *b)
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

Actor *actor_find_by_route(Actor *actor, int kind, int type, float *distance)
{
    PathNode *start;
    Actor *candidate;
    int count;
    int index;
    RwV3d mine, theirs;

    start = actor_nearest_path_node_toward(actor, actor);
    if (!start)
        return 0;
    count = 0;
    for (candidate = kind_lists[kind].first; candidate; candidate = candidate->next_of_kind) {
        if (type >= 0 && candidate->type != type)
            continue;
        route_candidate_nodes[count] = actor_nearest_path_node_toward(candidate, actor);
        route_candidate_actors[count] = candidate;
        count++;
    }
    index = path_nearest_of_wrapper(actor, start, count, route_candidate_nodes, distance);
    if (index >= count)
        return 0;
    if (distance) {
        if (start != route_candidate_nodes[count]) {
            float to_node, from_node;
            Actor *found;
            RwV3d *p, *q;

            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            mine.x = p->x; mine.y = p->y; mine.z = p->z;
            theirs.x = start->pos.x; theirs.y = start->pos.y; theirs.z = start->pos.z;
            to_node = route_distance(&mine, &theirs);
            found = route_candidate_actors[index];
            {
                RwV3d to_actor, to_node_pos;
                PathNode *node;

                q = found->attach ? actor_target_position(found->attach) : &found->pos;
                to_actor.x = q->x; to_actor.y = q->y; to_actor.z = q->z;
                node = route_candidate_nodes[index];
                to_node_pos.x = node->pos.x; to_node_pos.y = node->pos.y; to_node_pos.z = node->pos.z;
                from_node = route_distance_node(&to_actor, &to_node_pos);
                *distance = *distance + (to_node + from_node);
            }
        } else {
            Actor *found;
            RwV3d *p, *q;

            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            mine.x = p->x; mine.y = p->y; mine.z = p->z;
            found = route_candidate_actors[index];
            q = found->attach ? actor_target_position(found->attach) : &found->pos;
            theirs.x = q->x; theirs.y = q->y; theirs.z = q->z;
            *distance = route_distance(&mine, &theirs);
        }
    }
    return route_candidate_actors[index];
}
