/* body_use_cylinder 0x1a78d0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 *
 * Gives the actor's body the cylinder wall-collision set-up: post_cb body_collide_walls, bounds_cb collision_cylinder_bounds, pre_cb body_place_from_matrix, init_cb body_place_from_actor, sweeping on, in the contact list, the ground probe (body_ground_probe) as the +0x1c callback for kind 5 else none, then runs the init callback at once (verified: the words).
 *
 * The kind is read into a local before the stores (the original loads it there) and the body is read again from
 * the actor for the init callback: the compiler makes one load of the two, but the second use gets its own
 * register, the original's `daddu` copy (inferred from the words). */
#include "collision.h"
#include "actor_kind.h"
#include "actor_create.h"

void body_use_cylinder(Actor *actor)
{
    Body *body = actor->body;
    int kind = actor->kind;

    body->post_cb = body_collide_walls;
    body->bounds_cb = collision_cylinder_bounds;
    body->pre_cb = body_place_from_matrix;
    body->init_cb = body_place_from_actor;
    body->in_contact_list = 1;
    body->sweep_enabled = 1;
    if (kind == KIND_PLAYER)
        body->sweep_flag = (int)body_ground_probe;
    else
        body->sweep_flag = 0;
    {
        Body *b = actor->body;
        if (b->init_cb)
            b->init_cb(b);
    }
}
