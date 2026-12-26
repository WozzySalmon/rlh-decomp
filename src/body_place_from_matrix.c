/* body_place_from_matrix 0x1a5c28: Places a body from its frame: from_actor = local_offset turned by the frame's rows,
 * pos = the frame's position + from_actor, and ref_pos = pos (verified).
 * Written this way to match: its matrix transform is body_place_from_actor's file-local inline vector helpers (scale,
 * add, copy, body_transform) on pointers, with the five scratch vectors in this frame. */
#include "collision.h"

void body_place_from_matrix(Body *b)
{
    RwMatrix *m = b->frame;
    RwV3d r, sum, t1, t2, t3;

    body_transform(&b->from_actor, m, &b->local_offset, &r, &sum, &t1, &t2, &t3);
    add_vec3(&r, &m->pos, &b->from_actor);
    copy_vec3(&b->pos, &r);
    copy_vec3(&b->ref_pos, &b->pos);
}
