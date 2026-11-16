/* body_place_from_matrix 0x1a5c28: places a body from its frame: from_actor = local_offset turned by the frame's
 * rows, pos = the frame's position + from_actor, and ref_pos = pos (verified). */
#include "collision.h"

void body_place_from_matrix(Body *b)
{
    RwMatrix *m = b->frame;

    b->from_actor.x = b->local_offset.x * m->right.x + b->local_offset.y * m->up.x + b->local_offset.z * m->at.x;
    b->from_actor.y = b->local_offset.x * m->right.y + b->local_offset.y * m->up.y + b->local_offset.z * m->at.y;
    b->from_actor.z = b->local_offset.x * m->right.z + b->local_offset.y * m->up.z + b->local_offset.z * m->at.z;
    b->pos.x = m->pos.x + b->from_actor.x;
    b->pos.y = m->pos.y + b->from_actor.y;
    b->pos.z = m->pos.z + b->from_actor.z;
    b->ref_pos = b->pos;
}
