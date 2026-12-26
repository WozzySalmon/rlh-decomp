/* body_update_bounds 0x1a7700: The body's offset (+0xf0) is its local offset (+0xa0) turned by its frame's axes; its
 * position (+0xc0) is the actor's position (the attachment's when attached) plus that (verified arithmetic).
 * Written this way to match: its matrix transform is body_place_from_matrix's file-local inline vector helpers (scale,
 * add, copy, body_transform) on pointers, with the five scratch vectors in this frame. */
#include "collision.h"

void body_update_bounds(Body *b)
{
    Actor *actor = b->actor;
    RwMatrix *m = b->frame;
    RwV3d r, sum, t1, t2, t3;
    RwV3d *base;

    body_transform(&b->from_actor, m, &b->local_offset, &r, &sum, &t1, &t2, &t3);
    if (actor->attach)
        base = actor_target_position(actor->attach);
    else
        base = &actor->pos;
    add_vec3(&r, base, &b->from_actor);
    copy_vec3(&b->pos, &r);
}
