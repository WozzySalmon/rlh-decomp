/* body_use_cylinder 0x1a78d0: UNCHECKED (match_check.py: NO MATCH, 32 words differ, ours 34 words, original 35; the stores are the original's but scheduled differently: it keeps a second copy of the body pointer (`daddu t1,t0,zero`) for the init-callback test and builds the callback addresses in a different order).
 *
 * Gives the actor's body the cylinder wall-collision set-up: post_cb body_collide_walls, bounds_cb collision_cylinder_bounds, pre_cb body_place_from_matrix, init_cb body_place_from_actor, sweeping on, in the contact list, the ground probe (body_ground_probe) as the +0x1c callback for kind 5 else none, then runs the init callback at once (verified: the words). */
#include "collision.h"
#include "actor_create.h"

void body_use_cylinder(Actor *actor)
{
    Body *body = actor->body;

    body->post_cb = body_collide_walls;
    body->bounds_cb = collision_cylinder_bounds;
    body->pre_cb = body_place_from_matrix;
    body->init_cb = body_place_from_actor;
    body->in_contact_list = 1;
    body->sweep_enabled = 1;
    if (actor->kind == 5)
        body->sweep_flag = (int)body_ground_probe;
    else
        body->sweep_flag = 0;
    if (body->init_cb)
        body->init_cb(body);
}
