/* door_blocked_check 0x12a598: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether something stands in the doorway: the
 * door's model's bounding sphere is searched for actors, and any whose body
 * pushes the door's body apart (body_pair_push_vector) counts. */
#include "door.h"
#include "model.h"

int door_blocked_check(Actor *actor)
{
    ActorQuery query;
    float push_a[4], push_b[4];
    void *atomic;
    float *sphere;
    Actor *candidate;

    if (!actor->anim)
        return 0;
    atomic = model_first_atomic(actor->anim->clump);
    if (!atomic)
        return 0;
    sphere = rw_bounding_sphere_world(atomic);
    if (!sphere)
        return 0;
    if (*(int *)((char *)atomic + 0x18) == 0)   /* the atomic's geometry (inferred) */
        return 0;
    actor_query_init_ret(&query, (int)actor, (RwV3d *)sphere, sphere[3], 0.0f);
    while ((candidate = actor_query_iterate(&query)) != 0) {
        if (ACTOR_BODY(actor) && ACTOR_BODY(candidate)) {
            if (body_pair_push_vector(ACTOR_BODY(actor), ACTOR_BODY(candidate), push_a, push_b))
                return 1;
        }
    }
    return 0;
}
