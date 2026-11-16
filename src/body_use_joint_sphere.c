/* body_use_joint_sphere 0x1a7858: byte for byte the original's (match_check.py: MATCH, 2026-11-12, from_actor
 * taken through a local pointer: it gives the original's from_actor address register and its store order).
 * Gives the actor's body the joint-sphere set-up: no offset from the actor, body_place_from_actor as its init
 * callback (run at once), body_place_from_matrix before and body_head_world_test after the update,
 * body_head_world_test_alt for the bounds, sweeping on, not in the contact list (verified). The from_actor address
 * is held in a local: the original builds it once in its own register and stores two of the three zeroes through
 * it (inferred from the words). */
#include "collision.h"

void body_use_joint_sphere(Actor *actor)
{
    Body *body = actor->body;
    RwV3d *from = &body->from_actor;

    from->x = 0.0f;
    from->y = 0.0f;
    from->z = 0.0f;
    body->post_cb = body_head_world_test;
    body->bounds_cb = body_head_world_test_alt;
    body->pre_cb = body_place_from_matrix;
    body->sweep_enabled = 1;
    body->in_contact_list = 0;
    body->init_cb = body_place_from_actor;
    body->sweep_flag = 0;
    if (body->init_cb)
        body->init_cb(body);
}
